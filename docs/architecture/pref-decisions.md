# דף ההחלטות: השורה של כל העדפה בטבלה האחידה (טיוטה לבדיקה)

שורה לכל העדפה, לכל דגם, לפי החלטות הבעלים אחרי המיפוי (refactor-log, "Decisions": "The uniform table after
the mapping", "Preference feedback"; ו-P16, המנגנון של התצוגה המקדימה). המטרה: לקבוע לכל העדפה את ה-`check`,
ה-`derive`, ה-`apply`, ה-`feedback` והתצוגה המקדימה של השורה שלה, לפני כתיבת הקוד. **הדף הוא הצעה. עמודת
"החלטה" מתמלאת על ידי הבעלים.**

קשור: [pref-table-mapping.md](pref-table-mapping.md) (המיפוי, §1–§2), [preferences.md](preferences.md) §6,
[roadmap.md](roadmap.md) (2b).

## 0. שיטה, קיצורים והערות כלליות

**מקורות.** העץ: הקומיט `201493c`. "מה קורה היום" מהמיפוי (§1), ונבדק שוב בקוד בשורות שסומנו. "איפה הערך
נקרא": סקריפט קריאה-בלבד שמוצא לכל העדפה את כל הפונקציות שקוראות אותה, בשלושת הדגמים (בלי `UserPreferences`,
`RegsScreen` ו-`CoreService`), ואחר כך בדיקה ידנית מתי כל פונקציה כזו רצה.

**קיצורים:**

| קיצור | פירוש |
|---|---|
| W | כתיבה |
| C | `Logic::configStates()` כולו |
| C1…C9 | חלק של `configStates` (המיפוי, §2): C1 צבעים, C2 גופן, C3 `setText`, C4 מרווחים, C5 רשימות הפונקציות, C6 נץ, C7 מספר הטקסטים, C8 ערכים זמניים של העורכים, C9 `setScreen` (JC6432) |
| D | `bl.mainState.updateDayValues = true`. ב-`MainState::stateLoop` הבא זה מריץ את `setNewDay()` (חמש קריאות ל-`initDay`, ואחריהן `dayInfo.setNewDay()`, שמריץ בין השאר את `setHul`, `setBaladi`, `setHaftara` ו-`setShanimLahurban`), ואחר כך את `showStateScreen()`, כלומר ציור מחדש של כל המסך הראשי |
| P | `initPlace()`: בונה את `places[0]` מהשדות ומעדכן את המצביע `place` ואת הגלובליים `lonPre/Int/Frac` ו-`latPre/Int/Frac` |
| P+ | P, ואחריו שש השורות של C8 שטוענות את עורכי הספרות של קו האורך והרוחב מהגלובליים (`setLonPre.tempPre = lonPre` … `setLatFrac.tempFrac = latFrac`). העורכים האלה לא טוענים את הערך בעצמם (המיפוי, §2, C8) |
| M(סוג) | הודעה מהסוג הזה (המיפוי, §0) |
| ציור | הערך נקרא כשמציירים את האזור שלו: ב-`showStateScreen` של המסך הראשי, או בפונקציות `update*` שלו |
| סבב | הערך נקרא בפונקציית התנאי (`flag*`) של פריט בסבב השורה התחתונה, בכל פעם שהסבב מגיע לפריט. השינוי נראה תוך מרווח אחד, בלי שום החלה |
| עורך | הערך נקרא רק בעורך שלו בתפריט (בתצוגה או בטעינה ב-`menuAction`) |

**הערות כלליות:**

1. **מסך ההצלחה מצייר מחדש.** אחרי מסך ההצלחה, `loop` (מ-BLE) או החזרה מהתפריט קוראים ל-`showStateScreen()`
   של המצב הנוכחי. לכן העדפה שנקראת רק בציור לא צריכה `apply`, כל עוד יש מסך הצלחה. **אם `feedback` = לא**
   (בעיקר בהעדפות ויזואליות), מ-BLE אין שום ציור מחדש, וה-`apply` צריך לבקש אותו. מוצע כלי עזר משותף: "בקשת
   ציור מחדש", סימון שמשרת אותו `loop`, כמו הסימון של מסך ההצלחה (2b.2) אבל בלי ההודעה. כך לא מציירים מתוך
   הטיפול של BLE. המשוב נקבע רק לפי השדה `feedback` בשורה, בלי זיהוי של המקור (תפריט או BLE) (החלטת הבעלים,
   30.11.2026).
2. **C8 יוצא מכל השורות.** כל עורך טוען את הערך הזמני שלו ב-`menuAction` (נבדק במיפוי לכל השורות). החריג
   היחיד הוא עורכי הספרות של קו האורך והרוחב, ולכן P+.
3. **בלי C בשום שורה.** כל `apply` מכיל רק את השורות שלו מתוך `configStates`. `configStates` נשאר לאתחול
   (`Logic::init`). תוצאה צדדית ב-JC6432: `setScreen` (C9, F29) רץ רק אחרי שינוי של `screen` (או של
   `dateFormat`, ראו 5). F29 תוקן בפרודקשן 7.11 (Sync 8): `setScreen` משתמש שוב באזורים ולא מקצה חדשים. הוא
   עדיין מנקה את המסך בכל קריאה. בטבלאות, "F29" ו"עד F29" מתייחסים לניקוי ולקריאות המיותרות; הדליפה כבר לא קיימת.
4. **ההקשר.** ה-`apply` רץ בהקשר של הכותב (2b.2): `okAction`, או הטיפול בכתיבה של BLE. שורות שנוגעות בתצוגה
   עצמה (`setBrightness8`, `setScreen`) רצות אז במשימה של BLE. זה מסומן בעמודת הסיכון.
