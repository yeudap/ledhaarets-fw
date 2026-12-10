# Baseline

## Initial import
Imported as-is from production tag `v7.03` of each repo.

Excluded from import: helper output files `package_versions.txt`, `project_config.txt` (not part of the project).

## Sync 1: post-7.03 cleanup

| Model  | Source repo                               | Commit                                     |
|--------|-------------------------------------------|--------------------------------------------|
| JC6416 | https://github.com/yeudap/JC6416_latest   | 570bbceb03b08091a6bf7975a354b5a2afb5d872   |
| JC4020 | https://github.com/yeudap/JC4020_latest   | 90ab89684ec00b27066fa12ad0bcd7edaeb4258d   |
| JC6432 | https://github.com/yeudap/JC6432_latest   | c310df3f009e8f7e635b2936c7c76bb2fbfc85b5   |

Changes in production since `v7.03`, all included in this sync:
- `lib_deps` and `framework-arduinoespressif32` pinned to the exact versions the 7.03 build used.
  JC4020 and JC6432 were pinned in a later production commit and synced in `e9c7639`.
- Adafruit GFX `gfxfont.h` was patched locally in `.pio` (missing `<stdint.h>`). Fixed in project sources: `#include <stdint.h>` before `gfxfont.h`.
- HUB75 `ESP32-HUB75-MatrixPanel-I2S-DMA.h` was patched locally in `.pio` (panel width / height / chain, color depth 3). Fixed in project sources: `initDisplay()` sets geometry and color depth explicitly.

This state is not byte-identical to the published 7.03 binaries.

## Sync 2: production 7.06

| Model  | Source repo                               | Tag     | Commit    |
|--------|-------------------------------------------|---------|-----------|
| JC6416 | https://github.com/yeudap/JC6416_latest   | `v7.06` | `b08543b` |
| JC4020 | https://github.com/yeudap/JC4020_latest   | `v7.06` | `3327c9d` |
| JC6432 | https://github.com/yeudap/JC6432_latest   | `v7.06` | `a6c343d` |

Covers 7.05 and 7.06. Method: full copy of `src`, `include`, `lib`, `platformio.ini` and `stamp_app_desc.py`, because no refactor work existed yet in any model.

Changed in all three models (same 22 files):
- BLE: `CoreService.cpp`
- BTN: `Button.cpp`, `ButtonLH0826.*`, `ButtonLH1022.*`
- `Hardware.h`, `Metadata.h`, `metadata.cpp`, `main.cpp`, `Logic.*`
- DB: `DayInfo.cpp`, `Place.cpp`, `Shita.*`, `Strings.*`
- States: `ConfigState.cpp`, `OfekState.cpp`, `States.h`
- `platformio.ini`

`Preferences/` unchanged: keys, indexes, types and defaults are the same as in Sync 1.

From now on, a production release is ported by patch (`git diff vX..vY`), since refactor work will exist in the models.

## Sync 3: production 7.07

| Model  | Tag     | Commit    |
|--------|---------|-----------|
| JC6416 | `v7.07` | `592c606` |
| JC4020 | `v7.07` | `101dd95` |
| JC6432 | `v7.07` | `644c0c1` |

Method: full copy (no refactor work existed yet in any model).

Changes in 7.07:
- `PREF_OP_WRITE shita` applies immediately (`ShitaState::setShita`: setDefault, configStates, recalculation, success message).
- `PREF_OP_WRITE` range checks before `fromBytes`: `shita` ≥ `numOfShitot` and `ofek` out of range return `CORE_ERR_INVALID_VALUE`.
- `DayInfo` `setHul` / after-shkiaa changes from JC6432 ported to JC6416 and JC4020; the three models are aligned.
- `hardwareModel` defined `inline` in JC6416 and JC4020 (JC6432 already was).
- JC4020 `main.cpp`: formatting aligned with the other models.

`Preferences/` unchanged. `stamp_app_desc.py` docstring fix (F13) not yet in production.

## Sync 4: production 7.08

| Model  | Tag     | Commit    |
|--------|---------|-----------|
| JC6416 | `v7.08` | `09a6c82` |
| JC4020 | `v7.08` | `bbceb47` |
| JC6432 | `v7.08` | `b75d6a7` |

