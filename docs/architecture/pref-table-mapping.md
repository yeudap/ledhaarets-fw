# מיפוי לתבנית האחידה של ההעדפות (טיוטה לאישור)

מיפוי לקריאה בלבד, אחרי 2b.2.x. לא שונה קוד. המטרה: לבסס את הטבלה האחידה (refactor-log, "Decisions",
"The uniform preference table"; [roadmap.md](roadmap.md), 2b) על מה שהקוד עושה היום, ולהציע תוכנית לבנייתה.
**הסעיף האחרון (4) הוא ההצעה המקורית. החלטות הבעלים עליה (29.11.2026) רשומות ב-refactor-log, "Decisions", ובמקום
שהן שונות, הן גוברות.**

קשור: [preferences.md](preferences.md) §6 (מסלולי כתיבה ותגובות), refactor-log (P10–P16, F29).

## 0. שיטה ומקורות

- הכותבים לכל העדפה בכל דגם: `tools/count_prefs.py`, ובנוסף סקריפט קריאה-בלבד שמחלץ כל פונקציה שכותבת
  העדפה (השמה, `write`, `writeAndApply`, `setValue`) ומה עוד היא עושה (`configStates`, `updateDayValues`,
  `initPlace`, הודעה, ועוד). כל שורה שסומנה נבדקה ידנית בקוד. העצים: HEAD אחרי 2b.2 (`9f35a0e`).
- הקוראים לכל העדפה: `count_prefs` (בלי `UserPreferences`, `RegsScreen` ו-`CoreService`).
- `Logic::configStates`: נקרא שורה אחרי שורה בשלושת הדגמים, יחד עם הפונקציות שהוא קורא להן.
- **סוגי ההודעות** (הטקסט בקידוד המקלדת של הקוד, ובעברית):

  | סוג | טקסט בקוד | בעברית | איפה היום |
  |---|---|---|---|
  | ZMANIM | `"...ohbnz  ifsgn"` | מעדכן זמנים... | שיטה, עיר, 12 השיטות |
  | COLORS | `"...ohgcm  ifsgn"` | מעדכן צבעים... | הצבעים |
  | DATA | `"...ohbuwb  ifsgn"` | מעדכן נתונים... | מקום מותאם, פורמט שעון ותאריך, שעון קיץ, BT |
  | DISPLAY | `"...vdumw  ifsgn"` | מעדכן תצוגה... | גופן השעון |
  | CHANGES | `"...ohhubha  ifsgn"` | מעדכן שינויים... | בהירות |

  כולן `SUCCESS`, `"! gmuc"` (בוצע!), במשך ברירת המחדל (1,000ms). ב-2b.2 הסוג `PF_CUSTOM_PLACE` הוא בפועל
  ההודעה DATA.

**קיצורים בטבלאות:** W = כתיבה. C = `configStates()`. D = `updateDayValues = true`. P = `initPlace()`.
M(סוג) = הודעה. "בלבד" = כתיבה בלי שום החלה. הסדר בעמודה הוא הסדר בקוד. כש"שלושת הדגמים" לא כתוב, ההבדלים
מפורטים.

## 1. מה התפריט עושה היום, לכל העדפה

### 1.1 מקום (`dataPrefs.place`)

| העדפה | עורך בתפריט | מה קורה היום | BLE היום |
|---|---|---|---|
| `ofek` | `SetOfekState::okAction` | `writeAndApply`: W, גזירה (עיר: `nerot`, `homa`, `nz_hul`, `hul`), P, C, D, M(ZMANIM); 0 (הרשומה 0 ברשימה): בלי גזירה, `globalchangedOfek = false`, M(DATA) | אותו דבר (2b.2), ההודעה מ-`loop` |
| `nz_lat`, `nz_long` | `SetLatCustomState::menuAction` / `SetLonCustomState::menuAction` (ביציאה מעורך הספרות, רק אם `globalchangedOfek`) | W, ואז `writeAndApply(ofek, 0)`: P, C, D, M(DATA) | W בלבד (האפליקציה מסיימת ב-`ofek` = 0) |
| `nz_height`, `timezone` | `SetGovaCustomState::okAction` / `SetTimeZoneCustomState::okAction` | אם השתנה: W, ואז `Logic::applyPrefs(P, C, D)` ישירות, בלי הודעה (זמני, P10) | W בלבד |
| `homa` | `SetHomaCustomState::okAction` | W בלבד (P11) | W בלבד |
| `nz_hul` | `SetHulCustomState::okAction` | W של `nz_hul` ושל `hul` יחד, בלבד (P11, P15) | W בלבד |
| `textPlace` | אין | — | W בלבד; נכנס לתוקף ב-`initPlace` הבא |
| `shaonKaiz` | `SetShaonKaiz::okAction` | W, `setShaonKaitz()` / `setShaonHoref()` (מזיז את ה-RTC, P12), D, M(DATA) | W בלבד |