5. **סדר הקבוצה מהאפליקציה.** כתיבות ברצף (קבוצת המקום, לשונית הזמנים) מריצות `apply` לכל כתיבה. ההחלה
   הזולה (D הוא סימון, P לוקח 34–54µs) מאפשרת את זה. מסך ההצלחה אחד לקבוצה, בחלון השקט (2b.2).
6. **תצוגה מקדימה בעורך** (P16, החלטת הבעלים, 30.11.2026). בהעדפה שבעמודה "תצוגה מקדימה" שלה נקבע "כן":
   - דפדוף: הערך נכנס ל-`_value` של ההעדפה (RAM), ורץ ה-`apply` של השורה. בלי שמירה ל-NVS ובלי מסך הצלחה.
   - חזרה (ביטול): הערך המקורי חוזר ל-`_value`, וה-`apply` רץ שוב.
   - OK: שמירה מפורשת ל-NVS (`save`, בלי השוואה ל-`_value`, שכבר עודכן בדפדוף), ומשוב לפי השורה.
   - ה-`apply` זהה בכל מסך. לכן התצוגה המקדימה נראית רק אם המסך של העורך מצייר משהו שתלוי בערך. למשל, עורך
     הגופן מצייר את השעון של המסך הראשי. בעורכי הצבע הדוגמה כבר מצוירת היום מהערך הזמני.
   - **נקודות למימוש** (לא להחלטה עכשיו; P16, "Open for the implementation"):
     - היציאה מעורך היא היום רק בכפתור התפריט (`State::menuState` מריץ את `menuAction`), ולכן הביטול נכנס
       שם. מעברים של BLE (`updateState`) חוזרים לאותו עורך.
     - כתיבה מ-BLE לאותה העדפה בזמן הדפדוף: הביטול יחזיר את הערך המקורי ל-RAM, וב-NVS יישאר הערך מ-BLE. צריך
       לקבוע מה גובר.
     - קריאה מ-BLE (`PREF_OP_READ`, `PREF_OP_SYNC`) בזמן הדפדוף מחזירה את הערך מה-RAM, שעוד לא נשמר.

**עמודות:** העדפה · דגמים · היום: תפריט · היום: BLE · check / flags · derive · איפה הערך נקרא · apply מוצע ·
feedback · תצוגה מקדימה · סיכון · החלטה.

- ב-"היום: BLE", "W בלבד" פירושו שהערך נשמר ונכנס לתוקף כשהמנגנון שלו קורא אותו שוב.
- ב-"תצוגה מקדימה" (הצעה): "כן" לפי הערה 6. "לא" פירושו שהדפדוף משנה רק את הערך הזמני של העורך, ו-OK שומר.
  "אין דפדוף" פירושו שהעורך מחליף את הערך ב-OK, או שאין עורך.

## 1. מקום (`dataPrefs.place`)

**החלטות הבעלים (3.12.2026; refactor-log, "Decisions", "The place rows"):** השורות של הסעיף נסגרו (עמודת
"החלטה").
- `feedback` = להציג בכל השורות, לפי השדה בשורה בלבד, בלי זיהוי מקור (הערה 1 נשארת). מהאפליקציה הקבוצה נותנת
  מסך אחד בחלון השקט. כתיבה בודדת של שדה מ-BLE מציגה מסך משלה. `ofek` מ-BLE ממשיך להציג מסך, כמו היום.
- `shaonKaiz` עבר ל-§2.
- הטווחים נאכפים ב-2b.3, והם רשומים בעמודת check. חלק מהתפריטים צרים מהטווחים, ונשארים כרגע (P3, P4).