Repo commit: `d01dd0f`. Method: mixed.
- JC4020 and JC6432: full copy (no refactor work exists yet in these models).
- JC6416: patch (`git diff v7.07..v7.08`), applied on top of 2a.1–2a.2. The new code was then
  adapted to the 2a views in a separate step, 2a.2.7 (`7b60c79`).

Changes in 7.08:
- F16: `dayIndex` removed in all three models: the definition, the `simplePrefs.push_back`, and the
  write in `MainState::setNewDay` (JC6416; the commented-out write in JC6432). Index 3 becomes a gap.
- F11: `PREF_OP_WRITE` range check for `zeetCochavim`, `rabenuTam`, `zeetShabat`, `zeetZom`:
  value > `numOfZeetCochavin` returns `CORE_ERR_INVALID_VALUE`. The four keys are identified by
  preference address.
- F8: factory-reset comment in `Authmanager.h` / `Authmanager.cpp` fixed (BACK+OK for 2 seconds
  opens the settings menu). The replaced block in `Authmanager.h` also lost an unrelated line (F19).
- S1: `ClockRV3028` with `ensureBackupConfiguration` copied from JC6416 to JC4020 and JC6432.
- S2: JC4020 `validate_time` default date aligned with the other models (2026-09-01).
- S3 (partial): JC6432 `initDisplay` debug prints removed. `dumpMem` kept on purpose, as a debug
  tool, because memory is tight on JC6432.
- S5: commented-out debug code removed in JC6432 (`DayInfo.cpp`, `main.cpp`).
- S9: uniform `.gitignore`.
- `PROJECT_VER` 7.07 → 7.08.

`Preferences/`: `dayIndex` removed. All other keys, indexes, types and defaults unchanged. The NVS
key `dayIndex` stays in `clk` as an orphan entry.

Not in 7.08: F13. `stamp_app_desc.py` comes from `ledhaarets-build`, and the docstring is fixed
there separately.

## Sync 5: production 7.09

| Model  | Tag     | Commit    | Repo commit |
|--------|---------|-----------|-------------|
| JC6416 | `v7.09` | `28e1732` | `7066e4e`   |
| JC4020 | `v7.09` | `8941daa` | `da5a349`   |
| JC6432 | `v7.09` | `5e38256` | `1cb790a`   |

Branch `709` points at the same commits. Method: patch (`git diff v7.08..v7.09`) in all three
models, on top of 2a.1–2a.3.2. `UserPreferences.h` was copied as is (one-time exception to the
editing rule, approved by the owner). Before the sync: `672aa78` (contract tool stub, F22).

Changes in 7.09:
- `UserPreferences.h`: the unified table of 2a.3.2 in JC6416 / JC4020; `saveAll`, `resetAll`,
  `setValueByKey`, `getValueByKey`, `getPref` removed, `printAll` kept on purpose (debug);
  defaults `leil` 0 → 1 and `screen` 1 → 2 in JC6416 / JC4020 (aligned with JC6432; `screen` has
  no consumer there), with the `screen` comment; F22 (`String(s, strnlen(s, length))`).
- F19 (`Authmanager.h`), F17 (`RegsScreen.cpp`, d2 = `timeFormat`), F21 (JC4020
  `MainStateTimeSets.cpp`, four prints removed).
- `PROJECT_VER` 7.08 → 7.09.

Result: in all three models the compiled content is identical to production v7.09 (procedure
below). The repo tree differs from production only in the 2a views and their consumers (state at
that sync).
Not in 7.09: F13 (`stamp_app_desc.py` docstring, to be fixed in `ledhaarets-build` (open)).

### Procedure: comparing the repo with a production release (from Sync 5)

Applies only while the compiled repo is identical to production (Sync 5 and Sync 6). Since 2a.3.3
it is not; from Sync 7 the differential procedure below applies.

1. Reference: `git -C <production> archive <commit> | tar -x -C <scratch>/b/<model>` (the full
   commit hash of the release or tag; recorded in the sync table), then `pio run`
   there with `SOURCE_DATE_EPOCH=1763337600`. Keep `firmware.bin` / `.elf`, then move the folder
   away. Nothing is built in the production project.
