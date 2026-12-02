#include "Screens.h"
#include <pgmspace.h>
#include "Preferences/PresentationPrefs.h"

// F29: setScreen runs on every configStates and font change; reuse the areas instead of allocating new ones
static void setArea(Area*& area, int16_t x, int16_t y, int16_t w, int16_t h, uint16_t bg)
{
    if (area == nullptr) { area = new Area(x, y, w, h, bg); }
    else { *area = Area(x, y, w, h, bg); }
}
static Area* yomBig = nullptr;   // in Small, yom points to another area, so Big keeps its own

MainScreen::MainScreen()
{
    numOfMainScreens = 2;
}
void MainScreen::setScreen(uint8_t screen)
{
    display->clearScreen();
    if(screen == 1)
    {
        Big();
    }
    if(screen == 2)
    {
        Small();
    }
    h0 = Digit(x0,y);
    h1 = Digit(x0+dw,y);
    m0 = Digit(x0+dw+nw,y);
    m1 = Digit(x0+dw+nw+dw,y);
    s0 = Digit(x0+dw+nw+dw+nw,y);
    s1 = Digit(x0+dw+nw+dw+nw+dw,y);
}
void MainScreen::Small()
{
    // iluy
    uint8_t h_iluy = 18;
    setArea(iluyNishmat, 0, 0, 256, 19, BLACK);

    // clock
    // x0 = 11;
    // dw = 24;
    // nw = 35;

    uint8_t digitWidth = pgm_read_byte(&clockFont->glyph['8' - clockFont->first].xAdvance);
    uint8_t nekudotaimWidth = pgm_read_byte(&clockFont->glyph[':' - clockFont->first].xAdvance);
    // Serial.print("nekudotaimWidth = ");
    // Serial.println(nekudotaimWidth);
    uint8_t digitPlace = digitWidth*2;
    uint8_t nekudotaimPlace = nekudotaimWidth;
    // Serial.print("nekudotaimPlace = ");
    // Serial.println(nekudotaimPlace);
    uint8_t clkPlace = 3*digitPlace+2*nekudotaimPlace;
    uint8_t clkOffset = 0;
    if (180-clkPlace > 0) clkOffset = (180-clkPlace)/2;
    // Serial.print("clkOffset: ");
    // Serial.println(clkOffset);
    uint8_t h_clock = 38;
    uint8_t clk_y = 18;
    y = clk_y+4;
    x0 = clkOffset+4;
    dw = digitWidth;
    nw = digitWidth+nekudotaimPlace;
    // Serial.print("y: ");
    // Serial.println(y);
    // Serial.print("x0: ");
    // Serial.println(x0);
    // Serial.print("dw: ");
    // Serial.println(dw);
    // Serial.print("nw: ");
    // Serial.println(nw);
    setArea(hour, clkOffset, clk_y, digitPlace, h_clock, BLACK);
    setArea(nekudotaim1, clkOffset+digitPlace, clk_y, nekudotaimPlace, h_clock, BLACK);
    setArea(minute, clkOffset+digitPlace+nekudotaimPlace, clk_y, digitPlace, h_clock, BLACK);
    setArea(nekudotaim2, clkOffset+2*digitPlace+nekudotaimPlace, clk_y, nekudotaimPlace, h_clock, BLACK);
    setArea(second1, clkOffset+digitPlace+nekudotaimPlace+digitPlace+nekudotaimPlace, clk_y, digitPlace/2, h_clock, BLACK);
    setArea(second2, clkOffset+2*digitPlace+2*nekudotaimPlace+digitPlace/2, clk_y, digitPlace/2, h_clock, BLACK);
    setArea(clockAll, clkOffset, y-1, clkPlace, h_clock+3, BLACK);

    // date
    uint8_t x_date_yom = clkPlace;
    if (clkPlace<180) x_date_yom = 180;
    setArea(loaziDate, x_date_yom, 19, 256-x_date_yom, 19, BLACK);
    setArea(ivriDate, x_date_yom, 20+19, 256-x_date_yom, 19, BLACK);

    // info
    uint8_t h_info = 18;
    uint8_t y_zmanUp = 56;
    uint8_t y_zmanDown = 74;
    uint8_t w_zman = 180;
    uint8_t w_parasha = 256-w_zman;

    setArea(middleTitleAll, 0, y_zmanUp-1, 255, h_info+1, BLACK);
    setArea(middleValueAll, 0, y_zmanDown-1, 255, h_info+1, BLACK);
    setArea(parashaTitle, w_zman, y_zmanUp, w_parasha, h_info, BLACK);
    setArea(parashaValue, w_zman, y_zmanDown, w_parasha, h_info, BLACK);
    setArea(parashaAll, w_zman, y_zmanUp, w_parasha, h_info*2, BLACK);

    if(presentationPrefs.dateFormat != 8) yom = parashaTitle; // יש לועזי
    else yom = loaziDate;

    setArea(zmanAll, 0, y_zmanUp, w_zman, h_info*2, BLACK);
    setArea(zmanUp, 0, y_zmanUp, w_zman, h_info, BLACK);
    setArea(zmanDown, 0, y_zmanDown, w_zman, h_info, BLACK);

    // infoAll = new Area(0, y_info-1, 256, h_info+1, BLACK);
    // infoRight = new Area(128, y_info, 128, h_info, BLACK);
    // infoLeft = new Area(0, y_info, 128, h_info, BLACK);
    // info2 = new Area(0, 110, 256, 19, BLACK);

    uint8_t w_time = 60;
    setArea(zmanRightUp,    w_time*2, y_zmanUp, w_time, h_info, BLACK);
    setArea(zmanRightDown,  w_time*2, y_zmanDown, w_time, h_info, BLACK);
    setArea(zmanMiddle,     w_time, y_zmanUp+h_info/2, w_time, h_info, BLACK);
    setArea(zmanMiddleUp,   w_time, y_zmanUp, w_time, h_info, BLACK);
    setArea(zmanMiddleDown, w_time, y_zmanDown, w_time, h_info, BLACK);
    setArea(zmanLeftUp,     0, y_zmanUp, w_time, h_info, BLACK);
    setArea(zmanLeftDown,   0, y_zmanDown, w_time, h_info, BLACK);

    uint8_t y_infoUp = 92;
    uint8_t y_infoDown = y_infoUp+h_info;

    uint8_t xBegin = 0;
    uint16_t widthAll = 256;
    uint8_t widthLeft = 85;
    uint8_t widthMiddle = 86;
    uint8_t widthRight = 85;

    setArea(zmanInfoRightUp, xBegin+widthLeft+widthMiddle, y_infoUp, widthRight, h_info, BLACK);
    setArea(zmanInfoRightDown, xBegin+widthLeft+widthMiddle, y_infoDown, widthRight, h_info, BLACK);
    setArea(zmanInfoMiddleUp, xBegin+widthLeft, y_infoUp, widthMiddle, h_info, BLACK);
    setArea(zmanInfoMiddleDown, xBegin+widthLeft, y_infoDown, widthMiddle, h_info, BLACK);
    setArea(zmanInfoLeftUp, xBegin, y_infoUp, widthLeft, h_info, BLACK);
    setArea(zmanInfoLeftDown, xBegin, y_infoDown, widthLeft, h_info, BLACK);

    uint8_t widthLeftS = 85;
    uint8_t widthMiddleS = 86;
    uint8_t widthRightS = 85;
    setArea(zmanRightUpS, xBegin+widthLeftS+widthMiddleS, y_infoUp, widthRightS, h_info, BLACK);
    setArea(zmanRightDownS, xBegin+widthLeftS+widthMiddleS, y_infoDown, widthRightS, h_info, BLACK);
    setArea(zmanMiddleUpS, xBegin+widthLeftS, y_infoUp, widthMiddleS, h_info, BLACK);
    setArea(zmanMiddleDownS, xBegin+widthLeftS, y_infoDown, widthMiddleS, h_info, BLACK);
    setArea(zmanLeftUpS, xBegin, y_infoUp, widthLeftS, h_info, BLACK);
    setArea(zmanLeftDownS, xBegin, y_infoDown, widthLeftS, h_info, BLACK);

    setArea(infoAll, xBegin, y_infoUp, widthAll, h_info*2, BLACK);
    setArea(infoUp, xBegin, y_infoUp, widthAll, h_info, BLACK);
    setArea(infoDown, xBegin, y_infoDown, widthAll, h_info, BLACK);
    setArea(infoCenter, xBegin, y_infoUp+h_info/2, widthAll, h_info, BLACK);

    uint8_t widthHalf = widthAll/2;
    setArea(infoUpHalfRight, xBegin+widthHalf, y_infoUp, widthHalf, h_info, BLACK);
    setArea(infoUpHalfLeft, xBegin, y_infoUp, widthHalf, h_info, BLACK);
    setArea(infoDownHalfRight, xBegin+widthHalf, y_infoDown, widthHalf, h_info, BLACK);
    setArea(infoDownHalfLeft, xBegin, y_infoDown, widthHalf, h_info, BLACK);

    uint8_t widthShort = 50;
    uint8_t widthHalfS = (widthAll-widthShort)/2;
    setArea(infoAllS, xBegin+widthShort, y_infoUp, widthAll-widthShort, h_info*2, BLACK);
    setArea(infoUpS, xBegin+widthShort, y_infoUp, widthAll-widthShort, h_info, BLACK);
    setArea(infoDownS, xBegin+widthShort, y_infoDown, widthAll-widthShort, h_info, BLACK);
    setArea(infoUpHalfRightS, xBegin+widthShort+widthHalfS, y_infoUp, widthHalfS, h_info, BLACK);
    setArea(infoUpHalfLeftS, xBegin+widthShort, y_infoUp, widthHalfS, h_info, BLACK);
    setArea(infoShortUpLeft, xBegin, y_infoUp, widthShort, h_info, BLACK);
    setArea(infoShortDownLeft, xBegin, y_infoDown, widthShort, h_info, BLACK);

}
void MainScreen::Big()
{
    // y = 22;
    // x0 = 25;
    // dw = 24;
    // nw = 59;
    // iluy
    uint8_t h_iluy = 18;
    setArea(iluyNishmat, 0, 110, 255, h_iluy, BLACK);

    // date
    uint8_t h_date = 18;
    uint8_t w_yom = 70;
    uint8_t w_loazi = 66;
    uint8_t w_ivri = 256-w_loazi-w_yom;
    setArea(upAll, 0, 0, 255, h_date, BLACK);
    setArea(yomBig, w_loazi+w_ivri, 0, w_yom, h_date, BLACK); yom = yomBig;   // F29: not setArea(yom, ...) - after Small, yom may point to parashaTitle or loaziDate
    setArea(ivriDate, w_loazi, 0, w_ivri, h_date, BLACK);
    setArea(loaziDate, 0, 0, w_loazi, h_date, BLACK);

    // clock
    uint8_t digitWidth = pgm_read_byte(&clockFont->glyph['8' - clockFont->first].xAdvance);
    uint8_t nekudotaimWidth = pgm_read_byte(&clockFont->glyph[':' - clockFont->first].xAdvance);
    // Serial.print("nekudotaimWidth = ");
    // Serial.println(nekudotaimWidth);
    uint8_t digitPlace = digitWidth*2;
    uint8_t nekudotaimPlace = nekudotaimWidth + 24;
    // Serial.print("nekudotaimPlace = ");
    // Serial.println(nekudotaimPlace);
    uint8_t clkOffset = (256-(3*digitPlace+2*nekudotaimPlace))/2;
    uint8_t h_clock = 38;
    uint8_t clk_y = 18;
    y = clk_y+4;
    // Serial.print("clkOffset: ");
    // Serial.println(clkOffset);
    x0 = clkOffset+4;
    dw = digitWidth;
    nw = digitWidth+nekudotaimPlace;
    // Serial.print("y: ");
    // Serial.println(y);
    // Serial.print("x0: ");
    // Serial.println(x0);
    // Serial.print("dw: ");
    // Serial.println(dw);
    // Serial.print("nw: ");
    // Serial.println(nw);
    setArea(clockAll, 0, y-1, 255, h_clock+3, BLACK);
    setArea(hour, clkOffset, clk_y, digitPlace, h_clock, BLACK);
    setArea(nekudotaim1, clkOffset+digitPlace, clk_y, nekudotaimPlace, h_clock, BLACK);
    setArea(minute, clkOffset+digitPlace+nekudotaimPlace, clk_y, digitPlace, h_clock, BLACK);
    setArea(nekudotaim2, clkOffset+2*digitPlace+nekudotaimPlace, clk_y, nekudotaimPlace, h_clock, BLACK);
    setArea(second1, clkOffset+digitPlace+nekudotaimPlace+digitPlace+nekudotaimPlace, clk_y, digitPlace/2, h_clock, BLACK);
    setArea(second2, clkOffset+2*digitPlace+2*nekudotaimPlace+digitPlace/2, clk_y, digitPlace/2, h_clock, BLACK);

    // info
    uint8_t h_info = 18;
    uint8_t y_zmanUp = 56;
    uint8_t y_zmanDown = 74;
    uint8_t w_zman = 180;
    uint8_t w_parasha = 256-w_zman;
    uint8_t y_info = 92;

    setArea(middleTitleAll, 0, y_zmanUp-1, 255, h_info+1, BLACK);
    setArea(middleValueAll, 0, y_zmanDown-1, 255, h_info+1, BLACK);
    setArea(parashaTitle, w_zman, y_zmanUp, w_parasha, h_info, BLACK);
    setArea(parashaValue, w_zman, y_zmanDown, w_parasha, h_info, BLACK);
    setArea(parashaAll, w_zman, y_zmanUp, w_parasha, h_info*2, BLACK);

    setArea(zmanAll, 0, y_zmanUp, w_zman, h_info*2, BLACK);
    setArea(zmanUp, 0, y_zmanUp, w_zman, h_info, BLACK);
    setArea(zmanDown, 0, y_zmanDown, w_zman, h_info, BLACK);

    setArea(infoAll, 0, y_info-1, 256, h_info+1, BLACK);
    setArea(infoRight, 128, y_info, 128, h_info, BLACK);
    setArea(infoLeft, 0, y_info, 128, h_info, BLACK);

    uint8_t w_time = 60;
    setArea(zmanRightUp,    w_time*2, y_zmanUp, w_time, h_info, BLACK);
    setArea(zmanRightDown,  w_time*2, y_zmanDown, w_time, h_info, BLACK);
    setArea(zmanMiddle,     w_time, y_zmanUp+h_info/2, w_time, h_info, BLACK);
    setArea(zmanMiddleUp,   w_time, y_zmanUp, w_time, h_info, BLACK);
    setArea(zmanMiddleDown, w_time, y_zmanDown, w_time, h_info, BLACK);
    setArea(zmanLeftUp,     0, y_zmanUp, w_time, h_info, BLACK);
    setArea(zmanLeftDown,   0, y_zmanDown, w_time, h_info, BLACK);
}
void MainScreen::update(Area* area, const char* str, Text &txt)
{
    area->clearArea();
    area->addText(str, txt);
}
void MainScreen::update(Area* area, Zman zman, Text &txt)
{
    char zmanStr[6];
    zman.toString(zmanStr);
    area->clearArea();
    area->addText(zmanStr, txt);
}
void MainScreen::printScreen()
{
    display->clearScreen();
}
uint8_t y_offset = 36;
uint8_t x_offset = 0;
bool dbg = false;
void MainScreen::updateHour(char* _hour)
{
    Text txt = Text(colorMiddle, clockFont, x_offset, y_offset);
    hour->clearArea();
    if(!dbg) hour->addText(_hour, txt);
    if(dbg) hour->addText("88", txt);
}
void MainScreen::updateMinute(char* _minute)
{
    Text txt = Text(colorMiddle, clockFont, x_offset, y_offset);
    minute->clearArea();
    if(!dbg) minute->addText(_minute, txt);
    if(dbg) minute->addText("88", txt);
}
void MainScreen::updateSecond1(char* _second1)
{
    Text txt = Text(colorMiddle, clockFont, x_offset, y_offset);
    second1->clearArea();
    if(!dbg) second1->addText(_second1, txt);
    if(dbg) second1->addText("8", txt);
}
void MainScreen::updateSecond2(char* _second2)
{
    Text txt = Text(colorMiddle, clockFont, 0, y_offset);
    second2->clearArea();
    if(!dbg) second2->addText(_second2, txt);
    if(dbg) second2->addText("8", txt);
}
void MainScreen::updateNekudotaim(char* _nekudotaim)
{
    uint8_t x = (nekudotaim1->width-11)/2;
    // Serial.print("nekudotaim1->width: ");
    // Serial.println(nekudotaim1->width);
    // Serial.print("x: ");
    // Serial.println(x);
    Text txt = Text(colorMiddle, clockFont, x, y_offset, LEFT);
    nekudotaim1->clearArea();
    // Serial.print("calculateTextLength(_nekudotaim, txt) = ");
    // Serial.println(nekudotaim1->calculateTextLength(_nekudotaim, txt));
    nekudotaim1->addText(_nekudotaim, txt);
    nekudotaim2->clearArea();
    nekudotaim2->addText(_nekudotaim, txt);
}
void MainScreen::updateHebDate(const char* _ivriDateL, const char* _ivriDateS)
{
    Text txt = Text(colorIvri, &ariel10, 0, 13, CENTER);
    ivriDate->clearArea();
    if(!ivriDate->textFits(_ivriDateL, txt))
    {
        ivriDate->addText(_ivriDateS, txt);
    }
    else
    {
        ivriDate->addText(_ivriDateL, txt);
    }
}
void MainScreen::updateLoaziDate(const char* _loaziDate)
{
    Text txt = Text(colorLoazi, &ariel10, 0, 13, CENTER);
    loaziDate->clearArea();
    loaziDate->addText(_loaziDate, txt);
}
void MainScreen::updateIluyNishmat(String* _iluyNishmat)
{
    Text txt = Text(colorIluy, &ariel10, 0, 13, CENTER);
    if (!iluyNishmat->textFits(_iluyNishmat, txt)) { txt = Text(colorIluy, &font9, 0, 12, CENTER); }
    if (!iluyNishmat->textFits(_iluyNishmat, txt)) { txt = Text(colorIluy, &font7, 0, 12, CENTER); }
    if (!iluyNishmat->textFits(_iluyNishmat, txt)) { txt = Text(colorIluy, &font6, 0, 9, CENTER); }
    if (!iluyNishmat->textFits(_iluyNishmat, txt)) { txt = Text(colorIluy, &font5, 0, 9, CENTER); }
    iluyNishmat->clearArea();
    iluyNishmat->addText(_iluyNishmat, txt);
}
void MainScreen::updateInfo(const char* _info)
{
    Text txt = Text(colorUp, &ariel10, 0, 13, CENTER);
    if (!infoAll->textFits(_info, txt)) { txt = Text(colorUp, &font9, 0, 12, CENTER); }
    if (!infoAll->textFits(_info, txt)) { txt = Text(colorUp, &font7, 0, 12, CENTER); }
    if (!infoAll->textFits(_info, txt)) { txt = Text(colorUp, &font6, 0, 9, CENTER); }
    if (!infoAll->textFits(_info, txt)) { txt = Text(colorUp, &font5, 0, 9, CENTER); }
    infoAll->clearArea();
    infoAll->addText(_info, txt);
}
void MainScreen::updateInfo(const char* _info1, const char* _info2)
{
    char strAll[150];
    sprintf(strAll, "%s %s",_info1, _info2);
    updateInfo(strAll);
}

void MainScreen::updateParashaTitle(const char* _parashaTitle)
{
    Text txt = Text(colorParasha, &ariel10, 1, 13, CENTER);
    parashaTitle->clearArea();
    parashaTitle->addText(_parashaTitle, txt);
}
void MainScreen::updateParashaValue(const char* _parashaValue)
{
    Text txt = Text(colorParashaV, &ariel10, 1, 13, CENTER);
    if (!parashaValue->textFits(_parashaValue, txt))
    {
        txt.font = &font7;
    }
    parashaValue->clearArea();
    parashaValue->addText(_parashaValue, txt);
}