| העדפה | דגמים | היום: תפריט | היום: BLE | check / flags | derive | איפה הערך נקרא | apply מוצע | feedback | תצוגה מקדימה | סיכון | החלטה |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `ofek` | שלושתם, זהה | `SetOfekState::okAction` → `writeAndApply`: W, derive, P, C, D, M(ZMANIM). ‏0: בלי derive, `globalchangedOfek = false`, M(DATA) | כמו בתפריט (2b.2); ההודעה מ-`loop` | `ofekInRange` (‏< `numOfOfeks`); "תמיד". טווח (2b.3): 0 עד מספר הרשומות ב-`places[]` פחות 1, נגזר בקומפילציה (P17 נסגר) | `ofekDerive` (מודל המקום, 7.11, Sync 8): עיר: `writeCityToFields` (שמונת שדות המקום: `nz_lat`, `nz_long`, `nz_height`, `timezone`, `nz_hul`, `homa`, `nerot`, `textPlace`). בשני הענפים `hul` = `nz_hul`. ‏0: השדות נשמרים | `initPlace` (הטבלאות הנראות בלבד; `place` הוא תמיד `places[0]`, מהשדות); `DayInfo::getZriha` (כש-`zriha` = 4: `ofek` > 4, בלי שינוי במודל המקום); עורך | P+, D. ב-0 גם `globalchangedOfek = false` | להציג | לא | **נמוך.** C יוצא (רק C8 נגע בו, ו-`SetOfekState::menuAction` טוען את `ofekTemp`). ב-JC6432 בלי `setScreen`. מודל המקום בוצע ב-7.11 (Sync 8): השדות מקור האמת, ו-`ofek` לטבלה הנראית | **מאושר כמו בהצעה** (3.12.2026) |
| `nz_lat`, `nz_long` | שלושתם, זהה | `SetLat/LonCustomState::menuAction` (ביציאה מעורך הספרות, אם `globalchangedOfek`): W, `textPlace` = ברירת המחדל ("מותאם אישית", 7.11), ואז `writeAndApply(ofek, 0)`: P, C, D, M(DATA) | W בלבד (האפליקציה מסיימת ב-`ofek` = 0) | אין. טווח (2b.3): `nz_lat` ‏±90, `nz_long` ‏±180 | אין. העורך בתפריט ממשיך לכתוב `ofek` = 0 בעצמו, ככתיבה ישירה | `initPlace` (תמיד, גם כשעיר פעילה, 7.11); עורך (`latStr` / `lonStr`) | P+, D | להציג | לא | **נמוך.** בתפריט שתי החלות ברצף (של השדה ושל `ofek` = 0), זולות. מצבי הביניים בקבוצה מהאפליקציה מקובלים (החלטה) | **מאושר כמו בהצעה** (3.12.2026) |
| `nz_height`, `timezone` | שלושתם, זהה | `SetGova/TimeZoneCustomState::okAction`: אם השתנה: W, `Logic::applyPrefs(P, C, D)` ישירות, בלי הודעה (זמני) | W בלבד | אין. טווח (2b.3): `nz_height` ‏-500..5000, `timezone` ‏-12..14. בתפריט ‏-200..990 ו-‏-12..12 (P3) | אין | `initPlace` (תמיד, גם כשעיר פעילה, 7.11: העריכה משפיעה, ו-`ofek`, השם ו-`hul` נשארים); עורך | P+, D (הקריאה הישירה ל-`applyPrefs` יוצאת) | להציג. **שינוי:** היום בלי הודעה בתפריט | לא | **נמוך.** הנראה: מסך הצלחה חדש בתפריט | **מאושר כמו בהצעה** (3.12.2026), כולל מסך ההצלחה החדש בתפריט |
| `homa` | שלושתם, זהה | `SetHomaCustomState::okAction`: W בלבד (P11) | W בלבד | אין | אין | `initPlace` (`places[0]`); `DayInfo::setHaftara` (D); סבב (`flagInfoSetPurim`; JC6432 ‏`flaginfoSet_1/2_Purim`) | P, D | להציג. **שינוי** | לא | **נמוך.** הנראה: ההפטרה ופורים מתעדכנים מיד (היום ביום הבא) | **מאושר כמו בהצעה** (3.12.2026) |
| `nz_hul` | שלושתם, זהה | `SetHulCustomState::okAction`: W של `nz_hul` ושל `hul` יחד, בלבד (P11, P15) | W בלבד | אין. טווח 0..1 (כבר בטבלה). ישתנה אם יוחלט על האזור (AF2) | **`hul` = `nz_hul`** (`setValue` בלבד), בכל כתיבה ישירה, מהתפריט ומ-BLE: כתיבה ישירה של `nz_hul` היא שינוי מקום (3.12.2026). העורך בתפריט מפסיק לכתוב את `hul` בעצמו. ב-`ofekDerive` נשאר `hul` = `nz_hul` בשני הענפים (7.11, Sync 8; P15 בוצע). היום כתיבה של `nz_hul` לבד לא נוגעת ב-`hul` | `initPlace`; `DayInfo::setShaonKaitzHoref` (כללי שעון הקיץ, ב-`initDay`, D); `myZmanim::setDefault` (`zmanTalit`, F15) | P, D | להציג. **שינוי** | לא | **בינוני.** D מחשב מחדש את `shaon`: אם היום הוא יום מעבר לפי הכללים החדשים ו-`shaonKaiz` = 1, ה-RTC זז ב-02:00 (`MainState::setShaonKaitzHoref`). כך זה גם היום, אבל רק מהיום הבא. חדש מ-BLE: כתיבה של `nz_hul` לבד משנה גם את `hul` (ב-7.11 רק דרך `ofek`) | **מאושר, עם הגזירה** (3.12.2026). ה-D של השורה מכסה גם את `hul` |
| `textPlace` | שלושתם, זהה | אין עורך. נכתב משם העיר (`writeCityToFields`, דרך `ofekDerive` ובהמרה), וברירת המחדל ("מותאם אישית") בעורכי קו הרוחב והאורך (7.11) | W בלבד; נכנס לתוקף ב-`initPlace` הבא | אורך עד 19 (מה שנכנס בתצוגה), מקבוע משותף חדש (2b.3). ארוך יותר: **נחתך** ל-19 ולא נדחה, מהתפריט ומ-BLE (P9 נסגר) | אין | `initPlace` בלבד (השם של `places[0]`, מוצג רק ברשימת הערים, `SetOfekState::showStateScreen`) | P בלבד: בונה את `place`, בלי חישוב זמנים. **חריג מאושר** לכלל "שדה מקום = P וחישוב": השם לא משפיע על הזמנים | להציג (בקבוצה ממילא מסך אחד) | אין דפדוף | **נמוך.** **למימוש:** השם שמור הפוך, ולכן החיתוך צריך לשמור את 19 הבתים האחרונים (תחילת השם), כמו `Place::Place`. כתיבה נגזרת (`writeCityToFields`) לא עוברת בדיקה; שמות הערים עד 19, ו-`prefs_write_test.py` בודק את זה | **מאושר החריג** (3.12.2026). האפליקציה מגבילה את השם ל-19, במקום 70 (AF3) |

## 2. שיטה וזמנים (`dataPrefs.zmanim`)

`shaonKaiz` נמצא בסעיף הזה לפי הסיווג (החלטת הבעלים, 3.12.2026). בקוד הוא עדיין ב-`PlacePrefs`
(`dataPrefs.place.shaonKaiz`). העברת השדה היא שלב נפרד, בלי שינוי ב-NVS.