שלושת הדגמים זהים (`OfekState.cpp` ו-`SetClockState.cpp` בחלק הזה).

### 1.2 שיטה וזמנים (`dataPrefs.zmanim`)

| העדפה | עורך בתפריט | מה קורה היום | BLE היום |
|---|---|---|---|
| `shita` | `ShitaState::okAction` | `writeAndApply`: W, גזירה (`setDefault`: 12 השיטות; בשיטות אור החיים וכיסא רחמים גם `nerot` = 0, כשלמקום יש את הלוח שלהן), C, D, M(ZMANIM). גם `EdotChabad::okAction` כותב `shita` = 4 בהשמה, בלי גזירה (P14) | אותו דבר (2b.2) |
| 12 השיטות (`zriha`, `shkiaa`, `zeetCochavim`, `rabenuTam`, `zmanTalit`, `alotHashahar`, `sozksMga`, `soztMga`, `minhaG`, `plagMinha`, `zeetShabat`, `zeetZom`) | `Set<X>State::okAction` (`MinhagState.cpp`) | **M(ZMANIM) לפני הכתיבה**, ואז W, C, D | W בלבד (P10: המועמד הראשון) |
| `nerot` | `MinhagNerotSetState::okAction` | W, C, D, **בלי הודעה** | W בלבד |

שלושת הדגמים זהים.

### 1.3 מנהגים (`dataPrefs.minhagim`)

| העדפה | עורך בתפריט | מה קורה היום | BLE היום |
|---|---|---|---|
| `eda` | `Edot<X>::okAction` (6 עורכים) | W בלבד (P11). `EdotChabad` גם `shita` = 4 | W בלבד |
| `hul` | `EdotBneiHul::okAction` | W, D, בלי הודעה. נכתב גם עם `nz_hul` ב-`SetHulCustomState` ובגזירת העיר | W בלבד |
| `shanim` | `MinhagShanimSetState::okAction` | W, `dayInfo.setShanimLahurban()`, D, בלי הודעה | W בלבד |

### 1.4 תצוגה (`displayPrefs`)

| העדפה | עורך בתפריט | מה קורה היום | הבדלים בין הדגמים |
|---|---|---|---|
| `colorUp`, `colorMiddle`, `colorBottomT`, `colorBottomV` | `SetColor<X>Line::okAction` | W, C, M(COLORS) | שלושת הדגמים |
| `colorYom`, `colorParasha`, `colorIluy` | כנ"ל | W, C, M(COLORS) | JC6416, JC6432. ב-JC4020 אין עורך ואין קורא |
| `colorIvri`, `colorLoazi`, `colorParashaV` | כנ"ל | W, C, M(COLORS) | JC6432 בלבד. ב-JC6416 / JC4020 אין עורך ואין קורא |
| `colorDown` | `SetColorDownLine::okAction` | W, C, M(COLORS) | JC6432 בלבד (מ-7.11a, Sync 9; אינדקס 77): ערך המידע ב-Small. ב-JC6416 / JC4020 הוא לא בטבלה (החלטה פתוחה, refactor-log, Sync 9) |
| `clockFont` | `SetFontState::okAction` | `morphing` לפי הגופן, W, `mainScreen.clockFont = font_list[…]`, M(DISPLAY) | גופן ה-morphing: 4 ב-JC6416 / JC4020, 0 ב-JC6432. ב-JC6432 גם `showStateScreen` של העורך קורא ל-`setScreen` (F29) |
| `brightness` | `SetBrightnessState::okAction` | `setBrightness8` (גם בזמן הדפדוף), W, M(CHANGES) | שלושת הדגמים |

### 1.5 הצגה (`presentationPrefs`)