2. Candidate: copy the repo model folder without `.pio` to the same path `<scratch>/b/<model>`
   and build with the same value. Same path → same `__FILE__` strings and library paths.
3. Expected: `tools/compare_bins.py` "Only metadata differs" (or identical); the two ELFs after
   `xtensa-esp32-elf-objcopy --strip-debug` byte-identical; `nm -C --size-sort` identical.

## Sync 6: production 709A

| Model  | Tag    | Commit                                     | Repo commit |
|--------|--------|--------------------------------------------|-------------|
| JC6416 | `709A` | `8d4db32dc3000fc33d533aa5423c92ff79b4187b` | `2b1617c`   |
| JC4020 | `709A` | `225ed5ed5fa4fdae77f0cdf8763cc2ddb49d2e78` | `c53643a`   |
| JC6432 | `709A` | `7da8a8aaf6e6ed7f405bfeab928dd4c7bc653699` | `cdc789c`   |

`709A` is a temporary production tag, not a release. It will be replaced by `v7.10` and deleted;
the commit hashes above are the reference. Method: patch (`git diff v7.09..709A`) in all three
models, applied with the editor tool on top of 2a.1–2a.3.2. One-time exception (owner's decision):
the trailing whitespace of the first two lines of `MemoryMapState::showStateScreen`
(`src/States/ConfigState.cpp`) in JC4020 and JC6432, which the editor
tool strips, was written by an exact byte replacement script.

Changes in 709A (after v7.09):
- S4: `display` defined in `Display.cpp` (JC6416 `b929601`, JC4020 `fbf9eb9`; JC6432 already was).
- S6: the four orphan `or_*` headers in `JC6432/src/DB/DataBase/orHachaim/` deleted (`8249d5e`).
- S8: whitespace aligned with JC6416 (JC4020 `5d948bb`, JC6432 `916eac2`).
- F13: `stamp_app_desc.py` docstring from `ledhaarets-build` (JC6416 `8d4db32`, JC4020 `225ed5e`,
  JC6432 `7da8a8a`).
- `PROJECT_VER` 7.09 → 7.10.

`Preferences/` and `BLE/` unchanged.

Result: in all three models the compiled content is identical to production 709A (procedure above,
reference built from the commit hash). At that sync the repo tree differed from production only in
the 2a views and their consumers. Since 2a.3.3 it also differs in `Preferences/`: the layer objects
own their preferences, and the registry keeps only the lists and load / save.

## Sync 7: production v7.10

| Model  | Tag     | Commit                                     | Repo commit |
|--------|---------|--------------------------------------------|-------------|
| JC6416 | `v7.10` | `ab8b65f1617570b3c0ba181d31f5228084344a7b` | `ddfa24b`   |
| JC4020 | `v7.10` | `0a7e50c0be07c9ecbcceadeb215048f190cfc169` | `81c79b9`   |
| JC6432 | `v7.10` | `b61a53d5c2db66aee6ca89531efb8c544d98b637` | `33379aa`   |

`v7.10^{commit}` = `main` = `origin/main` in all three production repos, and the tag is in `origin`
(`git ls-remote`). `709A` (Sync 6) stays as a historical mark. Method: patch (`git diff 709A..v7.10`)
in all three models, applied with the editor tool on top of 2a.1–2a.4. Against 709A only these files
changed; checked again at the start of the sync.

Changes in v7.10 (after 709A):
- F25: `Place::Place` copies at most the last 19 bytes of the name into `name[20]` (the beginning of
  the reversed name); `src/DB/Place.h`, all three (JC6416 `ab8b65f`, JC4020 `f864ded`, JC6432 `b61a53d`).
- F24: `SetTohenBottomLinePSZ1::okAction` writes `PSZ` instead of `HAZ`; `src/States/SetTochenState.cpp`,
  JC4020 only (`0a7e50c`). In the repo: `logicPrefs.HAZ` → `logicPrefs.PSZ`.
- `PROJECT_VER` unchanged (7.10 since 709A).

Result: the change in the repo image matches the change in production 709A → v7.10 (procedure below).
`Place.h` equals v7.10 after EOL normalization. The repo tree differs from production in the 2a
layer objects and their consumers, as before.

### Procedure: differential verification (from Sync 7)

Since 2a.3.3 the repo image is not identical to production, so the change is compared instead of the
image.

1. Files: a file that the repo has not changed since the previous sync (identical to the previous
   production commit after EOL normalization) takes the new production version; afterwards it must equal
   the production file after EOL normalization (production index LF, repo working copy CRLF). A file
   that differs (2a changes) gets the same fix in the repo's form; the two diffs are compared side by side.
   If a file that should be identical is not, stop.
2. Four builds per model, all with `SOURCE_DATE_EPOCH=1763337600` at the same path `<scratch>/b/<model>`:
   production previous and new (`git archive <full hash>`), the repo before and after. Nothing is built
   in the production project. Keep `firmware.bin`, `firmware.elf` and the `src/**/*.o`.
3. Objects: compare every `.o` of before / after, debug info ignored, every section with its
   relocations (relocations are symbolic, so code moved elsewhere does not show). Expected: the same
   objects and the same sections change in production and in the repo; sections that do not depend on
   preference addressing are byte- and relocation-identical to the new production version; in the
   others the only difference is the preference address (layer object vs `userPreferences`). Any other
   changed object or section is explained or stops the sync.
4. ELF: `nm -S -C` before / after; the changed symbols match production, other functions only by
   linker layout. RAM unchanged unless production's RAM changes.
5. `tools/flash_check.py` as a filter: before → after, `manual` only in the functions of step 3; and
   production vs repo (reference: production's `src/Preferences/UserPreferences.h`) for the previous
   pair and for the new pair, both with `manual` 0. A new category stops.
   Since 2b.1–2b.2 the production vs repo pairs are not `manual` 0 (the apply moved from the editors and
   `CoreService` to `Logic` and the registry). From Sync 8: the new pair's `manual` list is a subset of
   the previous pair's; a function that appears only in the new pair stops. For before → after the
   reference is the tree's `src/Preferences/` directory (layer objects), not a single header.
6. The fixed criterion: `prefs_contract.py check` (also with the `.cpp` files in reverse order),
   `count_prefs.py` sums unchanged (shifts between keys only as the fix explains), `count_deps.py
   --compare`, `gen_deps_doc.py check`, contract strings, `git ls-files --eol`.

Adapted code (from Sync 8): where production changes code that 2b moved elsewhere (for example
`SetOfekState::printUpdateSucc` → the registered `ofekDerive`), the same change goes into the repo's
form; those functions are listed in the sync as declared exceptions to step 3, and their behavior is
checked by `tools/prefs_write_test.py` (function bodies equal to the tool's copies, run on the real
registry).

## Sync 8: production v7.11

| Model  | Tag     | Commit                                     | Repo commit |
|--------|---------|--------------------------------------------|-------------|
| JC6416 | `v7.11` | `bb6ecee6ac3ab0370ef6b680f9c0a95f83e45957` | `585c753`   |
| JC4020 | `v7.11` | `85f7e4572ff671bbd50ef37afc771337865ff933` | `3a599e5`   |
| JC6432 | `v7.11` | `b8dde209ac9b46b69b94bf3c89b36d5a92fff24d` | `bb8b706`   |

`v7.11^{commit}` = `main` = `origin/main` in all three production repos (`git ls-remote`). The tag was
moved once before the push (amend: F34, `migratePlaceFields()` before `initPlace()`); the commits above
are the moved tag. Method: patch (`git diff v7.10..v7.11`), applied with the editor tool on top of
2a.1–2b.2. The patch is the same in all three models apart from F29 (JC6432 `MainScreen.cpp`).

Changes in v7.11 (after v7.10):
- The place model: the place fields are the source of truth, `place` is always built from them
  (`places[0]`), and `ofek` selects only the visible tables. `writeCityToFields` (a city writes its eight
  fields), `migratePlaceFields` (one-time conversion, `forceWrite` = data version 1, written last),
  called in `setup` before `initPlace`. The menu lat / long editors set `textPlace` to the default
  (custom place). `hul = nz_hul` on every change of place (both `printUpdateSucc`). `src/DB/Place.*`,
  `src/States/OfekState.cpp`, `src/main.cpp`, all three.
- F29: `MainScreen::setScreen` reuses the areas (`setArea`, `yomBig`); `src/Screens/MainScreen.cpp`,
  JC6432 only.
- `PROJECT_VER` 7.10 → 7.11.

Ported as is: `PROJECT_VER`, `Place.h` declarations, the `initPlace` block, `writeCityToFields` and
`migratePlaceFields` (layer objects), the `setup` call, F29 (`MainScreen.cpp` equals v7.11 except the
`PresentationPrefs` include and `presentationPrefs.dateFormat`, as before). Adapted to 2b.2 (declared
exceptions): the `printUpdateSucc` changes go into `ofekDerive` (a city calls `writeCityToFields`,
setValue only; `hul = nz_hul` in both branches); `SetLon/SetLatCustomState::menuAction` write `textPlace`
through `UserPreferences::write` before `writeAndApply(ofek, 0)`. Not reproduced (cosmetic): the
tab-only line after `place = &places[0]` (the editor tool cannot write a whitespace-only line) and the
missing final newline of production's `OfekState.cpp` (it ends with `SetCustomState::printUpdateSucc`,
which the repo no longer has).

Result (procedure above; `SOURCE_DATE_EPOCH=1763337600`):

| Model  | firmware.bin before → after (production) | RAM before → after (production) |
|--------|------------------------------------------|---------------------------------|
| JC6416 | 2,059,280 → 2,060,624, +1,344 (+1,040)    | 59,148 → 59,148 (0)             |
| JC4020 | 2,053,904 → 2,055,264, +1,360 (+1,088)    | 59,180 → 59,180 (0)             |
| JC6432 | 2,070,688 → 2,070,848, +160 (−64)          | 59,908 → 59,916, +8 (+8)        |

- Objects: the same objects change on both sides (`Place.cpp.o`, `OfekState.cpp.o`, `main.cpp.o`, the
  `SWversion` string; JC6432 also `MainScreen.cpp.o`). `MainScreen::Big`, `setArea`, the Big literals
  and `MatrixPanel_I2S_DMA::transform` are identical to v7.11; `Small` differs only in the `dateFormat`
  access, as before the sync. `initPlace` literals equal v7.11 except preference objects;
  `writeCityToFields` / `migratePlaceFields` differ only in preference addressing.
- `flash_check.py` before → after: `manual` only in the functions above (`menuAction` ×2, `ofekDerive`,
  `setup`; JC6432 `Big` / `Small`); `initPlace` `same-effects`. Production vs repo: `manual` 16 for
  v7.10 / before and 15 for v7.11 / after, a subset (`initPlace` left `manual`).
- `nm -S`: `writeCityToFields`, `migratePlaceFields` (JC6432 also `setArea`, `yomBig`) new on both
  sides; the size difference against production comes from the adapted functions and two template
  instances (`UserPref<double>::setValue`, `UserPreferences::write<String>`).
- `prefs_write_test.py` 72 / 72 in all three; `prefs_contract.py check` OK (also reversed);
  `count_prefs.py` +13 per model (the place fields, `forceWrite`, `textPlace`, `ofek`); `count_deps.py`
  weights only; `gen_deps_doc.py check` OK after `write`; contract strings unchanged; edited files
  `w/crlf`.

## Sync 9: production v7.11b (JC6432)

| Model  | Tag      | Commit                                     | Repo commit |
|--------|----------|--------------------------------------------|-------------|
| JC6416 | `v7.11b` | `bb6ecee6ac3ab0370ef6b680f9c0a95f83e45957` | — (no code change) |
| JC4020 | `v7.11b` | `85f7e4572ff671bbd50ef37afc771337865ff933` | — (no code change) |
| JC6432 | `v7.11b` | `c05c1479a22866d3e9ac977d533ed495c9ec0636` | `d6342b4`   |

7.11 was not published; `v7.11b` is the build to be published. Published to the server as 7.11 on 7.12.2026,
built from the commits above. In JC6416 and JC4020 `v7.11`, `v7.11a` and
`v7.11b` are the same commit (the Sync 8 commits above). In JC6432 `v7.11b` = `main` = `origin/main`
(`git ls-remote`); `v7.11a` (`8e8ebf9e3b8d225943e8d7f8e38d8551331a7088`) exists only in the local production
repo. JC6432 commits after `v7.11`: `8e8ebf9` (7.11a, color fix), `a35e2fe` (`colorDown` index 76 → 77),
`c05c147` (`SetDateFormat` relinks the color list on every change). `PROJECT_VER` stays "7.11". Method: patch
(`git diff v7.11..v7.11b`), applied with the editor tool on top of 2a.1–2b.2 and Sync 8.

Changes in v7.11b (after v7.11), JC6432 only:
- The info of the Small layout: `txtInfoUp` ← `colorUp`, `txtInfoDown` ← `colorDown` (were `RED` / `WHITE`).
  Big: `colorUp` still colors the info; the countdown to netz stays `colorUp` in both layouts.
- New preference `colorDown`: index 77, default 6, NVS `clk` / `colorDown` U8, last in the load order.
- The color menu list is linked per `screen` and `dateFormat` (`Logic::initColorStates`, called by
  `initStates`, the layout switch in `MainState::upAction` / `downAction`, and `SetDateFormat::okAction`);
  entry at Middle. Frames: Up on `infoUp` (Small) / `infoAll` (Big), Down on `infoDown`. New classes
  `ColorDownLine` / `SetColorDownLine`.
- `MainState::initInfoSetFuncList1`: the two overwritten sets fixed (indexes 0–29, `numOfInfoSets` 30).

Ported as is, with the repo's names (`displayPrefs`, `presentationPrefs.layout.screen`,
`presentationPrefs.dateFormat`): `Screens.h` (identical to v7.11, takes v7.11b), `Logic.h` / `Logic.cpp`,
`States.h`, `ColorState.cpp` (plus the `PresentationPrefs` include), `MainState.cpp`, `MainStateInfoSets1.cpp`,
`SetClockState.cpp`. `colorDown` in the repo's form: `colorDownDef` in `DisplayPrefs.cpp` (`PR_MIN_MAX` 0..6
like the other colors, with `static_assert`), the field in `DisplayPrefs`, `&displayPrefs.colorDown` after
`&systemPrefs.bt` in `allPrefsArray`, `numSimplePrefs` 75 → 76. Not reproduced (cosmetic): trailing spaces on
nine new lines of `Logic::initColorStates`, the whitespace-only lines in `initStates` and `ColorState.cpp`,
and the missing final newline of production's `ColorState.cpp` (the editor tool cannot write trailing
whitespace). The same tool limit stripped the trailing space of seven existing lines in the edit
context (`ColorState.cpp` 4, `MainState.cpp` 3); by the owner's decision they were restored with a one-off
patch (exception to the editor-tools rule), and `git diff` equals `git diff -w`. The image did not change.