| העדפה | דגמים | היום: תפריט | היום: BLE | check / flags | derive | איפה הערך נקרא | apply מוצע | feedback | תצוגה מקדימה | סיכון | החלטה |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `shita` | שלושתם, זהה | `ShitaState::okAction` → `writeAndApply`: W, derive, C, D, M(ZMANIM). ‏`EdotChabad::okAction` כותב 4 בהשמה, בלי derive (P14) | כמו בתפריט (2b.2); ההודעה מ-`loop` | `shitaInRange` (‏< `numOfShitot`); "תמיד" | `shitaDerive` → `setDefault` של השיטה: 12 השיטות. באור החיים ובכיסא רחמים גם `nerot` = 0, כשלמקום יש את הלוח שלהן | `DayInfo::initDay` ו-`DB::LoadDayValues` (D); עורכי 12 השיטות (התצוגה תלויה בשיטה); עורך | D | להציג | לא | **נמוך.** C יוצא: ב-C רק C8 נגע בשיטה ובנגזרות שלה. ב-JC6432 בלי `setScreen`. ‏P14 פתוח: `EdotChabad` עדיין עוקף את השורה | |
| 12 השיטות (`zriha`, `shkiaa`, `zeetCochavim`, `rabenuTam`, `zmanTalit`, `alotHashahar`, `sozksMga`, `soztMga`, `minhaG`, `plagMinha`, `zeetShabat`, `zeetZom`) | שלושתם, זהה | `Set<X>State::okAction`: ‏M(ZMANIM) לפני הכתיבה, ואז W, C, D | W בלבד | ארבעת המפתחות `zeet*`: `zeetInRange` (‏≤ `numOfZeetCochavin`, ‏0 מתקבל, P8). השאר: אין | אין | `Shita::calc*` (ב-`initDay`, D); `zriha`, `shkiaa` גם ב-`DayInfo::getZriha` / `getShkiaa` (ציור, וזמן ההתחלה של הנץ ב-`MainState::setNewDay`); עורך | D | להציג | לא | **נמוך.** (1) מ-BLE החלה ומסך: חדש (P10); לשונית הזמנים נותנת מסך אחד בחלון השקט. (2) בתפריט ההודעה אחרי הכתיבה. (3) ב-JC6432 בלי `setScreen`. 13 סימוני D זולים | |
| `nerot` | שלושתם, זהה | `MinhagNerotSetState::okAction`: W, C, D, **בלי הודעה** | W בלבד | אין. טווח (2b.3): 0..120 (3.12.2026). בתפריט 0..60 (P3) | אין. היא עצמה נגזרת מ-`shita` ומ-`ofek` (עיר: `writeCityToFields`, 7.11), וה-apply שלהן מכסה אותה | `Shita::calc` של כל שיטה (כניסת השבת, D); `initPlace` (נכנס ל-`places[0]`, אבל אף אחד לא קורא אותו משם); עורך | D | להציג. **שינוי:** היום בלי הודעה | לא | **נמוך.** הנראה: רק מסך ההצלחה החדש | |
| `shaonKaiz` (**בקוד עדיין ב-`PlacePrefs`**; הועבר מ-§1) | שלושתם, זהה | `SetShaonKaiz::okAction`: W, ב-2 `setShaonKaitz()`, ב-3 `setShaonHoref()` (מזיזים את ה-RTC, P12), D, M(DATA) | W בלבד (בלי הזזת RTC) | אין | אין | `DayInfo::setShaonKaitzHoref` (D); `MainState::setShaonKaitzHoref` (ב-02:00, במצב 1); עורך | כמו בתפריט: הזזת ה-RTC ב-2 / 3, ואז D | להציג | **לא, בשום מקרה:** ה-`apply` מזיז את ה-RTC | **גבוה.** מ-BLE ה-RTC יזוז, עם הבאג של P12 (הזזה לפי הערך שנבחר ולא לפי המצב בפועל). האפליקציה כותבת את `shaonKaiz` בכל החלה של מקום מותאם (`preferences.md` 6.6), עד שתפסיק (AF3). מוצע להחליט יחד עם P12, לפני שהשורה נדלקת | **הועבר מ-§1** (3.12.2026). ההחלטה על השורה, כולל P12 (`appliedDst`), תהיה בסעיף הזה. האפליקציה: קבוצת המקום מפסיקה לשלוח אותו (AF3) |

## 3. מנהגים (`dataPrefs.minhagim`)

| העדפה | דגמים | היום: תפריט | היום: BLE | check / flags | derive | איפה הערך נקרא | apply מוצע | feedback | תצוגה מקדימה | סיכון | החלטה |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `eda` | שלושתם, זהה | `Edot<X>::okAction` (6 עורכים): W בלבד (P11). ‏`EdotChabad` גם `shita` = 4 (P14) | W בלבד | אין (טווח: 2b.3) | אין (P14: אם `EdotChabad` יעבור דרך השורה, השינוי הוא בעורך, לא ב-derive של `eda`) | `DayInfo::setNewDay` (`setBaladi`), `setHaftara` (D); `setHftaraMinha` (בזמן מנחה); `getBircatHashanim`, `getOmer` (ציור); סבב (`flagInfoSetChabad`, `flagInfoSetHaftara`; JC6432 ‏`flaginfoSet_1/2_*`); `timeSetSozShma`, `timeSetSozTfila` (ציור של פריט בסבב) | **לקביעתך** (P11). הצעה: D | להציג. **שינוי** | לא | **נמוך** עם D. הנראה: ההפטרה והנוסח מתעדכנים מיד | |
| `hul` | שלושתם, זהה | `EdotBneiHul::okAction`: החלפה, W, D, בלי הודעה. נכתב גם ב-`SetHulCustomState` וב-`ofekDerive` (= `nz_hul` בכל שינוי מקום, גם ב-0; 7.11) | W בלבד | אין | אין. הוא עצמו נגזר מ-`ofek` (7.11) ומכתיבה ישירה של `nz_hul` (§1, 3.12.2026) | `DayInfo::setNewDay` (`setHul`, D); `DayInfo::setAfterShkiaa` (אחרי השקיעה); `infoSetRegularDay` (ציור של פריט בסבב) | D | להציג. **שינוי** | אין דפדוף | **נמוך** | |
| `shanim` | שלושתם, זהה | `MinhagShanimSetState::okAction`: W, `dayInfo.setShanimLahurban()`, D, בלי הודעה | W בלבד | אין | אין | `DayInfo::setShanimLahurban` (גם מתוך `dayInfo.setNewDay`, D); עורך | D (הקריאה הישירה ל-`setShanimLahurban` מיותרת, כי D מריץ אותה) | להציג. **שינוי** | לא | **נמוך** | |