| העדפה | עורך בתפריט | מה קורה היום | הבדלים בין הדגמים |
|---|---|---|---|
| `dateFormat` | `SetDateFormat::okAction` | W, M(DATA) | JC6432: גם `setScreen` (F29) |
| `clockFormat` | `SetClkFormat::okAction` | W, M(DATA) | שלושת הדגמים |
| `timeFormat` | `SetTimeFormat` | **W בכל לחיצה** ב-`upAction` / `downAction` (תצוגה מקדימה, שמירה ל-NVS בכל לחיצה); `menuAction` / `okAction` השמה עצמית (F18); בלי הודעה | שלושת הדגמים (P16) |
| `leil` | `MinhagLeilState::okAction` | החלפה, W בלבד | שלושת הדגמים |
| `safa` | אין | — | אין קורא בשום דגם |
| `layout.upLine`, `layout.middleLine` | `SetTohenUpLine` / `SetTohenMiddleLine` (W בכל לחיצה, `menuAction` מחזיר את הערך המקורי); `SetTohenBottomLineYomLezad` (החלפת `middleLine`) | W בלבד; נקרא בציור. **תיקון (דף ההחלטות, F33):** `upLine` לא נקרא מחוץ לעורך, ו-`SetTohenUpLine::okAction` קורא ל-`configStates` | JC4020 בלבד (P16). ב-JC6416 / JC6432 אין עורך ואין קורא |
| `layout.screen` | `MainState::upAction` / `downAction` (כפתורי המסך הראשי) | W, `initInfoSetFuncList()`, `setScreen` (F29) | JC6432 בלבד |

### 1.6 מה מוצג ומתי (`logicPrefs`)

| העדפה | עורך בתפריט | מה קורה היום | הבדלים בין הדגמים |
|---|---|---|---|
| `TAZ`, `SOZT`, `SOZKS`, `HMM`, `PSZ`, `HAZ`, `ZSZ1`, `IORT`, `dafHayomi`, `yerushalmi`, `haftara`, `ivri`, `tfila`, `moadim`, `showIsraeli` | `SetTohen*::okAction` (`SetTochenTimeState` / `SetTochenInfoState`; ב-JC4020 `SetTochenState`) | W בלבד; נקרא בציור (פונקציות ה-flag) | שלושת הדגמים |
| `loazi` | `SetTohenBottomLineLoazi::okAction` | W בלבד | JC6416, JC6432. ב-JC6432 אין קורא חוץ מהעורך. ב-JC4020 אין |
| `yom`, `parasha`, `IPO`, `ZPS`, `ZSZ`, `ZYS` | `SetTohenBottomLine*` | W בלבד | JC4020 בלבד |
| `netzClk` | `SetTohenBottomLineNetzSet::okAction` | W, C (`showTimeToNetz`) | שלושת הדגמים |
| `intervalTime`, `intervalInfo`, `intervalIluy` | `SetTohen{Time,Info,Iluy}StateKezevSet::okAction` | W, C | JC6416, JC6432 |
| `interval` | `SetTohenBottomLineKezevSet::okAction` | W, C | JC4020 בלבד |

### 1.7 מערכת, תוכן ורישום

| העדפה | עורך בתפריט | מה קורה היום |
|---|---|---|
| `bt` | `SetBTState::okAction` | W, `bleApplyState(on/off)`, M(DATA). מ-BLE: נכנס לתוקף באתחול (חריג מכוון, `preferences.md` 6.6) |
| `forceWrite` | אין | אין קורא (מ-7.11, Sync 8: `migratePlaceFields` באתחול, גרסת הנתונים) |
| `textInput1` … `textInput50` | `SetInputText` (עורך הטקסט); מ-BLE דרך `TEXT_OP_*` | `numOfValidTexts`, `stateIndexNameSet`, `flagNameSetChanged` (`preferences.md` 6.1). ב-JC4020 הכתיבה ב-BLE חסומה (F3) |

### 1.8 העדפות בלי שימוש בדגם

שורה ריקה בטבלה (כל השדות `nullptr`): `safa`, `forceWrite` בכל הדגמים; `colorIvri`, `colorLoazi`,
`colorParashaV` ב-JC6416 / JC4020; `colorYom`, `colorParasha`, `colorIluy`, `intervalTime`, `intervalInfo`,
`intervalIluy`, `loazi` ב-JC4020; `yom`, `parasha`, `IPO`, `ZPS`, `ZSZ`, `ZYS`, `interval`, `upLine`,
`middleLine` ב-JC6416 / JC6432; `screen` ב-JC6416 / JC4020. `colorDown` (JC6432, מ-Sync 9) לא קיים בטבלה של
JC6416 / JC4020, ולכן הוא לא שורה ריקה שם (החלטה פתוחה, refactor-log, Sync 9).

