#include "Display.h"
#include "esp_heap_caps.h"
#ifdef LH_DEBUG
#include "Debug/MemProbe.h"
#endif

MatrixPanel_I2S_DMA *dma_display;
VirtualMatrixPanel_T<PANEL_CHAIN_TYPE>* display;

void initDisplay(){
    HUB75_I2S_CFG mxconfig(
    PANEL_RES_X,   // module width
    PANEL_RES_Y,   // module height
    PANEL_CHAIN_LEN
    );
    mxconfig.gpio.e = 18;               
    mxconfig.clkphase = false;
    mxconfig.double_buff = false;
    mxconfig.latch_blanking = 4;
    mxconfig.i2sspeed = HUB75_I2S_CFG::HZ_8M;    
    mxconfig.setPixelColorDepthBits(3);
    mxconfig.min_refresh_rate = 60;
#ifdef LH_DEBUG
    MemProbe::displayStart();
#endif
    dma_display = new MatrixPanel_I2S_DMA(mxconfig);
#ifdef LH_DEBUG
    MemProbe::point("disp-obj");
#endif
    if (!dma_display->begin())
        Serial.println("****** ERROR! I2S memory allocation failed ***********");
#ifdef LH_DEBUG
    MemProbe::point("disp-begin");
#endif
    dma_display->setBrightness8(128);
    dma_display->clearScreen();
#ifdef LH_DEBUG
    MemProbe::point("disp-clear");
#endif
    display = new VirtualMatrixPanel_T<PANEL_CHAIN_TYPE>(*dma_display, VDISP_NUM_ROWS, VDISP_NUM_COLS, PANEL_RES_X, PANEL_RES_Y);
#ifdef LH_DEBUG
    MemProbe::displayReport();
#endif

}
static void dumpMem(const char* tag){
  Serial.printf("[%s] FreeDMA=%u LargestDMA=%u Free=%u Largest=%u\n",
    tag,
    heap_caps_get_free_size(MALLOC_CAP_DMA),
    heap_caps_get_largest_free_block(MALLOC_CAP_DMA),
    ESP.getFreeHeap(),
    heap_caps_get_largest_free_block(MALLOC_CAP_8BIT)
  );
}