## 4. תצוגה (`displayPrefs`)

| העדפה | דגמים | היום: תפריט | היום: BLE | check / flags | derive | איפה הערך נקרא | apply מוצע | feedback | תצוגה מקדימה | סיכון | החלטה |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `colorUp`, `colorMiddle` | שלושתם, זהה | `SetColor<X>Line::okAction`: W, C, M(COLORS) | W בלבד; בתוקף ב-C הבא | אין (F27: אינדקס ל-`color_list` בלי הגנה) | אין | C1 (`mainScreen.color<X> = color_list[…]`), ואחריו ציור | השורה של C1 לצבע הזה | ויזואלי: **לקביעתך.** אם לא: ה-apply מבקש ציור מחדש (הערה 1) | לא נדרש: העורך כבר מצייר דוגמה מהערך הזמני (`colorScreen.setColor`), ואת המסך הראשי לא רואים בעורך | **נמוך.** ב-JC6432 בלי `setScreen` (היום כל שינוי צבע מנקה את המסך ומקצה מחדש, F29) | |
| `colorBottomT`, `colorBottomV` | שלושתם, זהה | כנ"ל | כנ"ל | כנ"ל | אין | C1 ו-C3 (`mainState.setText()` בונה חמישה `Text` משני הצבעים), ואחריהם ציור | השורה של C1 לצבע הזה, ו-`mainState.setText()` | כנ"ל | כנ"ל | **נמוך** | |
| `colorYom`, `colorParasha`, `colorIluy` | JC6416, JC6432 | כנ"ל | כנ"ל | כנ"ל | אין | C1, ואחריו ציור | השורה של C1 לצבע הזה | כנ"ל | כנ"ל | **נמוך** | |
| `colorIvri`, `colorLoazi`, `colorParashaV` | JC6432 | כנ"ל | כנ"ל | כנ"ל | אין | C1, ואחריו ציור | השורה של C1 לצבע הזה | כנ"ל | כנ"ל | **נמוך** | |
| `colorDown` (מ-Sync 9) | JC6432 | `SetColorDownLine::okAction`: W, C, M(COLORS) | כנ"ל | כנ"ל | אין | C1 ו-C3 (`txtInfoDown` ב-`mainState.setText()`), ואחריהם ציור | השורה של C1 לצבע הזה, ו-`mainState.setText()` | כנ"ל | כנ"ל | **נמוך** | |
| `clockFont` | JC6416, JC4020 | `SetFontState::okAction`: ‏`morphing` = (גופן 4), W, `mainScreen.clockFont = font_list[…]`, M(DISPLAY) | W בלבד; בתוקף ב-C הבא | **נדרש:** גבול לגודל `font_list` (F27; roadmap (ב)) | אין | C2 (`mainScreen.clockFont`); `MainState::showStateScreen` (`morphing` בגופן 4) | כמו בתפריט: שורת ה-`morphing` ושורת `mainScreen.clockFont` | ויזואלי: **לקביעתך** (כמו הצבעים) | **הצעה: כן.** כמו היום: העורך מצייר את השעון של המסך הראשי. מתקן גם את הביטול (F31 מוצע, §9) | **בינוני.** מ-BLE, ערך מחוץ לטווח יגיע מיד ל-`font_list[…]` בלי הגנה (F27). לכן ה-`check` חייב להיכנס עם השורה | |
| `clockFont` | JC6432 | כנ"ל, `morphing` בגופן 0. גם `SetFontState::showStateScreen` קורא ל-`setScreen` בכל תזוזה בעורך (F29) | כנ"ל | כנ"ל | אין | כנ"ל, בלי `morphing` ב-`showStateScreen` | כנ"ל (בגופן 0) | כנ"ל | כנ"ל | **בינוני**, כנ"ל. ה-`setScreen` של העורך לא בשורה. הוא שייך לתיקון של F29 | |
| `brightness` | שלושתם, זהה | `SetBrightnessState`: ‏`setBrightness8` גם בזמן הדפדוף (תצוגה מקדימה בלי כתיבה), ב-OK ‏W, M(CHANGES) | W בלבד; בתוקף באתחול (`setup`) | אין (טווח: 2b.3) | אין | `setup` (`setBrightness8` באתחול); עורך | `display->setBrightness8(displayPrefs.brightness)` | ויזואלי: **לקביעתך** | **הצעה: כן.** כמו היום, ו-`menuAction` כבר מחזיר את הבהירות בביטול | **בינוני.** מ-BLE, הקריאה לדרייבר של התצוגה רצה במשימה של BLE (הערה 4). צריך לבדוק שזה בטוח, או להעביר את השורה ל-`loop` עם בקשה (כמו הערה 1) | |