Result (procedure above; `SOURCE_DATE_EPOCH=1763337600`; JC6432 only):

| firmware.bin before → after (production v7.11 → v7.11b) | RAM before → after (production) | Flash (pio) |
|-----------------------------------------------------------|---------------------------------|-------------|
| 2,070,848 → 2,071,520, +672 (2,070,080 → 2,070,784, +704) | 59,916 → 59,980, +64 (61,932 → 62,004, +72) | 2,064,273 → 2,064,945 |

- Objects: the same 19 objects change on both sides; the repo adds `DisplayPrefs.cpp.o` (the definition
  site). Production also changes the sections that address `userPreferences` (its class grew), the repo the
  definition site and `allPrefsArray`. In production `Logic::goToMenuCommand` `.text` moves one padding byte
  (same instructions). Production vs repo, every section: 912 differ for v7.11 / before, 926 for v7.11b /
  after; the 14 new ones are the new or changed functions that read a preference (`initColorStates`, the
  `ColorUpLine` / `ColorDownLine` frames, `SetColorDownLine::menuAction` / `okAction`) and the
  `goToMenuCommand` padding byte; none disappears.
- RAM: +12 per `UserPref` in the repo, +20 in production; the rest (52) is the two new states in `Logic`.
- `flash_check.py` before → after: `manual` only the changed functions (`ColorUpLine::showStateScreen` /
  `stateLoop`, `Logic::Logic`, `configStates`, `initStates`, `MainState::upAction` / `downAction` / `setText`,
  `SetDateFormat::okAction`); `planned` `DisplayPrefs::DisplayPrefs`; 7 `same-effects` (offsets in `Logic`).
  Production vs repo: `manual` 15 for v7.11 / before and the same 15 for v7.11b / after; no new function, no
  new category.
