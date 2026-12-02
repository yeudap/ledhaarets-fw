#include "States.h"
#include "Logic.h"
#include "DB\Place.h"
#include "Preferences/DataPrefs.h"

extern UserPreferences userPreferences;
extern Logic bl;
extern int numOfOfeks;
extern Place places[];
extern int lonPre;
extern int lonInt;
extern int lonFrac;
extern int latPre;
extern int latInt;
extern int latFrac;
bool globalchangedOfek = false;

void irMukefetHomaStr(char* buffer)
{
    sprintf(buffer, "%s %s", strings.irMukefetHoma, ">");
    if(dataPrefs.place.homa==1) { sprintf(buffer, "%s %s", strings.irMukefetHoma, "<"); }
}
void OfekState::showStateScreen() 
{ 
    char irMukefetHoma[50];
    irMukefetHomaStr(irMukefetHoma);
    menuScreen.printMenu(strings.ofekTitle, irMukefetHoma, strings.bharOfek, strings.hagderMakom); 
}
void CustomAreaState::showStateScreen() 
{ 
    char irMukefetHoma[50];
    irMukefetHomaStr(irMukefetHoma);
    menuScreen.printMenu(strings.ofekTitle, strings.bharOfek, strings.hagderMakom, irMukefetHoma); 
}
void SetHomaCustomState::showStateScreen() 
{ 
    char irMukefetHoma[50];
    irMukefetHomaStr(irMukefetHoma);
    menuScreen.printMenu(strings.ofekTitle, strings.hagderMakom, irMukefetHoma, strings.bharOfek); 
}
void SetHomaCustomState::okAction()
{
    // write only, through the registry (2b.2)
    if(dataPrefs.place.homa==0) { UserPreferences::write(dataPrefs.place.homa, 1); }
    else { UserPreferences::write(dataPrefs.place.homa, 0); }
}
void SetOfekState::showStateScreen() 
{ 
    uint8_t minus = ofekTemp+numOfOfeks-1;
    minus %= numOfOfeks;
    uint8_t plus = ofekTemp+1;
    plus %= numOfOfeks;
    menuScreen.printMenu(strings.ofekTitle, places[minus].name, places[ofekTemp].name, places[plus].name); 
}
void SetOfekState::menuAction() 
{ 
    this->ofekTemp = dataPrefs.place.ofek;
}
void SetOfekState::upAction() 
{
    this->ofekTemp+=numOfOfeks-1;
    this->ofekTemp %= numOfOfeks;
}
void SetOfekState::downAction() 
{
    this->ofekTemp++;
    this->ofekTemp %= numOfOfeks;
}
void SetOfekState::okAction()
{
    // write, derivation (the city's values) and apply through the registry; the message at once (2b.2)
    UserPreferences::writeAndApply(dataPrefs.place.ofek, this->ofekTemp, PO_MENU);
}
void lonStr(char* buffer)
{
    sprintf(buffer, "%.2f : %s",dataPrefs.place.nz_long.getValue() , strings.kavOrech);
}
void latStr(char* buffer)
{
    sprintf(buffer, "%.2f : %s",dataPrefs.place.nz_lat.getValue() , strings.kavRohav);
}
void govaStr(char* buffer, int gova)
{
    sprintf(buffer, "%+d : %s", gova, strings.gova);
}
void hulStr(char* buffer)
{
    sprintf(buffer, "%s %s", strings.huzLaaretz, ">");
    if(dataPrefs.place.nz_hul==1) { sprintf(buffer, "%s %s", strings.huzLaaretz, "<"); }
}
void tzStr(char* buffer, int tz)
{
    sprintf(buffer, "%+d : %s", tz, strings.ezorZman);
}
void LonCustomState::showStateScreen()
{
    char lon[50];
    lonStr(lon);
    char lat[50];
    latStr(lat);
    char tz[50];
    tzStr(tz, dataPrefs.place.timezone);
    menuScreen.printMenu(strings.ofekTitle, tz, lon, lat); 
}
void LatCustomState::showStateScreen()
{
    char lon[50];
    lonStr(lon);
    char lat[50];
    latStr(lat);
    char gova[50];
    govaStr(gova, dataPrefs.place.nz_height);
    menuScreen.printMenu(strings.ofekTitle, lon, lat, gova); 
}
void GovaCustomState::showStateScreen()
{
    char lat[50];
    latStr(lat);
    char hul[50];
    hulStr(hul);
    char gova[50];
    govaStr(gova, dataPrefs.place.nz_height);
    menuScreen.printMenu(strings.ofekTitle, lat, gova, hul); 
}
void SetHulCustomState::showStateScreen()
{
    char tz[50];
    tzStr(tz, dataPrefs.place.timezone);
    char hul[50];
    hulStr(hul);
    char gova[50];
    govaStr(gova, dataPrefs.place.nz_height);
    menuScreen.printMenu(strings.ofekTitle, gova, hul, tz); 
}
void TimeZoneCustomState::showStateScreen()
{
    char lon[50];
    lonStr(lon);
    char tz[50];
    tzStr(tz, dataPrefs.place.timezone);
    char hul[50];
    hulStr(hul);
    menuScreen.printMenu(strings.ofekTitle, hul, tz, lon); 
}