## 5. הצגה (`presentationPrefs`)

| העדפה | דגמים | היום: תפריט | היום: BLE | check / flags | derive | איפה הערך נקרא | apply מוצע | feedback | תצוגה מקדימה | סיכון | החלטה |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `dateFormat` | JC6416, JC4020 | `SetDateFormat::okAction`: W, M(DATA) | W בלבד; בתוקף בציור הבא | אין (`switch`) | אין | ציור (`updateLoaziDate`; JC6416 גם `infoSetLoazi`, JC4020 גם `updateUpLine`) | אין | להציג (כמו היום) | לא | **נמוך** | |
| `dateFormat` | JC6432 | כנ"ל, ובנוסף `setScreen` (F29) | כנ"ל | כנ"ל | אין | ציור (`updateUpLine`, `updateLoaziDate`); **`MainScreen::Small`** (בניית הפריסה) | `mainScreen.setScreen(screen)`, כי הפריסה הקטנה תלויה בפורמט. **אחרי F29** | להציג | לא | **בינוני**, עד התיקון של F29 | |
| `clockFormat` | שלושתם (הקוראים שונים בשמם) | `SetClkFormat::okAction`: W, M(DATA) | W בלבד; בתוקף בציור הבא | אין | אין | ציור (`updateHour`, `checkTimeChanged`, `Zman::getShaot`; JC6416 / JC6432 ‏`updateClockOnScreen`, JC4020 ‏`updateMiddleLine`) | אין | להציג (כמו היום) | לא | **נמוך** | |
| `timeFormat` | שלושתם, זהה | `SetTimeFormat`: **W בכל לחיצה** ב-`upAction` / `downAction`, השמה עצמית ב-`menuAction` / `okAction` (F18), בלי הודעה (P16) | W בלבד; בתוקף בציור הבא | אין | אין | ציור (`Zman::toString`, `toStringSec`); הטקסט של האפשרות בתפריט השעון | אין | ויזואלי: **לקביעתך.** OK שומר פעם אחת (היום בלי הודעה) | **הצעה: כן.** הדפדוף נשאר ב-RAM, והטקסט בתפריט מתעדכן מ-`_value` | **נמוך.** הכתיבה ל-NVS בכל לחיצה והשמה העצמית (F18) יוצאות | |
| `leil` | JC6416, JC6432 | `MinhagLeilState::okAction`: החלפה, W בלבד | W בלבד | אין | אין | ציור (`DayInfo::getDayInWeek`, `getYomOrLeil`, מתוך `updateYom`) | אין | להציג (חדש בתפריט; מסך ההצלחה מצייר מחדש, הערה 1) | אין דפדוף | **נמוך.** היום בתפריט השינוי נראה בחזרה למסך הראשי | |
| `leil` | JC4020 | כנ"ל | כנ"ל | אין | אין | כנ"ל, וגם סבב (`timeSetZrihaYomShkiaa`) | אין | כנ"ל | אין דפדוף | **נמוך** | |
| `middleLine` | JC4020 | `SetTohenMiddleLine`: **W בכל לחיצה**, ‏`menuAction` מחזיר את הערך המקורי (P16); `SetTohenBottomLineYomLezad::okAction` מחליף אותו | W בלבד | אין | אין | ציור, בכל שנייה (`updateMiddleLine`, `updateNekudotaim`, `updateSecond`; וב-`SetTohenMiddleLine::stateLoop`) | אין | ויזואלי: **לקביעתך** | **הצעה: כן.** כמו היום, בלי כתיבה בכל לחיצה | **נמוך** | |
| `upLine` | JC4020 | `SetTohenUpLine`: **W בכל לחיצה**, ‏`menuAction` מחזיר את הערך המקורי (P16); `okAction` קורא ל-C (**תיקון למיפוי** §1.5, שכתב "W בלבד") | W בלבד | אין | אין | **אין קורא מחוץ לעורך** (רק העורך ו-C8). נמצא במיפוי הזה | אין | **לקביעתך** | **הצעה: כן**, כנ"ל | **נמוך.** ההעדפה לא משפיעה על המסך הראשי. ראו §9 | |
| `screen` | JC6432 | `MainState::upAction` / `downAction` (כפתורי המסך הראשי): W, `initInfoSetFuncList()`, `setScreen` (F29) | W בלבד | אין (טווח: 2b.3; F27) | אין | C5 (`initInfoSetFuncList`), C9 (`setScreen`); `updateUpLine`; `SetDateFormat::okAction`, `SetFontState::showStateScreen` | `initInfoSetFuncList()` ו-`setScreen(screen)`. **אחרי F29** | לא נקבע: `screen` הוא מקרה נפרד (P16, יוחלט בהמשך) | לא נקבע (P16) | **בינוני**, עד F29. מ-BLE, `setScreen` מצייר במשימה של BLE (הערה 4) | |

## 6. מה מוצג ומתי (`logicPrefs`)

