// MemProbe: memory measurement for the toolchain upgrade (U4b, docs/toolchain.md section 7).
// Built only in the esp32dev_debug env (LH_DEBUG). Never part of a production image.
//
// The env wraps the heap entry points with -Wl,--wrap, so every allocation from the first
// one at boot is recorded (size, caps, short backtrace) until displayReport(). The output
// lines start with "[MP]"; the backtrace addresses are decoded against firmware.elf.
#pragma once

#ifdef LH_DEBUG

namespace MemProbe {
    // One summary line: free / minimum / largest / total of the internal heap, DMA, 8-bit, IRAM.
    // Inside the display window it also adds a marker to the display event log.
    void point(const char* tag);

    // Point "start": summary, heap_caps_print_heap_info, task list with stack size and
    // high-water mark, and every live allocation.
    void bootReport();

    // Opens the display event log (every allocation and free with the free size after it).
    void displayStart();

    // Closes the display window: summary, the event log, the allocations made since start
    // that are still live. Stops the trace.
    void displayReport();
}

#endif