- `nm -S`: the changed symbols match production, apart from preference addressing (`displayPrefs`,
  `allPrefsArray`, `DisplayPrefs::DisplayPrefs`, `colorDownDef` vs `userPreferences`,
  `UserPreferences::UserPreferences`, `setup`) and size changes from linker layout (production
  `Area::addText(int, Text&)`, repo three `SetTohenIluy*::showStateScreen` and `removeTextByIndex`).
- Contract change (approved with the Sync 9 plan): `prefs_contract.py write JC6432`; the baseline diff is
  only `colorDown` (77, default 6, `clk`), `[simplePrefs]` 75 → 76, `[allPrefs]` 125 → 126, and one
  `getUChar colorDown 6` in the NVS log. `check` OK for all three, also with the `.cpp` files in reverse order.
- `prefs_write_test.py` 72 / 72 in all three; `count_prefs.py` 948 → 962 (`colorDown` +5, `dateFormat` +4,
  `screen` +5); `count_deps.py --compare`: new include edges `States/ColorState → Preferences/PresentationPrefs`
  and `States/MainState → Logic`, the rest weights; `gen_deps_doc.py check` OK (JC6416, 417 edges, 7,504
  references); other contract strings unchanged; edited files `w/crlf` (`DisplayPrefs.*` `w/lf`, F20).