| העדפה | דגמים | היום: תפריט | היום: BLE | check / flags | derive | איפה הערך נקרא | apply מוצע | feedback | תצוגה מקדימה | סיכון | החלטה |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `TAZ`, `SOZT`, `SOZKS`, `HMM`, `PSZ`, `HAZ`, `ZSZ1`, `IORT`, `dafHayomi`, `yerushalmi`, `haftara`, `ivri`, `tfila`, `moadim` | שלושתם (JC4020 ב-`SetTochenState`; JC6432 בפונקציות `flaginfoSet_1/2_*`) | `SetTohen*::okAction`: W בלבד | W בלבד | אין | אין | סבב (פונקציות ה-`flag*`); `dafHayomi` ו-`tfila` גם בציור של פריט בסבב (`infoSet*`); עורך | אין | להציג | לא | **נמוך.** השינוי נראה תוך מרווח אחד, כמו היום | |
| `showIsraeli` | שלושתם | `SetTohenBottomLineIsraeli::okAction`: W בלבד | W בלבד | אין | אין | סבב (`flagInfoSetIsraeli`, `flagInfoSetHaftara`); **`DayInfo::setHaftara`** (D) ו-**`DayInfo::setTahanun`** (בזמן מנחה) | D | להציג | לא | **נמוך.** הנראה: ההפטרה מתעדכנת מיד (היום רק ביום הבא). נמצא במיפוי הזה, ראו §9 | |
| `loazi` | JC6416 | `SetTohenBottomLineLoazi::okAction`: W בלבד | W בלבד | אין | אין | סבב (`flagInfoSetLoazi`) | אין | להציג | לא | **נמוך** | |
| `loazi` | JC6432 | כנ"ל | כנ"ל | אין | אין | **אין קורא מחוץ לעורך** (כבר במיפוי §1.6) | אין | להציג | לא | **נמוך** | |
| `yom`, `parasha`, `IPO`, `ZPS`, `ZSZ`, `ZYS` | JC4020 | `SetTohenBottomLine*::okAction`: W בלבד | W בלבד | אין | אין | סבב (`flag*`); עורך | אין | להציג | לא | **נמוך** | |
| `netzClk` | שלושתם, זהה | `SetTohenBottomLineNetzSet::okAction`: W, C | W בלבד | אין (טווח: 2b.3) | אין | C6 (`showTimeToNetz = netzClk != 0`); **`MainState::setNewDay`** (`startTimeToNetz` = הנץ פחות `netzClk` דקות, D); עורך | השורה של C6, ו-D (או רק השורה של `startTimeToNetz` מ-`setNewDay`) | להציג. **שינוי:** היום בלי הודעה | לא | **נמוך.** היום שינוי מספר הדקות נכנס לתוקף רק ביום הבא (F30 מוצע, §9). ה-D מתקן את זה, וזה שינוי התנהגות מכוון | |
| `intervalTime`, `intervalInfo`, `intervalIluy` | JC6416, JC6432 | `SetTohen{Time,Info,Iluy}StateKezevSet::okAction`: W, C | W בלבד | אין (טווח: 2b.3) | אין | C4 (`mainState.interval{Time,Info,Name}Set`); עורך | השורה של C4 למרווח הזה | להציג. **שינוי** | לא | **נמוך.** המרווח החדש חל מהפריט הבא בסבב, כמו היום | |
| `interval` | JC4020 | `SetTohenBottomLineKezevSet::okAction`: W, C | W בלבד | אין | אין | C4 (`mainState.intervalTimeSet = interval`); עורך | השורה של C4 | להציג. **שינוי** | לא | **נמוך** | |

## 7. מערכת ותוכן

| העדפה | דגמים | היום: תפריט | היום: BLE | check / flags | derive | איפה הערך נקרא | apply מוצע | feedback | תצוגה מקדימה | סיכון | החלטה |
|---|---|---|---|---|---|---|---|---|---|---|---|
| `bt` | שלושתם, זהה | `SetBTState::okAction`: W, `bleApplyState(on/off)`, M(DATA) | W; בתוקף באתחול | אין | אין | `setup` (באתחול: `initBluetooth` רק כש-`bt` = 1); עורך | `bleApplyState(on/off)`, כמו בתפריט | להציג | לא | **נמוך**, כי האפליקציה לא מציגה אותו. מ-BLE, כתיבה של 0 עוצרת רק את הפרסום, והחיבור נשאר, ולכן התשובה ומסך ההצלחה מגיעים. בניתוק הפרסום חוזר, ובאתחול הבא BLE כבוי (F32 מוצע, §9) | בלי הגנה מיוחדת: בלי דגל ובלי קוד שגיאה. האפליקציה לא מציגה אותו. כלל של ממשק, לא שינוי חוזה (30.11.2026) |
| `textInput1` … `textInput50` | JC6416, JC6432 | `SetInputText` (עורך הטקסט) | דרך `TEXT_OP_*`: ‏`numOfValidTexts`, `stateIndexNameSet`, `flagNameSetChanged` (`preferences.md` 6.1). דרך `PREF_OP_WRITE` לפי מפתח: W בלבד | רוחב בפיקסלים: בדיקה שהשכבה רושמת (2b.3, החלטת חוזה) | אין | `getTextByIndex`, מתוך `MainState::UpdateNameSet` (סבב שורת השמות); C7 (`handleGetTextCount`); עורך הטקסט | השורה של C7 (`mainState.numOfValidTexts = handleGetTextCount().data1`), והאיפוס של אינדקס השמות כמו ב-`TEXT_OP_*` | להציג | אין דפדוף | **נמוך.** המסלול של `TEXT_OP_*` נשאר. השורה מכסה את התפריט ואת `PREF_OP_WRITE` לפי מפתח (2b.3: לפתוח או לדחות, החלטת חוזה) | |
| `textInput1` … `textInput50` | JC4020 | אין עורך | `TEXT_OP_*`: הכתיבה חסומה (F3). ‏`PREF_OP_WRITE` לפי מפתח: W בלבד | כנ"ל | אין | רק פקודות הקריאה של BLE. אין שורת שמות במסך הראשי (`numOfNameSets` = 0, P6) | אין | להציג | אין דפדוף | **נמוך.** F3 ו-P6 נשארים כמו שהם | |

## 8. העדפות בלי שימוש בדגם (שורה ריקה)

