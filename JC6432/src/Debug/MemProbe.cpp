// MemProbe: see MemProbe.h. Built only in the esp32dev_debug env (LH_DEBUG).
#ifdef LH_DEBUG

#include <Arduino.h>
#include <stdarg.h>
#include <string.h>
#include <esp_heap_caps.h>
#include <esp_debug_helpers.h>
#include <esp_idf_version.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#if ESP_IDF_VERSION_MAJOR >= 5
#include <freertos/freertos_debug.h>
#else
#include <freertos/task_snapshot.h>
#endif
#include "MemProbe.h"

namespace {

constexpr int kSlots  = 448;  // live allocations tracked (288 overflowed in the display window)
constexpr int kEvents = 128;  // display event log
constexpr int kFrames = 4;    // return addresses per record
constexpr int kTasks  = 24;
constexpr uint32_t kCapsDefault = 0xFFFFFFFFu;  // malloc() path on IDF 4.4: caps chosen inside the heap

struct Slot {
    void*    ptr;
    uint32_t size;
    uint32_t caps;
    uint32_t seq;
    uint32_t pc[kFrames];
};

struct Event {
    uint32_t    seq;
    uint32_t    op;       // 'A' alloc, 'F' free, 'M' marker
    void*       ptr;
    uint32_t    size;
    uint32_t    freeInt;  // internal heap free right after the event
    const char* tag;      // marker name
    uint32_t    pc[kFrames];
};

// Zero-initialized or constant-initialized only: the wrappers run from the first
// allocation at boot, before any C++ constructor.
Slot  s_slots[kSlots];
Event s_events[kEvents];
volatile bool s_on  = true;   // trace on from boot until displayReport()
volatile bool s_log = false;  // display window: event log on
uint32_t s_seq       = 0;
uint32_t s_dropped   = 0;     // allocations not recorded because the table was full
uint32_t s_evCount   = 0;
uint32_t s_evDropped = 0;
uint32_t s_seqStart  = 0;
portMUX_TYPE s_mux = portMUX_INITIALIZER_UNLOCKED;
char s_buf[256];

// Return addresses starting at the caller of the heap function.
// esp_backtrace_get_start, called from X, returns the frame of X's caller A and next_pc in
// A's caller B. Here X = capture, A = track / logFree, B = the __wrap_ function, so one more
// frame gives the code that called the heap.
__attribute__((noinline)) void capture(uint32_t* pc)
{
    esp_backtrace_frame_t f;
    esp_backtrace_get_start(&f.pc, &f.sp, &f.next_pc);
    int n = 0;
    if (esp_backtrace_get_next_frame(&f)) {
        while (n < kFrames && f.next_pc != 0) {
            pc[n++] = f.next_pc;
            if (!esp_backtrace_get_next_frame(&f)) break;
        }
    }
    while (n < kFrames) pc[n++] = 0;
}

// Call with s_mux held.
void logEvent(uint32_t seq, uint32_t op, void* ptr, uint32_t size, uint32_t freeInt,
              const char* tag, const uint32_t* pc)
{
    if (s_evCount >= (uint32_t)kEvents) {
        s_evDropped++;
        return;
    }
    Event& e = s_events[s_evCount++];
    e.seq = seq;
    e.op = op;
    e.ptr = ptr;
    e.size = size;
    e.freeInt = freeInt;
    e.tag = tag;
    if (pc != nullptr) memcpy(e.pc, pc, sizeof(e.pc));
    else memset(e.pc, 0, sizeof(e.pc));
}

__attribute__((noinline)) void track(void* p, size_t size, uint32_t caps)
{
    if (p == nullptr || !s_on) return;
    uint32_t pc[kFrames];
    capture(pc);
    bool log = s_log;
    uint32_t freeInt = log ? heap_caps_get_free_size(MALLOC_CAP_INTERNAL) : 0;
    portENTER_CRITICAL_SAFE(&s_mux);
    uint32_t seq = ++s_seq;
    int i = 0;
    while (i < kSlots && s_slots[i].ptr != nullptr) i++;
    if (i < kSlots) {
        Slot& s = s_slots[i];
        s.ptr = p;
        s.size = size;
        s.caps = caps;
        s.seq = seq;
        memcpy(s.pc, pc, sizeof(s.pc));
    } else {
        s_dropped++;
    }
    if (log) logEvent(seq, 'A', p, size, freeInt, nullptr, pc);
    portEXIT_CRITICAL_SAFE(&s_mux);
}

// Removes p from the table; returns its size (0 if it was not recorded).
uint32_t untrack(void* p)
{
    if (p == nullptr || !s_on) return 0;
    uint32_t size = 0;
    portENTER_CRITICAL_SAFE(&s_mux);
    for (int i = 0; i < kSlots; i++) {
        if (s_slots[i].ptr == p) {
            size = s_slots[i].size;
            s_slots[i].ptr = nullptr;
            break;
        }
    }
    portEXIT_CRITICAL_SAFE(&s_mux);
    return size;
}

// After the real free: the event, with the free size after it.
__attribute__((noinline)) void logFree(void* p, uint32_t size)
{
    if (p == nullptr || !s_on || !s_log) return;
    uint32_t pc[kFrames];
    capture(pc);
    uint32_t freeInt = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
    portENTER_CRITICAL_SAFE(&s_mux);
    logEvent(++s_seq, 'F', p, size, freeInt, nullptr, pc);
    portEXIT_CRITICAL_SAFE(&s_mux);
}

void out(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
void out(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(s_buf, sizeof(s_buf), fmt, ap);
    va_end(ap);
    if (n <= 0) return;
    if (n >= (int)sizeof(s_buf)) n = sizeof(s_buf) - 1;
    Serial.write((const uint8_t*)s_buf, n);
}

uint32_t slotSize(const void* p)
{
    uint32_t size = 0;
    portENTER_CRITICAL_SAFE(&s_mux);
    for (int i = 0; i < kSlots; i++) {
        if (s_slots[i].ptr == p) {
            size = s_slots[i].size;
            break;
        }
    }
    portEXIT_CRITICAL_SAFE(&s_mux);
    return size;
}

void* stackStart(TaskHandle_t h)
{
#if ESP_IDF_VERSION_MAJOR >= 5
    return xTaskGetStackStart(h);
#else
    return pxTaskGetStackStart(h);
#endif
}

void reportTasks()
{
    static TaskSnapshot_t snaps[kTasks];
    UBaseType_t tcbSize = 0;
    UBaseType_t n = uxTaskGetSnapshotAll(snaps, kTasks, &tcbSize);
    out("[MP] H tasks count=%u tcbSize=%u\n", (unsigned)n, (unsigned)tcbSize);
    for (UBaseType_t k = 0; k < n; k++) {
        TaskHandle_t h = (TaskHandle_t)snaps[k].pxTCB;
        void* stack = stackStart(h);
        // size / tcbAlloc 0: not allocated from the heap after boot started (static memory)
        out("[MP] T %-16s stack=%08x size=%u hwm=%u tcb=%08x tcbAlloc=%u\n",
            pcTaskGetName(h), (unsigned)(uintptr_t)stack, (unsigned)slotSize(stack),
            (unsigned)uxTaskGetStackHighWaterMark(h), (unsigned)(uintptr_t)snaps[k].pxTCB,
            (unsigned)slotSize(snaps[k].pxTCB));
    }
}

// Every live allocation recorded after minSeq.
void reportSlots(uint32_t minSeq)
{
    uint32_t n = 0, bytes = 0;
    for (int i = 0; i < kSlots; i++) {
        Slot s;
        portENTER_CRITICAL_SAFE(&s_mux);
        s = s_slots[i];
        portEXIT_CRITICAL_SAFE(&s_mux);
        if (s.ptr == nullptr || s.seq <= minSeq) continue;
        n++;
        bytes += s.size;
        out("[MP] A %u %08x %u %08x %08x %08x %08x %08x\n",
            (unsigned)s.seq, (unsigned)(uintptr_t)s.ptr, (unsigned)s.size, (unsigned)s.caps,
            (unsigned)s.pc[0], (unsigned)s.pc[1], (unsigned)s.pc[2], (unsigned)s.pc[3]);
    }
    out("[MP] S live=%u bytes=%u since=%u dropped=%u\n",
        (unsigned)n, (unsigned)bytes, (unsigned)minSeq, (unsigned)s_dropped);
}

} // namespace

namespace MemProbe {

void point(const char* tag)
{
    multi_heap_info_t i;
    heap_caps_get_info(&i, MALLOC_CAP_INTERNAL);
    out("[MP] P %s INT free=%u min=%u largest=%u total=%u alloc=%u blocks=%u\n",
        tag, (unsigned)i.total_free_bytes, (unsigned)i.minimum_free_bytes,
        (unsigned)i.largest_free_block, (unsigned)heap_caps_get_total_size(MALLOC_CAP_INTERNAL),
        (unsigned)i.total_allocated_bytes, (unsigned)i.allocated_blocks);
    out("[MP] P %s 8BIT free=%u total=%u | DMA free=%u largest=%u total=%u\n",
        tag, (unsigned)heap_caps_get_free_size(MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_total_size(MALLOC_CAP_8BIT),
        (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
        (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA),
        (unsigned)heap_caps_get_total_size(MALLOC_CAP_DMA));
    if (s_log) {
        uint32_t freeInt = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
        portENTER_CRITICAL_SAFE(&s_mux);
        logEvent(++s_seq, 'M', nullptr, 0, freeInt, tag, nullptr);
        portEXIT_CRITICAL_SAFE(&s_mux);
    }
}

void bootReport()
{
    out("[MP] H begin IDF %d.%d.%d\n", ESP_IDF_VERSION_MAJOR, ESP_IDF_VERSION_MINOR, ESP_IDF_VERSION_PATCH);
    point("start");
    Serial.flush();
    heap_caps_print_heap_info(MALLOC_CAP_INTERNAL);
    fflush(stdout);
    reportTasks();
    reportSlots(0);
    s_seqStart = s_seq;
    point("start-end");
}

void displayStart()
{
    s_log = true;
    point("disp-start");
}

void displayReport()
{
    point("disp-end");
    s_log = false;
    uint32_t count = s_evCount < (uint32_t)kEvents ? s_evCount : (uint32_t)kEvents;
    out("[MP] H events count=%u dropped=%u\n", (unsigned)count, (unsigned)s_evDropped);
    for (uint32_t k = 0; k < count; k++) {
        const Event& e = s_events[k];
        if (e.op == 'M') {
            out("[MP] EM %u %s free=%u\n", (unsigned)e.seq, e.tag, (unsigned)e.freeInt);
        } else {
            out("[MP] E%c %u %08x %u free=%u %08x %08x %08x %08x\n",
                (char)e.op, (unsigned)e.seq, (unsigned)(uintptr_t)e.ptr, (unsigned)e.size,
                (unsigned)e.freeInt, (unsigned)e.pc[0], (unsigned)e.pc[1], (unsigned)e.pc[2],
                (unsigned)e.pc[3]);
        }
    }
    reportSlots(s_seqStart);
    s_on = false;
    out("[MP] H end\n");
}

} // namespace MemProbe

// Heap wrappers, linked with -Wl,--wrap=<name> in the esp32dev_debug env only.
extern "C" {

#if ESP_IDF_VERSION_MAJOR >= 5

// IDF 5+: every public heap_caps_* and malloc entry ends in these (heap_caps_base.c),
// the same points IDF's own heap tracing wraps (heap_trace.inc).
void* __real_heap_caps_malloc_base(size_t size, uint32_t caps);
void* __real_heap_caps_calloc_base(size_t n, size_t size, uint32_t caps);
void* __real_heap_caps_realloc_base(void* ptr, size_t size, uint32_t caps);
void* __real_heap_caps_aligned_alloc_base(size_t alignment, size_t size, uint32_t caps);
void  __real_heap_caps_free(void* ptr);

void* __wrap_heap_caps_malloc_base(size_t size, uint32_t caps)
{
    void* r = __real_heap_caps_malloc_base(size, caps);
    track(r, size, caps);
    return r;
}

void* __wrap_heap_caps_calloc_base(size_t n, size_t size, uint32_t caps)
{
    void* r = __real_heap_caps_calloc_base(n, size, caps);
    track(r, n * size, caps);
    return r;
}

void* __wrap_heap_caps_realloc_base(void* ptr, size_t size, uint32_t caps)
{
    void* r = __real_heap_caps_realloc_base(ptr, size, caps);
    if (r != nullptr || size == 0) {
        logFree(ptr, untrack(ptr));
        track(r, size, caps);
    }
    return r;
}

void* __wrap_heap_caps_aligned_alloc_base(size_t alignment, size_t size, uint32_t caps)
{
    void* r = __real_heap_caps_aligned_alloc_base(alignment, size, caps);
    track(r, size, caps);
    return r;
}

void __wrap_heap_caps_free(void* ptr)
{
    uint32_t size = untrack(ptr);
    __real_heap_caps_free(ptr);
    logFree(ptr, size);
}

#else

// IDF 4.4: heap_caps.c has no common base; wrap every public entry. Calls inside heap_caps.c
// (e.g. heap_caps_malloc_default -> heap_caps_malloc) are not wrapped, so each allocation is
// recorded once.
void* __real_heap_caps_malloc(size_t size, uint32_t caps);
void* __real_heap_caps_malloc_default(size_t size);
void* __real_heap_caps_calloc(size_t n, size_t size, uint32_t caps);
void* __real_heap_caps_realloc(void* ptr, size_t size, uint32_t caps);
void* __real_heap_caps_realloc_default(void* ptr, size_t size);
void* __real_heap_caps_aligned_alloc(size_t alignment, size_t size, uint32_t caps);
void* __real_heap_caps_aligned_calloc(size_t alignment, size_t n, size_t size, uint32_t caps);
void  __real_heap_caps_free(void* ptr);
void  __real_heap_caps_aligned_free(void* ptr);

void* __wrap_heap_caps_malloc(size_t size, uint32_t caps)
{
    void* r = __real_heap_caps_malloc(size, caps);
    track(r, size, caps);
    return r;
}

void* __wrap_heap_caps_malloc_default(size_t size)
{
    void* r = __real_heap_caps_malloc_default(size);
    track(r, size, kCapsDefault);
    return r;
}

void* __wrap_heap_caps_calloc(size_t n, size_t size, uint32_t caps)
{
    void* r = __real_heap_caps_calloc(n, size, caps);
    track(r, n * size, caps);
    return r;
}

void* __wrap_heap_caps_realloc(void* ptr, size_t size, uint32_t caps)
{
    void* r = __real_heap_caps_realloc(ptr, size, caps);
    if (r != nullptr || size == 0) {
        logFree(ptr, untrack(ptr));
        track(r, size, caps);
    }
    return r;
}

void* __wrap_heap_caps_realloc_default(void* ptr, size_t size)
{
    void* r = __real_heap_caps_realloc_default(ptr, size);
    if (r != nullptr || size == 0) {
        logFree(ptr, untrack(ptr));
        track(r, size, kCapsDefault);
    }
    return r;
}

void* __wrap_heap_caps_aligned_alloc(size_t alignment, size_t size, uint32_t caps)
{
    void* r = __real_heap_caps_aligned_alloc(alignment, size, caps);
    track(r, size, caps);
    return r;
}

void* __wrap_heap_caps_aligned_calloc(size_t alignment, size_t n, size_t size, uint32_t caps)
{
    void* r = __real_heap_caps_aligned_calloc(alignment, n, size, caps);
    track(r, n * size, caps);
    return r;
}

void __wrap_heap_caps_free(void* ptr)
{
    uint32_t size = untrack(ptr);
    __real_heap_caps_free(ptr);
    logFree(ptr, size);
}

void __wrap_heap_caps_aligned_free(void* ptr)
{
    uint32_t size = untrack(ptr);
    __real_heap_caps_aligned_free(ptr);
    logFree(ptr, size);
}

// The _prefer variants are variadic: the same loop as IDF 4.4 heap_caps.c, over the real functions.
void* __wrap_heap_caps_malloc_prefer(size_t size, size_t num, ...)
{
    va_list ap;
    va_start(ap, num);
    void* r = nullptr;
    while (num--) {
        uint32_t caps = va_arg(ap, uint32_t);
        r = __real_heap_caps_malloc(size, caps);
        if (r != nullptr) {
            track(r, size, caps);
            break;
        }
    }
    va_end(ap);
    return r;
}

void* __wrap_heap_caps_calloc_prefer(size_t n, size_t size, size_t num, ...)
{
    va_list ap;
    va_start(ap, num);
    void* r = nullptr;
    while (num--) {
        uint32_t caps = va_arg(ap, uint32_t);
        r = __real_heap_caps_calloc(n, size, caps);
        if (r != nullptr) {
            track(r, n * size, caps);
            break;
        }
    }
    va_end(ap);
    return r;
}

void* __wrap_heap_caps_realloc_prefer(void* ptr, size_t size, size_t num, ...)
{
    va_list ap;
    va_start(ap, num);
    void* r = nullptr;
    uint32_t caps = 0;
    while (num--) {
        caps = va_arg(ap, uint32_t);
        r = __real_heap_caps_realloc(ptr, size, caps);
        if (r != nullptr || size == 0) break;
    }
    va_end(ap);
    if (r != nullptr || size == 0) {
        logFree(ptr, untrack(ptr));
        track(r, size, caps);
    }
    return r;
}

#endif

} // extern "C"

#endif // LH_DEBUG
