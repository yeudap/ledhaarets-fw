# הכנסת U1 לפרודקשן (הוראות לבעלים)

החלטת הבעלים, 10.12.2026: תיקוני ה-include של U1 נכנסים לפרודקשן עכשיו, ידנית, בנפרד משאר השדרוג. שרשרת הכלים
עצמה (U2) נכנסת רק בגרסה 8 (`toolchain.md` §9). המקור: `f2fef63` (JC6416), `7847080` (JC4020), `9d72fc3` (JC6432).

**למה זה בטוח:** U1 משנה רק שורות `#include`, ותקף בשתי שרשראות הכלים. על espressif32 6.12.0 התמונה שיוצאת זהה
בקוד ובנתונים לתמונה של לפני השינוי. רק ה-metadata שונה, כי ה-debug info זז (`refactor-log.md`, U1). הצעדים
למטה מוכיחים את זה גם בפרודקשן, בכל דגם.

## מה משתנה

אותם ארבעה שינויים בשלושת הדגמים, בתיקייה `C:\Users\yeuda\LedHaarets\FW\<model>_latest\src`:

| קובץ | שינוי | למה |
|------|-------|-----|
| `Text.h` | הגופן `FreeSansBold9pt7b.h` דרך `<Fonts/...>` במקום נתיב יחסי לתוך `.pio/libdeps` | ב-GFX 2.0 הגופנים עוברים ל-`src/Fonts`; הנתיב היחסי נשבר |
| `BLE/OtaProtocol.cpp` | הסרת `#include <mbedtls/md5.h>` | לא בשימוש (ה-MD5 נבדק ב-`Update.setMD5`); הקובץ לא קיים ב-IDF 6 |
| `BLE/CoreService.cpp` | הוספת `#include <esp_mac.h>` | `esp_efuse_mac_get_default`; ב-IDF 5 ומעלה הוא כבר לא נכלל בעקיפין. הקובץ קיים ב-IDF 4.4 |
| `Screens/VersionScreen.cpp` | הוספת `#include <esp_mac.h>` | כמו למעלה |

השורות נבדקו בפרודקשן (10.12.2026, קריאה בלבד). מספרי השורות למטה הם של הפרודקשן.

## 0. לפני שמתחילים

- בכל אחד משלושת הפרויקטים ב-`FW\`: ב-VS Code, Source Control בלי שינויים. JC6432 על `v7.11b`, JC6416 ו-JC4020
  על `v7.11`.
- הכול נבנה **במחשב הזה**. הנתיב של הליבה נכנס לתמונה דרך `__FILE__` (P19), ולכן ייחוס שנבנה קודם או במחשב
  אחר לא בר השוואה (`refactor-log.md`, "Planned for next production release").
- תיקייה להשוואה, מחוץ ל-repo: `C:\Users\yeuda\LedHaarets\measure\u1prod\<model>\before` ו-`...\after`.
- טרמינל: ב-VS Code, Terminal ← New Terminal (PowerShell), בתיקיית הפרויקט של הדגם.

## 1. בניית ייחוס (לפני העריכה)

```powershell
$env:SOURCE_DATE_EPOCH = "1763337600"
pio run -e esp32dev -t clean
pio run -e esp32dev
```

מעתיקים את `.pio\build\esp32dev\firmware.bin` ואת `firmware.elf` ל-`before`. הבנייה נקייה בכוונה: בנייה
חלקית נותנת ייחוס שלא בר השוואה.

## 2. העריכה

ב-VS Code. שומרים את סוג סוף השורה של הקובץ כמו שהוא (CRLF / LF בשורת המצב למטה).

**`Text.h`**, שורה 23 ב-JC6416 וב-JC4020, שורה 27 ב-JC6432. לפני:

```cpp
#include "../../../../.pio\libdeps\esp32dev\Adafruit GFX Library\Fonts\FreeSansBold9pt7b.h"
```

אחרי:

```cpp
#include <Fonts/FreeSansBold9pt7b.h>
```

**`BLE/OtaProtocol.cpp`**, שורה 19: מוחקים את השורה. לפני:

```cpp
#include "OtaProtocol.h"
#include <mbedtls/md5.h>
#include <Logic.h>
```

אחרי:

```cpp
#include "OtaProtocol.h"
#include <Logic.h>
```

**`BLE/CoreService.cpp`**: שורה חדשה אחרי שורה 13. לפני:

```cpp
#include "Logic.h"
#include "Preferences/UserPreferences.h"