// hul
void SetHulCustomState::okAction()
{
    // write only, through the registry (2b.2)
    if(dataPrefs.place.nz_hul==0) { UserPreferences::write(dataPrefs.place.nz_hul, 1); UserPreferences::write(dataPrefs.minhagim.hul, 1); }
    else { UserPreferences::write(dataPrefs.place.nz_hul, 0); UserPreferences::write(dataPrefs.minhagim.hul, 0); }
}

// Gova
void SetGovaCustomState::showStateScreen() 
{
    char lat[50];
    latStr(lat);
    char hul[50];
    hulStr(hul);
    char gova[50];
    govaStr(gova, this->tempGova);
    menuScreen.printMenu(strings.ofekTitle, lat, gova, hul); 
    menuScreen.timeZone->addRoundRectBorder();
    menuScreen.timeZone->addArrows();
}
void SetGovaCustomState::menuAction() 
{ 
    this->tempGova = dataPrefs.place.nz_height;
}
void SetGovaCustomState::upAction() 
{
    this->tempGova += 10;
    if (this->tempGova == 1000) { this->tempGova = -200; }
}
void SetGovaCustomState::downAction() 
{
    this->tempGova -= 10;
    if (this->tempGova == -210) { this->tempGova = 990; }
}
void SetGovaCustomState::okAction() 
{
    if(this->tempGova != dataPrefs.place.nz_height)
    {
        // write through the registry; place, config and day marked directly, no message (2b.2, temporary, P10)
        UserPreferences::write(dataPrefs.place.nz_height, this->tempGova);
        Logic::applyPrefs(PA_PLACE | PA_CONFIG | PA_DAY, PF_NONE, PO_MENU);
    }
}

// TimeZone
void SetTimeZoneCustomState::showStateScreen() 
{
    char lon[50];
    lonStr(lon);
    char lat[50];
    latStr(lat);
    char tz[50];
    tzStr(tz, this->tempTZ);
    menuScreen.printMenu(strings.ofekTitle, lon, tz, lat); 
    menuScreen.timeZone->addRoundRectBorder();
    menuScreen.timeZone->addArrows();
}
void SetTimeZoneCustomState::menuAction() 
{ 
    this->tempTZ = dataPrefs.place.timezone;
}
void SetTimeZoneCustomState::upAction() 
{
    this->tempTZ++;
    if (this->tempTZ == 13) { this->tempTZ = -12; }
}
void SetTimeZoneCustomState::downAction() 
{
    this->tempTZ--;
    if (this->tempTZ == -13) { this->tempTZ = 12; }
}
void SetTimeZoneCustomState::okAction() 
{
    if(this->tempTZ != dataPrefs.place.timezone)
    {
        // write through the registry; place, config and day marked directly, no message (2b.2, temporary, P10)
        UserPreferences::write(dataPrefs.place.timezone, this->tempTZ);
        Logic::applyPrefs(PA_PLACE | PA_CONFIG | PA_DAY, PF_NONE, PO_MENU);
    }
}