כל השדות `nullptr`. כתיבה מ-BLE נשמרת, ואין לה השפעה. מקור: המיפוי §1.8, ומה שנמצא כאן.

| העדפה | דגמים | הערה | החלטה |
|---|---|---|---|
| `safa`, `forceWrite` | שלושתם | אין קורא. `forceWrite`: מ-7.11 (Sync 8) גרסת הנתונים של מודל המקום, נקרא ונכתב רק ב-`migratePlaceFields` באתחול; כתיבה מ-BLE נשמרת, ומשפיעה רק על ההמרה באתחול הבא (0 מריץ אותה שוב) | |
| `colorIvri`, `colorLoazi`, `colorParashaV` | JC6416, JC4020 | אין עורך ואין קורא | |
| `colorYom`, `colorParasha`, `colorIluy`, `intervalTime`, `intervalInfo`, `intervalIluy`, `loazi` | JC4020 | אין עורך ואין קורא | |
| `yom`, `parasha`, `IPO`, `ZPS`, `ZSZ`, `ZYS`, `interval`, `upLine`, `middleLine` | JC6416, JC6432 | אין עורך ואין קורא | |
| `screen` | JC6416, JC4020 | אין עורך ואין קורא | |

## 9. נמצא במיפוי הזה

נרשם ב-refactor-log (30.11.2026): 1 הוא F30, 2 נוסף ל-P11, 3 הוא F33 (והמיפוי §1.5 תוקן), 4 נרשם תחת "The place
model", 5 הוא F31, ו-6 הוא F32 (טיפול נפרד, לא חלק מהרפקטור הנוכחי).

1. **F30 מוצע: `netzClk` לא מחשב מחדש את זמן ההתחלה.** `startTimeToNetz` מחושב רק ב-`MainState::setNewDay`.
   ‏`SetTohenBottomLineNetzSet::okAction` מריץ רק את C (שמעדכן רק את `showTimeToNetz`), ולכן שינוי מ-10 ל-20
   דקות נכנס לתוקף רק בחישוב היום הבא. זה כך בשלושת הדגמים, וגם בפרודקשן. ה-`apply` המוצע מתקן את זה.
2. **`showIsraeli` משפיע על חישוב היום** (`DayInfo::setHaftara`, `setTahanun`), אבל העורך שלו רק כותב. זה מאותו
   סוג כמו P11. מוצע להוסיף אותו ל-P11.
3. **`upLine` ב-JC4020 לא נקרא מחוץ לעורך.** אין לו קורא במסך הראשי. ובנוסף `SetTohenUpLine::okAction` קורא
   ל-`configStates`, והמיפוי (§1.5) כתב "W בלבד". מוצע לתקן את המיפוי ולרשום ממצא (העדפה בלי השפעה).
4. **`DayInfo::getZriha` משתמש ב-`ofek` > 4** כש-`zriha` = 4 (`zrihaN + 2.5`). במודל המקום החדש המשמעות של `ofek`
   משתנה, ולכן התנאי הזה צריך להיבדק כשמודל המקום ייושם. מוצע לרשום אותו תחת "The place model".
   **נבדק ביישום (7.11, Sync 8): אין שינוי.** `ofek` עדיין בוחר את הטבלאות, ו-`ofek` > 4 עדיין אומר "עיר שיש לה
   רק `luchotChai`". כך גם ב-`getZriha(i)` של `MinhagState.cpp`. עם עיר ועריכת גובה, `zrihaN` מגיע מהטבלה של העיר,
   כפי שהוחלט (`ofek` = הטבלה הנראית).
5. **F31 מוצע: ביטול בעורך הגופן לא מחזיר את הגופן.** `SetFontState::upAction` / `downAction` כותבים
   ל-`mainScreen.clockFont` בכל לחיצה, ו-`SetFontState::showStateScreen` קובע את `bl.mainState.morphing` לפי הערך
   הזמני. ביציאה בכפתור התפריט, `menuAction` מחזיר רק את `fontTemp`. לכן אחרי דפדוף וחזרה המסך הראשי מציג את
   הגופן האחרון שדופדף, עד הקריאה הבאה ל-`configStates` (אתחול, או OK בעורך שקורא לו). גם `morphing` נשאר דלוק
   אם הדפדוף נעצר על גופן ה-morphing, כי `MainState::showStateScreen` רק מדליק אותו ולא מכבה. זה כך בשלושת
   הדגמים. מנגנון התצוגה המקדימה (הערה 6) מתקן את זה, כי הביטול מריץ שוב את ה-`apply`.
6. **F32 מוצע: כיבוי BLE נמשך רק עד הניתוק הבא.** `bleApplyState(false)` רק עוצר את הפרסום (advertising), ולא
   מנתק חיבור קיים. ה-`onDisconnect` (`Bluetooth.cpp`) מריץ `NimBLEDevice::startAdvertising()` בלי לבדוק את `bt`.
   לכן כיבוי בזמן חיבור (מ-BLE תמיד, ומהתפריט כשלקוח מחובר) מתבטל בניתוק, ו-BLE נכבה באמת רק באתחול הבא
   (`setup` מריץ את `initBluetooth` רק כש-`bt` = 1). ובכיוון ההפוך: הדלקה מהתפריט אחרי אתחול עם `bt` = 0 קוראת
   ל-`getAdvertising()->start()` בלי `initBluetooth`. מה קורה אז צריך לבדוק על שעון. זה כך בשלושת הדגמים. הקשר
   להחלטה על `bt`: כתיבה של 0 מ-BLE לא מנתקת את האפליקציה, אבל אחרי הפסקת חשמל השעון יעלה בלי BLE.