## שרשרת הכלים: espressif32 9.0.0 (U2, ענף `toolchain-upgrade`)

לא סנכרון מהפרודקשן: שינוי חוזה 7 בהחלטת הבעלים (9.12.2026). הפרודקשן נשאר על espressif32 6.12.0. פירוט:
`docs/toolchain.md`; רשומת הצעדים: `refactor-log.md`, "שדרוג שרשרת הכלים".

- **הבסיס הבינארי השתנה.** מ-U2 ה-repo נבנה בשרשרת כלים אחרת מהפרודקשן, ולכן אין עוד השוואה בינארית ישירה
  בין ה-repo לפרודקשן. בסנכרון הבא מהפרודקשן שיטת ההשוואה הדיפרנציאלית (מ-Sync 7) נשארת: הפרודקשן לפני /
  אחרי נבנה על 6.12.0, ה-repo לפני / אחרי על 9.0.0, ומשווים את השינויים, לא את התמונות.
- **הנתיב של הליבה נכנס לבינארי.** `__FILE__` בכותרות של הליבה ושל הספריות מכניס את הנתיב המלא של החבילה
  לתמונה. לכן אותו מקור נותן תמונה שתלויה במחשב ובנתיב. אחרי התקנת 9.0.0 ליבת 2.0.17 עברה לתיקייה
  `framework-arduinoespressif32@3.20017.241212+sha.dcc1105b` (28 תווים יותר), ותמונת 6.12.0 של כל דגם גדלה
  ב-336 בתים (12 מופעים × 28) בלי שינוי קוד: JC6432 2,071,520 (Sync 9) → 2,071,856. גדלי Sync 1–9 נבנו עם
  הנתיב הקודם. רעיון לבנייה שלא תלויה בנתיב: P19.
- **bootloader, טבלת מחיצות, `boot_app0`** (SHA-256, 16 התווים הראשונים):

  | קובץ | 6.12.0 | 9.0.0 |
  |------|--------|-------|
  | `bootloader.bin` | 17,568 בתים, `0957B3CFDBD1A650` | 23,536 בתים, `063D3B00CB23891B` (מגרסה 8 נצרב בהתקנה בכבל, החלטת הבעלים 10.12.2026; `toolchain.md` §9) |
  | `partitions.bin` | 3,072 בתים, `BD0F7954ACA2EF7D` | זהה |
  | `boot_app0.bin` | `F94C5D786A7A8FAB` | זהה (בכל תיקיות הליבה המותקנות) |