// Long
void SetLonPre::focusArea() { setClockScreen.hour->addArrows(); }
void SetLonInt::focusArea() { setClockScreen.minute->addArrows(); }
void SetLonFrac::focusArea() { setClockScreen.second->addArrows(); }


void SetLonCustomState::updatePre()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%s", "+");
    if (lonPre<0) { snprintf(buffer, sizeof(buffer), "%s", "-"); }
    setClockScreen.updateHour(buffer);
}
void SetLonCustomState::updateInt()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%d", lonInt);
    setClockScreen.updateMinute(buffer);
}
void SetLonCustomState::updateFrac()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%02d", lonFrac);
    setClockScreen.updateSecond(buffer);
}
void SetLonCustomState::showStateScreen() 
{ 
    // Serial.println("");
    // Serial.println("==================================");
    // Serial.println("showStateScreen");
    // Serial.print("dataPrefs.place.nz_long: ");
    // Serial.println(dataPrefs.place.nz_long);
    // Serial.print("lon: ");
    // if (lonPre <0) { Serial.print("-"); }
    // else { Serial.print("+"); }
    // Serial.print(lonInt);
    // Serial.print(".");
    // Serial.print(lonFrac);
    // Serial.println("");
    display->clearScreen();
    updatePre();
    updateInt();
    updateFrac();
    focusArea();
    setClockScreen.printPoint();
}

void SetLonCustomState::menuAction()
{
    if(globalchangedOfek==true)
    { 
        double_t lon = lonInt;
        lon += double(lonFrac)/100;
        lon *= lonPre;
        // write through the registry, then ofek = 0 with its apply (custom place; initPlace after the writes, F28)
        UserPreferences::write(dataPrefs.place.nz_long, lon);
        UserPreferences::write(dataPrefs.place.textPlace, dataPrefs.place.textPlace.getDefault());   // place model (7.11): a coordinate edit in the menu makes the place custom
        UserPreferences::writeAndApply(dataPrefs.place.ofek, 0, PO_MENU);
    }
    this->changed=false;
    this->tempPre = lonPre;
    this->tempInt = lonInt;
    this->tempFrac = lonFrac;
}
void SetLonPre::updatePre()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%s", "+");
    if (tempPre<0) { snprintf(buffer, sizeof(buffer), "%s", "-"); }
    setClockScreen.updateHour(buffer);
}
void SetLonPre::upAction()
{
    this->changed=true;
    tempPre *= -1;
}
void SetLonPre::downAction()
{
    this->changed=true;
    tempPre *= -1;
}
void SetLonPre::okAction()
{
    if(this->changed==true && tempPre!=lonPre)
    { 
        globalchangedOfek=true;
        lonPre = tempPre;
        this->changed=false;
    }
}
void SetLonInt::updateInt()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%d", tempInt);
    setClockScreen.updateMinute(buffer);
}
void SetLonInt::upAction()
{
    this->changed=true;
    this->tempInt += 1;
    if (this->tempInt == 180) { this->tempInt = 0; }
}
void SetLonInt::downAction()
{
    this->changed=true;
    this->tempInt -= 1;
    if (this->tempInt == -1) { this->tempInt = 179; }
}
void SetLonInt::okAction()
{
    if(this->changed==true && tempInt!=lonInt)
    { 
        globalchangedOfek=true;
        lonInt = tempInt;
        this->changed=false;
    }
}
void SetLonFrac::updateFrac()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%02d", tempFrac);
    setClockScreen.updateSecond(buffer);
}
void SetLonFrac::upAction()
{
    this->changed=true;
    this->tempFrac++;
    if (this->tempFrac == 100) { this->tempFrac = 0; }
}
void SetLonFrac::downAction()
{
    this->changed=true;
    this->tempFrac--;
    if (this->tempFrac == -1) { this->tempFrac = 99; }
}
void SetLonFrac::okAction()
{
    if(this->changed==true && tempFrac!=lonFrac)
    { 
        globalchangedOfek=true;
        lonFrac = tempFrac;
        this->changed=false;
    }
}