## 2. פירוק `configStates`

`Logic::configStates` ([Logic.cpp](../../JC6416/src/Logic.cpp)) רץ באתחול (`Logic::init`), ומכל עורך או
הטמעה שמסומנים C. הוא עושה שבעה דברים שונים. העמודה האחרונה היא הפעולה הממוקדת שיכולה להחליף אותו לאותה
העדפה.

| חלק | מה הוא עושה | העדפות | JC6416 | JC4020 | JC6432 | פעולה ממוקדת |
|---|---|---|---|---|---|---|
| C1 צבעים | `mainScreen.color<X> = color_list[…]` | הצבעים | 7 | 4 | 11 (עם `colorDown`, מ-Sync 9) | שורה אחת לכל צבע |
| C2 גופן | `mainScreen.clockFont = font_list[…]` | `clockFont` | כן | כן | כן | כבר נעשה ב-`SetFontState::okAction` |
| C3 טקסטים של השורה התחתונה | `mainState.setText()`: חמישה `Text` לפי `colorBottomT` / `colorBottomV` | `colorBottomT`, `colorBottomV` | כן | כן | כן. גם `txtInfo` ו-`txtInfoUp` לפי `colorUp`, ו-`txtInfoDown` לפי `colorDown` (מ-Sync 9) | רק לצבעים האלה |
| C4 מרווחים | `mainState.interval{Time,Info,Name}Set` | `intervalTime/Info/Iluy` (JC4020: `interval`) | 3 | 1 | 3 | שורה אחת לכל מרווח |
| C5 רשימות הפונקציות | `initTimeSetFuncList()` / `initInfoSetFuncList()`: מילוי טבלאות קבועות של מצביעים | אין (JC6432: `initInfoSetFuncList` לפי `screen`) | שתיהן | `Time` בלבד | שתיהן | באתחול בלבד; ב-JC6432 גם אחרי שינוי `screen` |
| C6 נץ | `mainState.showTimeToNetz = netzClk != 0` | `netzClk` | כן | כן | כן | שורה אחת |
| C7 מספר הטקסטים | `mainState.numOfValidTexts = handleGetTextCount()` (50 עותקי `String`) | הטקסטים | כן | אין | כן | אחרי כתיבת טקסט (כבר נעשה ב-`TEXT_OP_*`) |
| C8 ערכים זמניים של העורכים | כ-35 השמות `this-><editor>.<x>Temp = <pref>` (12 השיטות, צבעים, מרווחים, שיטה, עיר, גופן, נץ, שנים, שעון קיץ, פורמטים, גובה, אזור זמן; וגם `lon/latPre/Int/Frac` מהגלובליים של `initPlace`) | כמעט כולן | כן | כן (גם `upLine` / `middleLine`) | כן | **מיותר כמעט לכולם:** כל עורך טוען את הערך הזמני שלו ב-`menuAction` כשנכנסים אליו (נבדק לכל השורות). חריג: עורכי הספרות של קו האורך והרוחב, שנטענים מהגלובליים של `initPlace`, ולכן שייכים ל-P |
| C9 פריסה | `mainScreen.setScreen(screen)` | `screen` (והתוצאה של כל הצבעים, שמוצגים מחדש) | אין | אין | כן | רק אחרי שינוי `screen`. **F29**: מנקה את המסך ומקצה 30 (`Big`) או 52 (`Small`) `Area` חדשים בלי לשחרר |

**מסקנות:**

- **12 השיטות ו-`nerot`:** החלק היחיד ב-`configStates` שקשור אליהן הוא C8 (הערך הזמני של העורך), והעורך טוען
  אותו בעצמו. ההשפעה האמיתית שלהן היא D בלבד: `Shita::calc` קורא אותן ישירות מההעדפות (גם `nerot`, בכניסת
  השבת). לכן ההחלה הממוקדת של קבוצת הזמנים היא D בלבד, בלי `configStates`.
- **הזמן של `configStates`** (3.7–3.9ms ב-JC6416) לא מוסבר מהקריאה: אין בו ציור, ו-C7 (50 עותקי `String`)
  הוא החשוד העיקרי. מוצע למדוד כל חלק בנפרד בצעד הראשון של הקוד, לפני שמסתמכים על זה.