extern bool            deviceConnected;
```

אחרי:

```cpp
#include "Logic.h"
#include "Preferences/UserPreferences.h"
#include <esp_mac.h>

extern bool            deviceConnected;
```

**`Screens/VersionScreen.cpp`**: שורה חדשה אחרי שורה 2. לפני:

```cpp
#include "Screens.h"
#include "Metadata.h"

void getDate(char* buffer)
```

אחרי:

```cpp
#include "Screens.h"
#include "Metadata.h"
#include <esp_mac.h>

void getDate(char* buffer)
```

ב-Source Control נראים ארבעה קבצים: 3 שורות נוספו, 2 נמחקו.

## 3. בניית המועמד

באותו טרמינל, עם אותו `SOURCE_DATE_EPOCH`:

```powershell
pio run -e esp32dev -t clean
pio run -e esp32dev
```

מעתיקים את `firmware.bin` ואת `firmware.elf` ל-`after`.

## 4. אימות

מתיקיית ה-`u1prod\<model>`:

```powershell
python C:\Users\yeuda\LedHaarets\ledhaarets-fw\tools\compare_bins.py before\firmware.bin after\firmware.bin

$tc = "$env:USERPROFILE\.platformio\packages\toolchain-xtensa-esp32\bin"
& "$tc\xtensa-esp32-elf-objcopy.exe" --strip-debug before\firmware.elf before\stripped.elf
& "$tc\xtensa-esp32-elf-objcopy.exe" --strip-debug after\firmware.elf after\stripped.elf
fc.exe /b before\stripped.elf after\stripped.elf

& "$tc\xtensa-esp32-elf-nm.exe" -C --size-sort before\firmware.elf > before\nm.txt
& "$tc\xtensa-esp32-elf-nm.exe" -C --size-sort after\firmware.elf > after\nm.txt
fc.exe before\nm.txt after\nm.txt
```

| בדיקה | מצופה |
|-------|-------|
| `compare_bins.py` | "Only metadata differs" (ה-SHA-256 של ה-ELF ב-`app_desc`, וה-trailer) |
| ה-ELF בלי debug | `FC: no differences encountered` |
| `nm` | `FC: no differences encountered` |
| גודל `firmware.bin` | זהה |

אם משהו שונה מהמצופה: עוצרים, לא עושים commit, ושולחים לי את הפלט.

## 5. אחרי האימות

- `Remove-Item Env:SOURCE_DATE_EPOCH`, או סוגרים את הטרמינל. בבנייה לפרודקשן אף פעם לא מגדירים אותו.
- commit בכל אחד משלושת ה-repos של הפרודקשן, דרך Source Control. הצעה להודעה:

  ```
  U1: toolchain-neutral include fixes

  Include changes only, valid on espressif32 6.12.0 and 9.0.0.
  Verified on 6.12.0: only metadata differs, stripped ELF and nm identical.
  ```

- בדיקת שעון ל-U1 לבדו לא נדרשת, כי הקוד זהה. 7.12 נבדקת כרגיל בגלל F37 ו-F39 (`toolchain.md` §9).
- הבנייה והפרסום של 7.12 נעשים בכלי הבנייה כרגיל. החסימה של הכלי חלה רק על בנייה ב-9.0.0 (`toolchain.md` §9.4).
  ב-6.12.0 הוא עובד כמו ב-7.11.
- ב-repo הזה: הסנכרון הבא מהפרודקשן מביא את 7.12 (F37, F39). שורות U1 כבר זהות בשני הצדדים.