// Lat
void SetLatPre::focusArea() { setClockScreen.hour->addArrows(); }
void SetLatInt::focusArea() { setClockScreen.minute->addArrows(); }
void SetLatFrac::focusArea() { setClockScreen.second->addArrows(); }


void SetLatCustomState::updatePre()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%s", "+");
    if (latPre<0) { snprintf(buffer, sizeof(buffer), "%s", "-"); }
    setClockScreen.updateHour(buffer);
}
void SetLatCustomState::updateInt()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%d", latInt);
    setClockScreen.updateMinute(buffer);
}
void SetLatCustomState::updateFrac()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%02d", latFrac);
    setClockScreen.updateSecond(buffer);
}
void SetLatCustomState::showStateScreen() 
{ 
    display->clearScreen();
    updatePre();
    updateInt();
    updateFrac();
    focusArea();
    setClockScreen.printPoint();
}

void SetLatCustomState::menuAction()
{
    if(globalchangedOfek==true)
    { 
        double_t lat = latInt;
        lat += double(latFrac)/100;
        lat *= latPre;
        // write through the registry, then ofek = 0 with its apply (custom place; initPlace after the writes, F28)
        UserPreferences::write(dataPrefs.place.nz_lat, lat);
        UserPreferences::write(dataPrefs.place.textPlace, dataPrefs.place.textPlace.getDefault());   // place model (7.11): a coordinate edit in the menu makes the place custom
        UserPreferences::writeAndApply(dataPrefs.place.ofek, 0, PO_MENU);
    }
    this->changed=false;
    this->tempPre = latPre;
    this->tempInt = latInt;
    this->tempFrac = latFrac;
}
void SetLatPre::updatePre()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%s", "+");
    if (tempPre<0) { snprintf(buffer, sizeof(buffer), "%s", "-"); }
    setClockScreen.updateHour(buffer);
}
void SetLatPre::upAction()
{
    this->changed=true;
    tempPre *= -1;
}
void SetLatPre::downAction()
{
    this->changed=true;
    tempPre *= -1;
}
void SetLatPre::okAction()
{
    if(this->changed==true && tempPre!=latPre)
    { 
        globalchangedOfek=true;
        latPre = tempPre;
        this->changed=false;
    }
}
void SetLatInt::updateInt()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%d", tempInt);
    setClockScreen.updateMinute(buffer);
}
void SetLatInt::upAction()
{
    this->changed=true;
    this->tempInt += 1;
    if (this->tempInt == 90) { this->tempInt = 0; }
}
void SetLatInt::downAction()
{
    this->changed=true;
    this->tempInt -= 1;
    if (this->tempInt == -1) { this->tempInt = 89; }
}
void SetLatInt::okAction()
{
    if(this->changed==true && tempInt!=latInt)
    { 
        globalchangedOfek=true;
        latInt = tempInt;
        this->changed=false;
    }
}
void SetLatFrac::updateFrac()
{
    char buffer[5];
    snprintf(buffer, sizeof(buffer), "%02d", tempFrac);
    setClockScreen.updateSecond(buffer);
}
void SetLatFrac::upAction()
{
    this->changed=true;
    this->tempFrac++;
    if (this->tempFrac == 100) { this->tempFrac = 0; }
}
void SetLatFrac::downAction()
{
    this->changed=true;
    this->tempFrac--;
    if (this->tempFrac == -1) { this->tempFrac = 99; }
}
void SetLatFrac::okAction()
{
    if(this->changed==true && tempFrac!=latFrac)
    { 
        globalchangedOfek=true;
        latFrac = tempFrac;
        this->changed=false;
    }
}