- **JC6432 (F29):** כל `configStates` מנקה את המסך ומקצה 30 או 52 `Area` חדשים, בלי לשחרר את הקודמים (הערכה:
  כ-0.7–1.5KB בכל קריאה, לפי גודל `Area`, 12 בתים, ותקורת ה-heap; לא נמדד). זה קורה היום מכל עורך C, מכל כתיבה של `ofek` / `shita` מ-BLE, מכל לחיצה בעורך
  הגופן, משינוי פורמט התאריך ומשינוי `screen`. P10 לזמנים עם C היה מכפיל את זה פי 13 בכל שמירה.

## 3. מה זה אומר לטבלה

- כל עורך בתפריט הוא היום "W ואז החלה ואז הודעה", בכמה צורות. כמעט כל ההבדלים הם סדר (הודעה לפני הכתיבה
  ב-`MinhagState`) ושימוש ב-C כפעולה רחבה.
- ההחלות הממוקדות שקיימות כבר: `setBrightness8` (בהירות), `mainScreen.clockFont` + `morphing` (גופן),
  `bleApplyState` (BT), `setShaonKaitz/Horef` (שעון קיץ, P12), `dayInfo.setShanimLahurban` (שנים),
  `setScreen` (פריסה, JC6432).
- הפעולות הכבדות: P (מקום), C (config), D (יום). RESTART: היום רק באיפוסים (לא שורה של העדפה).
- **עורכים שכותבים בזמן הדפדוף** (`timeFormat`, ב-JC4020 `upLine` / `middleLine`, ב-JC6432 `screen`): שמירה
  ל-NVS בכל לחיצה. בטבלה, כתיבה כזו הייתה מריצה החלה בכל לחיצה. מוצע (P16) תצוגה מקדימה בלי כתיבה, וכתיבה ב-OK.

## 4. הצעת תוכנית (לאישור)

### 4.1 צורת השורה

```cpp
// Preferences/UserPreferences.h — Preferences מכיר רק את הצורה
struct PrefHandler
{
    const UserPrefBase *pref;
    bool (*check)(const void *value);   // בדיקה נוספת על הטווח שבמטא-דאטה; הקובץ של הקבוצה יודע את הטיפוס
    PrefFeedback (*derive)();           // כתיבות נגזרות ב-setValue בלבד; מחזיר סוג הודעה, או PF_NONE לסוג שבשורה
    void (*apply)();                    // החלה ממוקדת (nullptr: אין)
    uint8_t heavy;                      // PA_PLACE | PA_CONFIG | PA_DAY | PA_RESTART, רצים פעם אחת בסוף הסבב
    PrefFeedback feedback;              // סוג ההודעה
    uint8_t flags;                      // PH_ALWAYS, PH_BLE_APPLY (ראו 4.3)
};
struct PrefHandlerTable { const PrefHandler *rows; uint8_t count; };
```

- אגרגט בלי קונסטרקטורים, עם כתובות של אובייקטים גלובליים ומצביעים לפונקציות: יושב ב-`.rodata` (flash).
  לאמת עם `nm` (סעיף 4.5).
- `check` מקבל `const void *` כדי שהשורה תהיה אחידה לכל הטיפוסים. הבדיקות היום כולן `uint8_t`.
- `derive` מחזיר סוג הודעה, כי ההודעה של `ofek` תלויה בערך (עיר: ZMANIM, 0: DATA), כמו ב-2b.2.

### 4.2 מיקום

- `src/PrefHandlers/<Group>Handlers.cpp` (קובץ חדש בתיקייה חדשה, לא הזזה; "Logic" כשכבה). קבוצות: `Place`,
  `Zmanim`, `Minhagim`, `Display`, `Presentation`, `Logic` (מה מוצג), `System`, `Content` (50 הטקסטים).
- `Logic::init` רושם את רשימת הטבלאות בקריאה אחת (`UserPreferences::registerHandlers`). אין קישור מ-Preferences
  ל-Logic, ו-`prefs_contract` לא מושפע.
- הבדיקות והגזירות של 2b.1–2b.2 (`ofekInRange`, `shitaInRange`, `zeetInRange`, `ofekDerive`, `shitaDerive`)
  עוברות מ-DB לקבצי הקבוצות. `registerCheck`, `registerAction`, `registerPlacePrefs` ו-`registerShitaPrefs`
  יוצאים. הקשת Logic → DB היא בכיוון הנכון.

### 4.3 התנהגות זהה, ו-P10 בתוכה

- **מילוי לפי ההתנהגות של היום:** לכל העדפה השורה מתארת את מה שהעורך שלה בתפריט עושה (סעיף 1): C נשאר C,
  ההחלות הממוקדות שקיימות עוברות ל-`apply`, וסוג ההודעה לפי הטבלה בסעיף 0. העורכים בתפריט כותבים דרך
  `write(..., PO_MENU)`, והשורה מבצעת את השאר.
- **BLE:** הדגל `PH_BLE_APPLY` קובע אם כתיבה מ-BLE מריצה את `derive` / `apply` / `heavy` / `feedback`. בצעד
  הבנייה הוא דלוק רק ל-`ofek` ול-`shita`, כמו היום. כך המעבר לטבלה לא משנה שום התנהגות ב-BLE.
- **P10 לזמנים** הוא צעד נפרד וקטן: הדלקת `PH_BLE_APPLY` ב-13 השורות (12 השיטות ו-`nerot`), עם `heavy` = D
  בלבד (סעיף 2), ו-ZMANIM. 13 כתיבות בתוך חלון השקט נותנות מסך הצלחה אחד. בלי `configStates`, ולכן בלי ה-4ms
  פי 13, ובלי F29.
- **חריגים צפויים בצעד הבנייה (תפריט):** ב-12 השיטות ההודעה תבוא אחרי הכתיבה וההחלה (היום לפני). זה לא אמור
  להיראות, כי ההחלה היא סימון D.
- `timeFormat`, `upLine`, `middleLine` ו-`screen` (עורכי דפדוף) נשארים בהשמה ישירה בצעד הבנייה, עם שורה בלי
  החלה, עד החלטה על P16.

### 4.4 צעדים מוצעים

1. **4a, כלים:**
   - `tools/pref_handlers_check.py`: מוודא שלכל העדפה ברישום (125, לפי `prefs_contract`) יש בדיוק שורה אחת
     בקבצי `PrefHandlers/`, בכל דגם. המקור נקרא כטקסט, כי הקבצים לא נבנים על המחשב.
   - הרחבת `prefs_write_test`: כל ערך בטבלאות הפנימיות (`places[]`: `nerot`, `homa`, `hul` → `nz_hul`; כל
     השמה ב-12 ה-`setDefault`) בטווח של ההעדפה שלו (החלטה 2). הטווחים מהטיוטה של 2a.4, כשהם לא `PR_OPEN`.
2. **4b, קוד, שלושת הדגמים:** צורת השורה, הרישום, וכל 125 השורות לפי ההתנהגות של היום. העורכים עוברים
   ל-`write`. הבדיקות והגזירות עוברות מ-DB. מדידת זמן לכל חלק של `configStates` (בלוג, זמני). התנהגות זהה
   חוץ מהחריג ב-4.3. אפשר לפצל לפי קבוצות (מקום ושיטה קודם, כי הם כבר עובדים כך).
3. **4c:** P10 לקבוצת הזמנים (סעיף 4.3).
4. **4d ואילך:** פירוק `configStates` לפעולות ממוקדות, שורה אחרי שורה (C1, C3, C4, C6, C7); C8 יוצא לגמרי;
   `configStates` נשאר רק לאתחול. כל העברה עם בדיקה שההתנהגות זהה.
5. **2b.3** (מטריצת האכיפה) נבנה על `check` שבשורה ועל הטווח שבמטא-דאטה, ולכן אחרי 4b.

### 4.5 אימות לצעדי הקוד

`pio run` בלי אזהרות; `prefs_contract check`; `prefs_write_test`; `pref_handlers_check`; `nm`: הטבלאות
ב-`.rodata` (כתובות ב-flash, `0x3F4…`) ולא ב-`.data`; `count_deps` ו-`gen_deps_doc`; flash_check למידע;
בדיקה בשעון לכל קבוצה שעוברת.

### 4.6 מול מפת הדרכים

- **מכין:** מנגנון הפעולות (P10, P11), SYNC לפי סכמה (השורה היא המקום לסכמה), מטריצת האכיפה (`check` לכל שורה),
  ושכבת BLE אחידה (BLE קורא רק ל-`write`).
- **לא חוסם:** פיצול ה-NVS (השורה מצביעה להעדפה, וההעדפה מחזיקה את ה-`prefs` שלה), והאבחון (ה-logger יחליף את
  ההדפסות של המדידה).
- **צריך החלטה לפני P10 ב-JC6432, או לפני כל צעד שמוסיף קריאות ל-`configStates`:** F29. (תוקן בפרודקשן 7.11,
  Sync 8: האזורים לא מוקצים מחדש. הניקוי של המסך ב-`setScreen` נשאר.)
