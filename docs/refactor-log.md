# Refactor log

One entry per approved step. Anything that looks like a bug or a contract inconsistency is
recorded under **Findings** and is not fixed in code as part of a refactor step.

## Steps

### Stage 0 / A — contracts extraction

- **A.1** — Created `docs/refactor-log.md` (this file) with initial Findings.
  No code changes.
- **A.2** — Created `docs/contracts/ble.md`. Extended F3; added F4–F9. App-side facts
  (encoding, MTU, defaults) taken from the app source as reported by the user. No code changes.

### Production ports

- **Production port 7.06** (commit `3c67caa`) — full copy of production `v7.06` into all three
  models; covers 7.05 and 7.06. Details in `docs/baseline.md`, Sync 2. `Preferences/` unchanged
  (keys, indexes, types, defaults). Resolved F1. Recorded F10–F14.
- **Production port 7.07** (commit `dcd2cdb`) — full copy of production `v7.07` into all three
  models. Details in `docs/baseline.md`, Sync 3. `Preferences/` unchanged. Closed F12 and F14;
  F11 partly resolved; F8 updated; recorded F15.
- **Production port 7.08** (commit `d01dd0f`) — mixed method: full copy of production `v7.08`
  into JC4020 and JC6432, patch `v7.07..v7.08` into JC6416 (on top of 2a.1–2a.2). Details in
  `docs/baseline.md`, Sync 4. `Preferences/`: `dayIndex` removed (index 3 is a gap); all other
  keys, indexes, types and defaults unchanged. Closed F8, F11 and F16; F13 stays open (fix in
  `ledhaarets-build`); recorded F19. The adaptation of the new JC6416 code to 2a is step 2a.2.7.
  - **Build at `d01dd0f`** (clean `pio run`, env `esp32dev`; build only, no device operations):

    | Model | `firmware.bin` | RAM | Flash | Compiler warnings |
    |---|---|---|---|---|
    | JC6416 | 2,060,800 | 61,100 | 2,054,229 | 0 |
    | JC4020 | 2,055,536 | 61,132 | 2,048,961 | 0 |
    | JC6432 | 2,072,400 | 61,924 | 2,065,825 | 0 |

    JC6416 figures are from the 2a.2.7 reference build (same tree, `SOURCE_DATE_EPOCH` set);
    JC4020 and JC6432 were built without it.
- **Production port 7.09** (Sync 5; commits `7066e4e` JC6416, `da5a349` JC4020, `1cb790a`
  JC6432) — patch `v7.08..v7.09` in all three models, on top of 2a.1–2a.3.2;
  `UserPreferences.h` copied from production as is (one-time exception to the editing rule,
  approved by the owner). Details in `docs/baseline.md`, Sync 5.
  - **Before the sync:** `672aa78` — the host stub of `tools/prefs_contract.py` had no
    `String(const char*, length)`, so the registry with F22 did not compile on the PC. Added the
    Arduino-ESP32 2.0.17 signature; on the tree of `32f2b10` the output of all three models is
    identical to the baselines.
  - **Closed in 7.09:** F17, F19, F21, F22. F2 is closed in production too (one table in all
    three models). F9 updated (`leil` is 1 in all models).
  - **`printAll`** is back (production keeps it for debug): documented deviation from 2a.3.1.
  - **Contract change (owner's decision, in production since 7.09):** JC6416 / JC4020 defaults
    `leil` 0 → 1 and `screen` 1 → 2 (aligned with JC6432; `screen` has no consumer on these
    models, so no display change). `PREF_OP_READ` of a key never written returns the new default;
    `PREF_OP_SYNC` now reports 43 for a stored `leil` 0 and 75 for a stored `screen` 1 (e.g. after
    "reset settings" on 7.08, which saves every default), and no longer reports a stored `leil` 1.
    `docs/contracts/prefs/JC6416.txt` and `JC4020.txt` rewritten (only these two defaults);
    JC6432 baseline unchanged.
  - **Out of scope:** F22 also exists in BA6416, BC6416, JC8040 and Laniado (owner's report).
  - **Verification** (reference: clean builds of `672aa78`; `SOURCE_DATE_EPOCH=1763337600` in
    every build; comparison procedure in `docs/baseline.md`, Sync 5):

    | Model | `firmware.bin` | RAM | Flash | Compiler warnings |
    |---|---|---|---|---|
    | JC6416 | 2,061,040 → 2,061,072 (+32) | 61,172 | 2,054,457 → 2,054,501 | 0 |
    | JC4020 | 2,055,760 → 2,055,680 (−80) | 61,204 | 2,049,181 → 2,049,097 | 0 |
    | JC6432 | 2,072,400 → 2,072,448 (+48) | 61,924 | 2,065,825 → 2,065,869 | 0 |

    - Versus production v7.09, all three: `compare_bins.py` "Only metadata differs"; ELF after
      `--strip-debug` byte-identical; `nm -C --size-sort` identical.
    - `prefs_contract.py check`: JC6416 / JC4020 differ from the old baseline only in the `leil`
      and `screen` defaults; JC6432 OK. Against JC6432 only `colorYom` / `colorParasha` differ.
    - `count_deps.py --compare` (tree of `32f2b10`): `RegsScreen -> PresentationPrefs` 12 → 12
      (`leil` −2, `timeFormat` +2) in all three; JC4020 also `MainStateTimeSets -> DB/Dict` 2 → 1
      (`daysOfTheWeek` in a removed F21 print). Preference consumer sums unchanged: 784 / 820 / 847.
    - `UserPreferences.h` `cmp`-equal to production, `w/crlf`. UUIDs, NVS namespaces and keys,
      advertisement prefix unchanged.
    - `diff -r` of the production tree and the repo: only the 2a views and their consumers, and
      helper files that exist only in production.
  - **Docs:** `dependencies.md` regenerated (`gen_deps_doc.py write`). It had not been regenerated
    after 2a.3.2 (`check` failed already at `32f2b10`: three view edges, +12 references);
    `CLAUDE.md` now runs `check` in every step that changes edges.
- **Production port 709A** (Sync 6; commits `2b1617c` JC6416, `c53643a` JC4020, `cdc789c` JC6432)
  — patch `v7.09..709A` in all three models, on top of 2a.1–2a.3.2. `709A` is a temporary
  production tag (not a release; to be replaced by `v7.10` and deleted), so the production commits
  are recorded by hash: JC6416 `8d4db32dc3000fc33d533aa5423c92ff79b4187b`, JC4020
  `225ed5ed5fa4fdae77f0cdf8763cc2ddb49d2e78`, JC6432 `7da8a8aaf6e6ed7f405bfeab928dd4c7bc653699`.
  Details in `docs/baseline.md`, Sync 6.
  - **Before the sync:** `63f997c` — `CLAUDE.md`: the contract-change rule replaces "No change to
    NVS keys …", and approval of a sequential plan replaces the diff before editing (step 1 of
    the saved 2a.3.3 plan, not applied until then).
  - **Synced:** F13, S4, S6, S8; `PROJECT_VER` 7.09 → 7.10.
  - **One-time exception** (owner's decision): `src/States/ConfigState.cpp:30-31` in JC4020 and
    JC6432 (S8: `showStateScreen()` with 4 trailing spaces, `{ ` with 1). The editor tool strips
    trailing whitespace, so the two lines were written by an exact byte replacement script.
  - **Commit fix:** the staged `git rm` of the JC6432 `or_*` files first went into the JC6416
    commit; restored to the index and the commit amended before anything else (local, not
    pushed). Each model commit holds only its own files.
  - **Recorded:** F23.
  - **Verification** (reference: clean builds of `63f997c`, and clean builds of `git archive
    <commit>` of production; `SOURCE_DATE_EPOCH=1763337600` in every build):

    | Model | `firmware.bin` | RAM | Flash | Compiler warnings |
    |---|---|---|---|---|
    | JC6416 | 2,061,072 → 2,061,072 (0) | 61,172 | 2,054,501 | 0 |
    | JC4020 | 2,055,680 → 2,055,680 (0) | 61,204 | 2,049,097 | 0 |
    | JC6432 | 2,072,448 → 2,072,448 (0) | 61,924 | 2,065,869 | 0 |

    - Versus production 709A, all three: `compare_bins.py` "Only metadata differs"; ELF after
      `--strip-debug` byte-identical; `nm -C --size-sort` identical.
    - Files: `platformio.ini`, `Area.cpp`, `Display.cpp`, `Clock.h`, `stamp_app_desc.py` have the
      709A blob in all three. `ConfigState.cpp`, `OfekState.cpp`: the diff to 709A equals the diff
      to v7.09 before the sync (2a lines only). `diff -r` of 709A and the repo: the same files and
      content as before the sync, plus helper files that exist only in production.
    - `prefs_contract.py check`: OK for all three. `count_prefs.py`: identical.
    - `count_deps.py --compare` (tree of `63f997c`): JC6416 and JC4020 `Area -> Display` 29 → 28
      (the definition of `display` moved to `Display.cpp`); JC6432 no change. Preference consumer
      sums unchanged: 784 / 820 / 847.
    - UUIDs, NVS namespaces and keys, advertisement prefix unchanged. `git ls-files --eol`: edited
      files `w/crlf`, as before.
  - **Docs:** `dependencies.md` regenerated (`gen_deps_doc.py write`; by hand: §1 and §4 totals
    7,176 → 7,175, the §3 and §5.1 graphs 29 → 28, §5 "28 references from `Area`", §8 `display`
    defined in `Display.cpp:3`); `check` OK (421 edges, 7,175 references). `notes.md` (`display` in
    `Display.cpp`), `environment.md:95` (`HARDWARE_VERSION` removed, F13).
- **Production port v7.10** (Sync 7; commits `ddfa24b` JC6416, `81c79b9` JC4020, `33379aa` JC6432) —
  patch `709A..v7.10` in all three models, on top of 2a.1–2a.4. Production commits (`v7.10^{commit}` =
  `main` = `origin/main`, tag present in `origin`): JC6416 `ab8b65f1617570b3c0ba181d31f5228084344a7b`,
  JC4020 `0a7e50c0be07c9ecbcceadeb215048f190cfc169`, JC6432 `b61a53d5c2db66aee6ca89531efb8c544d98b637`.
  Against 709A only `src/DB/Place.h` (all three) and `src/States/SetTochenState.cpp` (JC4020) changed.
  `709A` stays as a historical mark (Sync 6). Details in `docs/baseline.md`, Sync 7.
  - **Synced:** F25 (`Place::Place` keeps the last 19 bytes of the reversed name), F24 (JC4020,
    `SetTohenBottomLinePSZ1::okAction` writes `PSZ`; applied in the repo's form, `logicPrefs.HAZ` →
    `logicPrefs.PSZ`). `PROJECT_VER` stays 7.10.
  - **Method:** first sync after 2a.3.3 / 2a.4, so the repo image is no longer identical to production
    and the identity procedure of Sync 5 does not apply. Differential verification instead (procedure in
    `docs/baseline.md`, "from Sync 7"): `Place.h` was identical to 709A in the repo; after the edit (editor
    tool, CRLF kept) it equals v7.10 after EOL normalization.
  - **Verification** (`SOURCE_DATE_EPOCH=1763337600` in every build; four builds per model at the same
    path: production 709A and v7.10 from `git archive <hash>`, the repo before and after):

    | Model | `firmware.bin` repo | production 709A → v7.10 | RAM | Flash (pio) | Warnings |
    |---|---|---|---|---|---|
    | JC6416 | 2,059,392 → 2,056,912 (−2,480) | −2,352 | 59,012 (0) | 2,052,821 → 2,050,329 | 0 |
    | JC4020 | 2,053,936 → 2,051,664 (−2,272) | −2,368 | 59,052 (0) | 2,047,365 → 2,045,081 | 0 |
    | JC6432 | 2,070,752 → 2,068,384 (−2,368) | −2,304 | 59,772 (0) | 2,064,173 → 2,061,809 | 0 |

    - Objects (`.o`, debug info ignored, every section with its relocations): in production and in the
      repo the same objects differ: `Place.cpp.o` (all three) and `SetTochenState.cpp.o` (JC4020). In
      `Place.cpp.o` the constructor is no longer inlined: `Place::Place` (C1 / C2, 0x66 bytes) is new,
      `_GLOBAL__sub_I_place` (the `places[]` table) 0x1c45 → 0x12d6, `initPlace` smaller. `Place::Place`
      and `_GLOBAL__sub_I_place` are byte- and relocation-identical to production v7.10. In
      `SetTochenState.cpp.o` the code of `PSZ1::okAction` is unchanged and its literal moves to `PSZ`
      (production `userPreferences+0x1050` → `+0x1038`, repo `logicPrefs+0xf0` → `+0xe4`);
      `HAZ1::okAction`, folded into `PSZ1::okAction` before (same address), is its own function again.
    - `nm -S`: the same changed symbols as in production, plus functions outside the changed objects that
      shrink by 4–24 bytes (linker layout), in production too.
    - `flash_check.py` before → after: `manual` only `initPlace` and `_GLOBAL__sub_I_place`; the rest
      `same-effects` (JC6416 7: `TwoWire::*`, `Metadata::combineManufacturerData`; JC4020 3: `TwoWire::*`;
      JC6432 2: `SetTohenBottomLineHaftara` / `Tfila::showStateScreen`). No new category. Production
      vs repo (reference `UserPreferences.h` of production): `manual` 0 for 709A / before and for v7.10 /
      after; `initPlace` is `same-effects` in both pairs.
    - `prefs_contract.py check` OK for all three, also with the `.cpp` files in reverse order (scratch
      wrapper). `count_prefs.py`: identical except HAZ / PSZ in JC4020 (`SetTochenState` writes `HAZ`
      4 → 3, `PSZ` 2 → 3, F24). `count_deps.py --compare`: JC4020 `SetTochenState -> LogicPrefs` 120 → 120
      (`logicPrefs.HAZ` −1, `logicPrefs.PSZ` +1), otherwise no change; consumer sums (count_deps)
      unchanged: 784 / 820 / 847. `gen_deps_doc.py check` OK (420 edges, 7,444 references).
    - UUIDs, NVS namespaces and keys, advertisement prefix unchanged. `git ls-files --eol`: edited files
      `w/crlf`.
  - **Read only, by the owner's decision:** the open part of F25 checked in all three models; the
    preferences used as an array index without protection are F27, the rest is P1. F24 and F25 removed
    from Findings. The rationale of the `textPlace` draft range (2a.4) updated, the value unchanged; P9.
  - **Clock test** (owner, 24.11.2026; builds of HEAD `e71895d`, copied to
    `ledhaarets-fw-builds/sync7/<model>/`): passed.
    - F25, JC6416 / JC4020 / JC6432: a 27-letter name shows as its first 19 letters, the app shows the
      full name, a short name shows complete; the same after power off and on.
    - F24, JC4020: after choosing PSZ "on time", PSZ = 1 and HAZ stays 0 (registers screen).
- **Production port v7.11** (Sync 8; commits `585c753` JC6416, `3a599e5` JC4020, `bb8b706` JC6432, tool
  `d12df66`) — patch `v7.10..v7.11` in all three models, on top of 2a.1–2b.2. Production commits
  (`v7.11^{commit}` = `main` = `origin/main`): JC6416 `bb6ecee6ac3ab0370ef6b680f9c0a95f83e45957`, JC4020
  `85f7e4572ff671bbd50ef37afc771337865ff933`, JC6432 `b8dde209ac9b46b69b94bf3c89b36d5a92fff24d` (the tag
  after the amend for F34). Details in `docs/baseline.md`, Sync 8.
  - **Synced:** the place model ("Decisions", "The place model"; done in production 7.11) and F29 (JC6432).
    `PROJECT_VER` 7.10 → 7.11.
  - **F34 (found in the review of the 7.11 plan, fixed before the release):** the first 7.11 tag called
    `initPlace(); migratePlaceFields();` in `setup`, so on the first boot after the upgrade `place` was built
    from the fields before the conversion wrote them, and the times of a city clock were those of the old
    fields until the next `initPlace`. The owner fixed the order inside 7.11 before the push (amend, the tag
    moved): `migratePlaceFields(); initPlace();`. No field clock got the wrong order; no hotfix port. The
    source check of `prefs_write_test.py` requires this order.
  - **Ported as is:** `PROJECT_VER`; `Place.h` (`writeCityToFields`, `migratePlaceFields`); the `initPlace`
    block (`place = &places[0]`, the city's tables copied when `ofek` ≠ 0); `writeCityToFields` and
    `migratePlaceFields` with the layer objects (`forceWrite` stays in the registry); the `setup` call; F29
    (`MainScreen.cpp` equals v7.11 except the `PresentationPrefs` include and `dateFormat`).
  - **Adapted to 2b.2 (declared exceptions in the differential check):**
    - The changes of `SetOfekState::printUpdateSucc` and `SetCustomState::printUpdateSucc` go into
      `ofekDerive` (`src/DB/Place.cpp`): a city calls `writeCityToFields` (setValue only, "a derived write
      is `setValue` only"); `hul = nz_hul` in both branches. The F28 order is already in
      `Logic::applyPrefs` (`initPlace` after the derivation).
    - `SetLonCustomState::menuAction` / `SetLatCustomState::menuAction`: `UserPreferences::write(textPlace,
      default)` before `writeAndApply(ofek, 0)`.
    - Not changed, as in production: the height and time zone editors (no `hul`), `CoreService` (a BLE
      write of a place field stays without apply).
    - Not reproduced (cosmetic): the tab-only line after `place = &places[0]` (the editor tool cannot write
      a whitespace-only line) and the missing final newline of production's `OfekState.cpp` (it ends with
      `SetCustomState::printUpdateSucc`, which the repo no longer has).
  - **Verification** (`SOURCE_DATE_EPOCH=1763337600` in every build; four builds per model at the same
    path: production v7.10 and v7.11 from `git archive <hash>`, the repo before and after):

    | Model | `firmware.bin` repo | production v7.10 → v7.11 | RAM repo (production) | Flash (pio) | Warnings |
    |---|---|---|---|---|---|
    | JC6416 | 2,059,280 → 2,060,624 (+1,344) | +1,040 | 59,148 (0; 0) | 2,052,701 → 2,054,045 | 0 |
    | JC4020 | 2,053,904 → 2,055,264 (+1,360) | +1,088 | 59,180 (0; 0) | 2,047,333 → 2,048,681 | 0 |
    | JC6432 | 2,070,688 → 2,070,848 (+160) | −64 | 59,908 → 59,916 (+8; +8) | 2,064,109 → 2,064,273 | 0 |

    - Objects: the same objects differ in production and in the repo (`Place.cpp.o`, `OfekState.cpp.o`,
      `main.cpp.o`, the `SWversion` string; JC6432 `MainScreen.cpp.o`). Repo sections: `initPlace`,
      `ofekDerive`, `writeCityToFields`, `migratePlaceFields`, `SetLat/SetLonCustomState::menuAction`,
      `setup`, and two template instances (`UserPref<double>::setValue`, `UserPreferences::write<String>`).
      Against v7.11: `MainScreen::Big`, `setArea`, `MatrixPanel_I2S_DMA::transform` and the Big literals
      identical; `Small` differs only in the `dateFormat` access (4 bytes, as before the sync); `initPlace`
      literals equal except preference objects; `writeCityToFields` / `migratePlaceFields` differ only in
      preference addressing. Production also changes `SetGovaCustomState` / `SetTimeZoneCustomState::okAction`
      without a source change (compiler layout); in the repo they are unchanged.
    - `nm -S`: `writeCityToFields`, `migratePlaceFields` (JC6432 also `setArea`, `yomBig` 4 bytes) new on
      both sides; the other changed symbols as in production, `printUpdateSucc` → `ofekDerive`.
    - `flash_check.py` before → after (reference: the tree's `src/Preferences/`): `manual` only
      `SetLat/SetLonCustomState::menuAction`, `ofekDerive`, `setup` (JC6416: same size), JC6432
      `MainScreen::Big` / `Small`; `initPlace` `same-effects`; JC4020 4 × `TwoWire::*` `same-effects` (linker
      layout). Production vs repo (reference `UserPreferences.h` of production, unchanged in 7.11): `manual`
      16 for v7.10 / before (since 2b.1–2b.2) and 15 for v7.11 / after, a subset (`initPlace` left
      `manual`); no new function, no new category. The procedure in `baseline.md` is updated for this.
    - `prefs_write_test.py` 72 / 72 in all three (source bodies, 94 cities within the ranges, city write,
      five migration cases). `prefs_contract.py check` OK, also with the `.cpp` files in reverse order.
      `count_prefs.py` +13 per model (872 → 885, 914 → 927, 935 → 948): `forceWrite` +2, `ofek` +3,
      `textPlace` +5, `nz_lat`, `nz_long`, `nz_height`, `timezone` +1 each, `hul` −1. `count_deps.py
      --compare`: weights only (`DB/Place → DataPrefs` 22 → 29, `States/OfekState → DataPrefs` 30 → 34,
      `DB/Place → UserPreferences` 10 → 12, `States/OfekState → UserPreferences` 28 → 30, `main → DB/Place`
      2 → 3; JC6432 `Screens/MainScreen → Area` 84 → 6); consumer sums 861 / 897 / 924 → 876 / 912 / 939.
      `dependencies.md` regenerated (`write`; by hand the §1 and §4 totals 7,488 → 7,504, the §3 graph
      `States → Prefs` 383, `DB → Prefs` 264, `main → DB` 7); `check` OK (417 edges, 7,504 references).
    - UUIDs, NVS namespaces and keys, advertisement prefix unchanged. `git ls-files --eol`: edited files
      `w/crlf` (tools `w/lf`, as before).
  - **Closed:** F29 (removed from Findings), P15 (done), "The place model" (done in 7.11). F28, fixed in the
    repo in 2b.2, is now fixed in production as well.
  - **Owner's decisions after the sync (2.12.2026):** the new `flash_check.py` criterion for production vs
    repo (the new pair's `manual` list a subset of the previous pair's, no new function; `baseline.md`,
    procedure step 5) approved; the two cosmetic deviations not reproduced accepted; the order fix in
    `prefs_write_test.py` (`timezone` set before "apply not always, same") accepted.
  - **City count:** `places[]` has 95 entries (entry 0 and 94 cities) in all three models and in
    production; `ofek` 0..94, as in `ofekDef`. The "107" in the 7.11 plan was a counting error. A range
    derived from the array: P17.
  - **Clock test** (owner, 2.12.2026, all three models): passed.
    - Upgrade of a clock on a city: the fields and `forceWrite` = 1, times correct from the first boot.
    - A city from the menu, and from the app (list and map): the clock holds the city's data.
    - Height edit with a city: the times change; `ofek`, the name and `hul` unchanged.
    - Latitude edit: `ofek` = 0, the name "custom", `hul` = `nz_hul`.
    - Entry 0: fields and name kept. A custom place from the app: its fields and name kept.
    - Reset of the preferences: Tel Aviv in the fields, `forceWrite` = 1.
    - JC6432: screen toggle and font change, the display correct in both layouts (F29).
- **Production port v7.11b** (Sync 9; commit `d6342b4` JC6432, with the prefs baseline) — patch `v7.11..v7.11b`, JC6432 only, on top of
  2a.1–2b.2 and Sync 8. Production commit JC6432 `c05c1479a22866d3e9ac977d533ed495c9ec0636` (`v7.11b` =
  `main` = `origin/main`). JC6416 / JC4020: `v7.11b` is the Sync 8 commit, no code change. 7.11 was not
  published; `v7.11b` is the build to be published. `PROJECT_VER` stays "7.11". Details in `docs/baseline.md`,
  Sync 9.
  - **Synced (7.11a, `8e8ebf9`):** the info of the Small layout in `colorUp` (title) and `colorDown` (value);
    the new preference `colorDown`; the color menu list linked per `screen` and `dateFormat`
    (`Logic::initColorStates`, entry at Middle); the frames of Up / Down; `ColorDownLine` /
    `SetColorDownLine`; the two overwritten Big info sets (`display-elements-mapping.md` §7.3).
  - **Fixed in production before the sync, from the review of the Sync 9 plan (3.12.2026), and synced:**
    - The 7.11a index of `colorDown` was 76, the same as `bt`; `PREF_OP_SYNC` would have reported 76 for both.
      Fixed to 77 (`a35e2fe`). No field clock had it.
    - `SetDateFormat::okAction` relinked the color list only when the new value was 8; from 8 to another value
      the list stayed in the "8" form until a layout switch or a reboot. Fixed: relinks on every change
      (`c05c147`).
    - Neither gets a Finding number.
  - **Contract change** (approved with the plan): the new key `colorDown` (NVS `clk`, U8, default 6, BLE index
    77), JC6432 only. `docs/contracts/prefs/JC6432.txt` rewritten (`prefs_contract.py write`); `ble.md` §8
    updated. The app maps up to 71, so 77 has no effect on it today.
  - **Ported as is, with the repo's names;** `colorDown` in the repo's form (`colorDownDef` in
    `DisplayPrefs.cpp`, `PR_MIN_MAX` 0..6, after `bt` in `allPrefsArray`). Not reproduced (cosmetic): the
    trailing spaces and whitespace-only lines of the new code, and the missing final newline of production's
    `ColorState.cpp` (the editor tools strip trailing whitespace).
  - **Tool limit, owner's decision (3.12.2026):** the editor tools (Edit and Write) strip trailing whitespace
    from every line they write, so seven existing lines in the edit context lost their trailing space
    (`ColorState.cpp` 4, `MainState.cpp` 3). They were restored with a one-off patch (a declared exception
    to the editor-tools rule); afterwards `git diff --stat` equals `git diff -w --stat`, and the image is
    byte-identical to the verified build. For later steps: keep lines with trailing whitespace out of the
    edit context.
  - **Verification** (`SOURCE_DATE_EPOCH=1763337600`; four builds at the same path: production v7.11 and
    v7.11b from `git archive`, the repo before and after):

    | Model | `firmware.bin` repo | production v7.11 → v7.11b | RAM repo (production) | Flash (pio) | Warnings |
    |---|---|---|---|---|---|
    | JC6432 | 2,070,848 → 2,071,520 (+672) | +704 | 59,916 → 59,980 (+64; +72) | 2,064,273 → 2,064,945 | 0 |

    - Objects: the same objects change on both sides, plus the repo's definition site `DisplayPrefs.cpp.o`.
      The other differences are preference addressing (production's `UserPreferences` class grew; in the
      repo only `displayPrefs` and `allPrefsArray`). Production vs repo, every section: 912 differ before, 926
      after; the 14 new ones are new or changed functions that read a preference, and one padding byte of
      `goToMenuCommand` in production. RAM: `UserPref` 12 B in the repo, 20 B in
      production; the two new states 52 B on both sides.
    - `flash_check.py` before → after: `manual` only the changed functions; `planned` `DisplayPrefs::DisplayPrefs`.
      Production vs repo: `manual` 15 for both pairs, the same list; no new function, no new category.
    - `nm -S`: the changed symbols as in production, apart from preference addressing and linker layout.
    - `prefs_contract.py check` OK for all three (also reversed); `prefs_write_test.py` 72 / 72;
      `count_prefs.py` 948 → 962 (`colorDown` +5, `dateFormat` +4, `screen` +5); `count_deps.py --compare`: new
      include edges `ColorState → PresentationPrefs`, `MainState → Logic`, otherwise weights;
      `gen_deps_doc.py check` OK (no regeneration: the map is JC6416). UUIDs, NVS namespaces and other keys,
      advertisement prefix unchanged. `git ls-files --eol`: edited files `w/crlf` (`DisplayPrefs.*` `w/lf`, F20).
  - **Owner's decisions on the display mapping (3.12.2026; `display-elements-mapping.md` §7, §8):**
    - §7.1, §7.2, §7.3: fixed in 7.11a (above).
    - §7.6: the Gregorian date in the JC6416 rotation is info, not the same element as the Gregorian date
      in the top line. It stays `colorBottomT`. JC4020 stays as it is.
    - §7.7 (`showAll`, JC4020): intentional, a debug tool. Not touched.
    - The entry of the JC6432 color list at Middle is intentional.
    - Open: the frame of Up in JC6416 when `dateFormat` = 8 (F35).
  - **Open decision: `colorDown` in JC6416 / JC4020** (owner, 3.12.2026): option ד of the plan. Deferred to
    major 8 or to the "color per element" model (`display-elements-mapping.md` §6). Until then as in
    production: JC6432 has 76 simple preferences (highest index 77), JC6416 / JC4020 75 (highest 76). The other
    options were: an unused row in the repo only (indexes equal, but the repo differs from production and a
    menu reset writes a new NVS key on those clocks), or an unused row in production too (a release for both
    models).
  - **Technical debt** (temporary, resolved in the display refactor; `roadmap.md`, "ריפקטור התצוגה"):
    - `Logic` reads `screen` and `dateFormat` to link the color list.
    - `ColorUpLine` and `ColorDownLine` choose the frame by `screen`.
    - `colorUp` means "info" in JC6432 and "dates" in JC6416 / JC4020.
  - **Clock test:** pending (JC6432).

### Stage 2a — per-layer preference structs

- **2a.1** (JC6416) — Added per-layer preference views under `JC6416/src/Preferences/`:
  `DataPrefs.h` (`dataPrefs.place` / `.zmanim` / `.minhagim`), `LogicPrefs.h`,
  `PresentationPrefs.h` (`presentationPrefs`, with `layout`: `middleLine`, `upLine`, `screen`),
  `DisplayPrefs.h`, `SystemPrefs.h` (`bt` only), `UserContent.h` (`textPrefs`), and
  `PrefsViews.cpp` (`static_assert` per field, no code or data).
  - **Form:** structs of `UserPref<T> &` references, instances `inline constexpr` in the
    headers, bound to the existing `userPreferences` fields. Field names equal the keys; fields
    in each struct are in BLE index order. Classification as in `docs/architecture/preferences.md`
    §3/§4 (commit `e76aaea`).
  - **Not in any struct:** `forceWrite` (central registry), `dayIndex` (to be removed, F16).
  - **No consumer changes.** No existing file changed; JC4020 and JC6432 untouched.
  - **Verification** (reference: clean build of `e76aaea`, built before editing):
    - `pio run -d JC6416` (env `esp32dev`) succeeds; full build, 0 compiler warnings before
      and after. GCC 8.4 accepts `inline constexpr`; no fallback needed.
    - `firmware.bin` 2,060,912 bytes before and after (delta 0). RAM 61,124 and Flash
      2,054,341 bytes, unchanged.
    - `nm -C --size-sort`: identical.
    - `tools/compare_bins.py`: 66 bytes differ — 32 in `app_desc` (ELF SHA-256), 33 in the
      trailer, and 1 in code: a `__TIME__` digit in `getDate` (`src/Screens/VersionScreen.cpp:33`,
      `movi.n a15, 52` vs `54`), from recompiling at a different time.
    - Coverage script against `preferences.md` §4: 71 fields, each exactly once, each in the
      struct matching its layer column, index order kept; `forceWrite` and `dayIndex` absent;
      `UserContent` refers to `textPrefs`.
    - `git status`: only the 7 new files. Keys, indexes, types, defaults, load order and
      contract strings (UUIDs, `clk` / `sec` / `sys`, `LEDHAARETS`) unchanged.
  - **Clock test:** not needed; compiled code identical except the build time.
- **2a.2** (JC6416) — move consumers to their layer's struct, one layer per sub-step:
  `userPreferences.X` → `<view>.X` and one `#include "Preferences/<Layer>.h"` after the last
  existing include; no other change on the line. Order: System, UserContent, Presentation,
  Display, Logic, Data. Commented-out lines that mention a field are replaced in their layer's
  sub-step too, so that at the end of 2a.2 no `userPreferences.<field>` remains outside
  `Preferences/`. Registry members (`allPrefs`, `simplePrefs`, `resetSimplePrefs`,
  `resetTextPrefs`, `printAllValues`) and `dayIndex` stay on `userPreferences`. After the last
  layer, a separate sub-step updates `tools/count_prefs.py` to count access through the structs
  (until then it does not see moved accesses).
- **2a.2.1** (JC6416) — System: `userPreferences.bt` → `systemPrefs.bt`, 6 places:
  `src/States/ConfigState.cpp` (5) and `src/main.cpp` (1), plus `#include "Preferences/SystemPrefs.h"`
  in both files.
  - **Verification** (reference: clean build of `c6882d6`, built before editing; both builds
    clean, with `SOURCE_DATE_EPOCH=1763337600`):
    - `SOURCE_DATE_EPOCH` reaches the compiler: the `__DATE__` / `__TIME__` immediates in
      `getDate` (`src/Screens/VersionScreen.cpp`) are `Nov 17 2025 00:00:00`, the fixed value.
    - `pio run -d JC6416` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,060,912 bytes before and after (delta 0). RAM 61,124 and Flash
      2,054,341 bytes, unchanged.
    - `nm -C --size-sort`: identical.
    - `tools/compare_bins.py`: not `identical`; "Only metadata differs": 31 bytes in `app_desc`
      (ELF SHA-256) and 33 in the trailer. Code and data identical.
    - Cause: the ELF differs only in debug sections (`.debug_info`, `.debug_abbrev`,
      `.debug_line`, `.debug_str`), from the line shift of the new include and the new header's
      type info. After `objcopy --strip-debug` the two ELFs are byte-identical. The image embeds
      the SHA-256 of the full ELF, so any step that adds or moves a source line changes it.
    - `grep`: no `userPreferences.bt` outside `Preferences/`; `systemPrefs.bt` 6 times.
    - `git status`: only the two source files. Nothing under `Preferences/` changed, so keys,
      indexes, types, defaults and load order are unchanged; contract strings untouched.
    - Line endings of the edited files kept as CRLF in the working copy.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.2** (JC6416) — UserContent and Presentation:
  - `userPreferences.textPrefs` → `userContent.textPrefs`, 7 places in
    `src/BLE/TextCommandHandler.cpp`, plus `#include "Preferences/UserContent.h"`.
  - `userPreferences.<field>` → `presentationPrefs.<field>` for `leil`, `dateFormat`,
    `clockFormat`, `timeFormat`, and → `presentationPrefs.layout.<field>` for `middleLine`,
    `upLine`: 50 occurrences on 39 lines in `src/DB/DayInfo.cpp`, `src/DB/Zman.cpp`,
    `src/Logic.cpp`, `src/Screens/RegsScreen.cpp`, `src/States/MainState.cpp`,
    `src/States/MainStateTimeSets.cpp`, `src/States/SetClockState.cpp`, plus
    `#include "Preferences/PresentationPrefs.h"` in each. `safa` and `layout.screen` have no
    consumers in JC6416. No commented-out lines in these two layers.
  - Edits made with the editor tool only.
  - **Verification** (reference: clean build of `05834a2`, built before editing; both builds
    clean, with `SOURCE_DATE_EPOCH=1763337600`):
    - `pio run -d JC6416` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,060,912 bytes before and after (delta 0). RAM 61,124 and Flash
      2,054,341 bytes, unchanged.
    - `nm -C --size-sort`: identical.
    - `objcopy --strip-debug`: the two ELFs are byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256)
      and 33 in the trailer. As expected.
    - `grep`: none of the 9 fields remains as `userPreferences.<field>` outside `Preferences/`;
      `userContent.textPrefs` 7 times, `presentationPrefs.` 50 times (4 of them `.layout.`).
    - `git diff --stat`: 8 files, 54 insertions, 46 deletions (46 replaced lines + 8 includes).
      Nothing under `Preferences/` changed; contract strings untouched.
    - `git ls-files --eol`: all 8 files `w/crlf`, as before.
  - **Recorded:** F17, F18 (documentation only, no code change).
  - **Clock test:** not needed; compiled code identical.
- **2a.2.3** (JC6416) — Display:
  - `userPreferences.<field>` → `displayPrefs.<field>` for `brightness`, `colorUp`, `colorMiddle`,
    `colorBottomT`, `colorBottomV`, `colorYom`, `colorParasha`, `colorIluy`, `clockFont`:
    55 occurrences on 47 lines in `src/Logic.cpp` (17), `src/main.cpp` (2),
    `src/States/ColorState.cpp` (14), `src/States/BrightnessState.cpp` (2),
    `src/States/FontState.cpp` (3), `src/States/MainState.cpp` (1), `src/Screens/RegsScreen.cpp`
    (16), plus `#include "Preferences/DisplayPrefs.h"` in each. All 9 fields have consumers in
    JC6416. No commented-out lines in this layer. `mainScreen.colorUp` etc. are screen members,
    not preferences, and are unchanged.
  - Edits made with the editor tool only.
  - **Verification** (reference: clean build of `935fb04`, built before editing; both builds
    clean, with `SOURCE_DATE_EPOCH=1763337600`):
    - `pio run -d JC6416` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,060,912 bytes before and after (delta 0). RAM 61,124 and Flash
      2,054,341 bytes, unchanged.
    - `nm -C --size-sort`: identical.
    - `objcopy --strip-debug`: the two ELFs are byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256)
      and 33 in the trailer. As expected.
    - `grep`: none of the 9 fields remains as `userPreferences.<field>` outside `Preferences/`;
      `displayPrefs.` 55 times.
    - `git diff --stat`: 7 files, 54 insertions, 47 deletions (47 replaced lines + 7 includes).
      Nothing under `Preferences/` changed; contract strings untouched.
    - `git ls-files --eol`: all 7 files `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.4** (JC6416) — Logic:
  - `userPreferences.<field>` → `logicPrefs.<field>` for the 27 Logic fields (`netzClk`,
    `interval`, `intervalIluy`, `intervalTime`, `intervalInfo`, `dafHayomi`, `yerushalmi`, `yom`,
    `parasha`, `haftara`, `ivri`, `loazi`, `tfila`, `moadim`, `showIsraeli`, `TAZ`, `SOZT`,
    `SOZKS`, `HMM`, `PSZ`, `HAZ`, `ZSZ1`, `ZSZ`, `ZYS`, `ZPS`, `IPO`, `IORT`): 223 occurrences on
    190 lines in `src/States/SetTochenTimeState.cpp` (51), `src/Screens/RegsScreen.cpp` (48),
    `src/States/SetTochenInfoState.cpp` (46), `src/States/MainStateInfoSets.cpp` (41),
    `src/States/MainStateTimeSets.cpp` (22), `src/Logic.cpp` (8), `src/States/SetInputText.cpp`
    (4), `src/DB/DayInfo.cpp` (2), `src/States/MainState.cpp` (1), plus
    `#include "Preferences/LogicPrefs.h"` in each. All 27 fields have consumers in JC6416. No
    commented-out lines in this layer. No line mixes a Logic field with another layer's field;
    `eda`, `hul`, `homa` in `MainStateInfoSets.cpp` / `MainStateTimeSets.cpp` stay on
    `userPreferences` (Data layer).
  - Edits made with the editor tool only (whole-file `replace_all` only in `SetTochenTimeState.cpp`,
    `SetTochenInfoState.cpp` and `SetInputText.cpp`, where every `userPreferences.` access is a
    Logic field; per-field or per-line elsewhere).
  - **Verification** (reference: clean build of `7983099`, built before editing; both builds
    clean, with `SOURCE_DATE_EPOCH=1763337600`):
    - `pio run -d JC6416` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,060,912 bytes before and after (delta 0). RAM 61,124 and Flash
      2,054,341 bytes, unchanged.
    - `nm -C --size-sort`: identical.
    - `objcopy --strip-debug`: the two ELFs are byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256)
      and 32 in the trailer (two ranges; one trailer byte happens to match). As expected.
    - `grep`: none of the 27 fields remains as `userPreferences.<field>` outside `Preferences/`;
      `logicPrefs.` 223 times.
    - `git diff --stat`: 9 files, 199 insertions, 190 deletions (190 replaced lines + 9 includes).
      Nothing under `Preferences/` changed; contract strings untouched.
    - `git ls-files --eol`: all 9 files `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.5** (JC6416) — Data (last layer):
  - `userPreferences.<field>` → `dataPrefs.place.<field>` (`textPlace`, `ofek`, `nz_lat`,
    `nz_long`, `nz_height`, `nz_hul`, `timezone`, `shaonKaiz`, `homa`), `dataPrefs.zmanim.<field>`
    (`shita`, `zriha`, `shkiaa`, `rabenuTam`, `zeetCochavim`, `zmanTalit`, `alotHashahar`,
    `minhaG`, `sozksMga`, `soztMga`, `plagMinha`, `zeetShabat`, `zeetZom`, `nerot`) and
    `dataPrefs.minhagim.<field>` (`eda`, `hul`, `shanim`): 397 occurrences (place 89, zmanim 241,
    minhagim 67) on 344 lines in 15 files: `src/DB/Shita.cpp` (144), `src/States/MinhagState.cpp`
    (48), `src/Screens/RegsScreen.cpp` (42), `src/States/OfekState.cpp` (41), `src/DB/DayInfo.cpp`
    (40), `src/DB/Place.cpp` (19), `src/Logic.cpp` (19), `src/States/EdotState.cpp` (17),
    `src/States/MainStateInfoSets.cpp` (7), `src/DB/Omer.cpp` (6), `src/States/SetClockState.cpp`
    (5), `src/DB/DB.cpp` (3), `src/States/ShitaState.cpp` (3), `src/States/MainStateTimeSets.cpp`
    (2), `src/States/MainState.cpp` (1), plus `#include "Preferences/DataPrefs.h"` in each. All 26
    fields have consumers in JC6416.
  - Commented-out debug lines replaced too, including the label text inside their string
    literals (owner's decision): `src/DB/Place.cpp:127-132` and `src/States/OfekState.cpp:258-259`,
    e.g. `// Serial.print("dataPrefs.place.nz_long: ");`.
  - Edits made with the editor tool only (per-field `replace_all` per file).
  - After this sub-step, the only `userPreferences.` accesses outside `Preferences/` are the
    registry members (`simplePrefs`, `allPrefs` in `src/BLE/CoreService.cpp`; `resetSimplePrefs`,
    `resetTextPrefs` in `src/States/ConfigState.cpp`; `printAllValues`, commented out, in
    `src/main.cpp:63`) and `dayIndex` (`src/States/MainState.cpp:289`, F16), as planned for 2a.2.
  - **Verification** (reference: clean build of `9235817`, built before editing; both builds
    clean, with `SOURCE_DATE_EPOCH=1763337600`):
    - `pio run -d JC6416` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,060,912 bytes before and after (delta 0). RAM 61,124 and Flash
      2,054,341 bytes, unchanged.
    - `nm -C --size-sort`: identical.
    - `objcopy --strip-debug`: the two ELFs are byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256)
      and 33 in the trailer. As expected.
    - `grep`: none of the 26 fields remains as `userPreferences.<field>` outside `Preferences/`,
      comments included; every `dataPrefs.<group>.<field>` uses the group the field belongs to.
    - `git diff --stat`: 15 files, 359 insertions, 344 deletions (344 replaced lines + 15
      includes). Nothing under `Preferences/` changed; contract strings untouched.
    - `git ls-files --eol`: all 15 files `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.6** — `tools/count_prefs.py` counts access through the layer views:
  - `REF` also matches `systemPrefs.`, `userContent.`, `presentationPrefs.` (with or without
    `layout.`), `displayPrefs.`, `logicPrefs.`, `dataPrefs.place|zmanim|minhagim.`; the captured
    name is still the preference name. A leading `\b` was added.
  - The units that define the views (`SystemPrefs`, `UserContent`, `PresentationPrefs`,
    `DisplayPrefs`, `LogicPrefs`, `DataPrefs`, `PrefsViews`) are skipped: they bind, they do not
    use. Write detection and output format unchanged. Docstring updated.
  - `docs/architecture/preferences.md` §1: the counting rule now includes access through the views.
  - No firmware source changed; no build.
  - **Verification** (output has no line numbers: `<pref>: <unit> r<reads>/w<writes>`, so a
    byte comparison is a comparison of the counts; text and `--json` both checked):
    - New tool vs old tool, on trees without views: identical on JC6416 at `e76aaea` and at
      `dcd2cdb`, and on JC4020 and JC6432 at HEAD.
    - New tool on JC6416 at `73cb81c` vs old tool on JC6416 at `e76aaea` (before the views):
      identical. Same consumers, units, reads and writes for every preference.
  - **End of 2a.2 (JC6416):** `grep "userPreferences\s*\."` outside `Preferences/` finds only:
    - `dayIndex` — `src/States/MainState.cpp:289` (write; F16, removal planned).
    - Registry members:
      - `resetSimplePrefs` — `src/States/ConfigState.cpp:81`, `:143`.
      - `resetTextPrefs` — `src/States/ConfigState.cpp:101`, `:142`.
      - `simplePrefs` — `src/BLE/CoreService.cpp:562`, `:704`.
      - `allPrefs` — `src/BLE/CoreService.cpp:643`.
      - `printAllValues` — `src/main.cpp:63`, commented out.
    - A Hebrew comment that ends with the word: `src/BLE/CoreService.cpp:613`
      ("ולא ל-userPreferences."). Not an access.
    - All other preference accesses go through the layer views.
- **2a.2.7** (JC6416) — 2a.2 rule applied to the code that came with production 7.08 (F11):
  - `src/BLE/CoreService.cpp:655-658`: `&userPreferences.<field>` → `&dataPrefs.zmanim.<field>` for
    `zeetCochavim`, `rabenuTam`, `zeetShabat`, `zeetZom` (the `isZeetPref` range check), plus
    `#include "Preferences/DataPrefs.h"` after the last existing include. No other change on the
    lines. The views are references to the same objects (`PrefsViews.cpp:27-36` asserts the
    addresses), so the pointer comparison is unchanged.
  - Edits made with the editor tool only.
  - Before editing, the 7.08 port was checked for new direct accesses (JC6416 at `d01dd0f` vs
    `18e4bf2`, end of 2a.2):
    - `grep "userPreferences\s*\."` outside `Preferences/`: the only additions are the four
      `isZeetPref` lines; the `dayIndex` write is gone. Registry members and the comment unchanged.
    - `tools/count_prefs.py`: two differences only. `dayIndex` is gone, and `CoreService r1/w0`
      is new for the four zeet keys. The tool counts access through the views too, so the
      `CoreService` reads remain after this step (identical output before and after the edit).
  - **Verification** (reference: clean build of `d01dd0f`, built before editing; both builds
    clean, with `SOURCE_DATE_EPOCH=1763337600`):
    - `pio run -d JC6416` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,060,800 bytes before and after (delta 0). RAM 61,100 and Flash
      2,054,229 bytes, unchanged. (7.08 vs 2a.2.5: −112 bytes bin, −24 RAM, −112 Flash.)
    - `nm -C --size-sort`: identical.
    - `objcopy --strip-debug`: the two ELFs are byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256)
      and 33 in the trailer. As expected.
    - `grep`: none of the four fields remains as `userPreferences.<field>` outside `Preferences/`;
      `dataPrefs.zmanim.` 4 times in `CoreService.cpp`.
    - `git diff --stat`: 1 file, 5 insertions, 4 deletions (4 replaced lines + 1 include).
      Nothing under `Preferences/` changed; contract strings untouched.
    - `git ls-files --eol`: `w/crlf`, as before.
  - `CoreService.cpp` was identical in the three models after the 7.08 port; it now differs in
    JC6416 by this step, until 2a is replicated to JC4020 and JC6432.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.8** — `tools/count_deps.py` counts access through the layer views (step (a) before
  regenerating `dependencies.md`):
  - **Cause:** a view global (`inline constexpr DataPrefs dataPrefs{...};`) was not recognized: the
    parser took the brace initializer for a block it does not handle, so `dataPrefs` was unknown
    and the whole chain was dropped. After 2a.2 the consumer edges to `Preferences/UserPreferences`
    shrank (e.g. `DB/Shita` 146 → 2) with no edge in their place.
  - **Rule:** access through a view counts once toward the view unit (e.g. `DB/Shita →
    Preferences/DataPrefs`), with the chain up to the preference as identifier
    (`dataPrefs.zmanim.shita`), so the identifier count is still per preference. It does not
    count toward `Preferences/UserPreferences`, also when a method is called on the preference.
    `userContent.textPrefs` counts as `userContent` (namespace-qualified member types are not
    followed, as for `userPreferences.textPrefs`).
  - **Change:** `VIEW_UNITS` (the six view units); in `handle_block`, a brace-initialized global in
    a view unit is registered as a global of its struct type (not as a const, so the chain is
    followed); in `count_refs`, a chain rooted in a view stops at the first member whose type is
    outside the view units. Output format and options unchanged. Docstring updated.
  - No firmware source changed; no build. The counting rule in `dependencies.md` §1 is updated in
    step (b), together with the regenerated sections.
  - **Verification** (previous version of the tool from `e7f8efb`; scripts in the scratchpad):
    - Only production sync in `c6882d6..HEAD` for JC6416: port 7.08 (`git log --oneline
      c6882d6..HEAD -- JC6416`; the rest are 2a.2 steps). So the only allowed differences are the
      7.08 ones.
    - Trees without views, new vs previous tool, text and `--json`: identical on JC4020 and JC6432
      at `e7f8efb`, and on JC6416 at `e76aaea`.
    - JC6416 at `e7f8efb`, new vs previous tool: 47 edges differ, all of them new edges into a
      view unit (41 from consumers, 6 from `PrefsViews`). Every other edge is identical,
      including the view units' own edges (e.g. `DataPrefs → UserPreferences` 54).
    - JC6416, new tool at `e7f8efb` vs previous tool at `c6882d6` (before 2a.2), consumers only
      (units other than `UserPreferences`, `PrefsViews` and the views), references to
      `UserPreferences` plus the views: 27 consumers; equal for each consumer except
      `BLE/CoreService` 5 → 9 (+4) and `States/MainState` 8 → 7 (−1); 781 → 784 in total. Per
      (consumer, preference), with view identifiers normalized to `userPreferences.<name>`, the
      only differences are `CoreService` `rabenuTam`, `zeetCochavim`, `zeetShabat`, `zeetZom`
      0 → 1 (F11) and `MainState` `dayIndex` 1 → 0 (F16). Both from 7.08, as expected.
    - `PrefsViews` → views: 72 references (`DataPrefs` 26, `LogicPrefs` 27, `DisplayPrefs` 9,
      `PresentationPrefs` 8, `SystemPrefs` 1, `UserContent` 1), one per `static_assert` in
      `PrefsViews.cpp` (72: 71 preference fields + `userContent.textPrefs`). The message strings
      are not counted.
- **2a.2.9** — `docs/architecture/dependencies.md` regenerated on the current JC6416 tree (step (b)):
  - **Base:** `JC6416/src` at `7b60c79` (7.08 + 2a.2; unchanged since), counted with the tool of
    2a.2.8 (`bc7d1b5`). 423 edges, 7,166 references (previous map: 374 / 6,747 at `9c75812`).
  - **Generated blocks** (between `<!-- generated:<name>:begin/end -->` markers, written by a
    scratchpad script with explicit CRLF; one-time approval for this file only, not a change to the
    editing rule): §4 edge table, §9 include list, appendix A.1–A.4. The §4 "mark" column is
    computed from the §2 level table, the two intended edges in `notes.md`, and the two name
    collisions below.
  - **Hand-written parts, kept and updated:** §1 (base; view units; view counting rule from 2a.2.8;
    known tool limitations; spot checks re-run; "updating the document", with the rule moved from
    §11.4 and reworded: regenerate at every production sync and at the end of every sub-stage that
    changes dependencies, no delta section); §2 (views and `PrefsViews` at level 4 with
    `UserPreferences`, owner's decision); §3, §5, §6 (structure kept, numbers from the tool; §5.6
    rewritten with the views and a per-view table); §7 (line references re-checked on the base;
    `ConfigState → Authmanager` = 2); §8 (locations re-checked; view globals, `hardwareModel` and
    `Metadata::HWversion` added; `shitot[]` is `Shita*[10]`); §9 (hand notes under the generated
    list); §10 (re-checked against JC4020 / JC6432 at HEAD; per-model preference table added).
  - **§11 deleted.** §11.1 / §11.2 (new and stronger edges) are covered by the regenerated §4; the
    "version" column is history and stays in git (`e7f8efb`). §11.3 items: §4, §7.1 and §9 parts
    covered by regeneration; the §8 parts (`shitot[10]`, `hardwareModel`, `HWversion`) moved by
    hand into §8. §11.4 moved into §1.
  - **Generator validated** on `9c75812` with the previous tool against the previous document:
    §4 identical in #, from, to, references and mark for all 374 rows; differences only in the
    tie order of the examples (the tool sorts ties alphabetically) and in the identifier count of
    the two edges already noted in §1. A.2 and A.3 identical. A.1 and A.4: the angle-bracket
    include `Prefs → States` is missing (see below); A.4 shows the unit name whenever a topic has
    a single intra target (uniform rule; the previous document did it in some rows only).
  - **Found while regenerating (documented in §1, no code or tool change):**
    - `Preferences/DataPrefs → DB/Place` and `→ DB/Shita` (1 each) are name collisions: the struct
      fields `place` and `zmanim` (`DataPrefs.h:56-57`) match the global `place` and the array
      `zmanim`. Marked "name collision" in §4, excluded from §7.1. A one-line addition to the
      tool's `EXCLUDE` would remove them (separate step, if approved).
    - The tool does not see `#include <...>`. Two such includes are relevant
      (`UserPreferences.cpp:3`, `Bluetooth.cpp:5`); listed by hand in §9.
    - §10, JC4020: `TextCommandHandler → Logic` (2, only `extern Logic bl;`) and `→ States/States.h`
      (3, `numOfNameSets`) exist; the previous map said these edges do not exist. Corrected.
    - §10, JC6432: `MainState` also calls `mainScreen.setScreen` (added).
    - §5.8 referred to "appendix B"; corrected to appendix A, table A.2.
  - **Verification** (scripts in the scratchpad):
    - §4 rows identical to `count_deps.py` output except the mark column (423 rows); totals 423 /
      7,166.
    - §3: every topic edge ≥ 10 in the graph and every edge < 10 in the threshold table equals
      A.1 (28 graph edges, 18 rows). A.2 totals equal the A.1 `States` row.
    - The numbers of §5 and §6 come from a group script, validated on `9c75812`: it reproduces the
      previous document's numbers (one exception kept as is: §6 "dayInfo/DayInfo 270" is the total
      from all of `States`, unchanged).
    - Line references in §7.1, §7.3 and §8 checked by grep on the base.
    - Relative links resolve. `git ls-files --eol`: `w/crlf`, no bare LF or CR.
  - **Per-model preference table (§10)**, the baseline for replicating 2a (references / consumers;
    consumers only):

    | Target | JC6416 (views) | JC4020 (direct) | JC6432 (direct) |
    |---|---|---|---|
    | `DataPrefs` | 393 / 15 | 393 / 15 | 400 / 16 |
    | `LogicPrefs` | 223 / 9 | 254 / 7 | 258 / 10 |
    | `PresentationPrefs` | 50 / 7 | 74 / 8 | 62 / 8 |
    | `DisplayPrefs` | 55 / 7 | 43 / 7 | 55 / 7 |
    | JC6432 extra colors | — | — | 9 / 3 |
    | `SystemPrefs` | 6 / 2 | 6 / 2 | 6 / 2 |
    | `UserContent` | 7 / 1 | in direct | in direct |
    | `UserPreferences` direct | 50 | 50 | 57 |
    | Total | 784 | 820 | 847 |

    Replication progress is logged per step: before, after, and the sum per consumer.
- **2a.2.10** — tools before the replication:
  - **`tools/count_deps.py`:** `EXCLUDE['Preferences/DataPrefs'] = {'place', 'zmanim'}`: the struct
    fields `PlacePrefs place;` / `ZmanimPrefs zmanim;` (`DataPrefs.h:56-57`) are no longer counted
    as references to the global `place` (`DB/Place`) and the array `zmanim` (`DB/Shita`). Same
    mechanism as the existing manual exclusions. Docstring: the "374 edges" validation now names
    the previous map (`dependencies.md` at `e7f8efb`); the exclusion and its validation added.
    - **Regression** (tool at `72b432e` vs new): text and `--json` identical on JC4020 and JC6432
      at `72b432e` and on JC6416 at `e76aaea`. On JC6416 at `72b432e`: 423 → 421 edges,
      7,166 → 7,164 references; the only differences are the two edges gone
      (`DataPrefs → DB/Place` `place` 1, `→ DB/Shita` `zmanim` 1).
  - **`tools/gen_deps_doc.py`** (new): the generator of the marked blocks of `dependencies.md`
    (§4 edges, §9 includes, A.1–A.4), from the scratchpad script of 2a.2.9, without the
    name-collision override (no longer needed). Modes: `print <block>`, `write` (marked blocks only,
    CRLF; refuses a document that is not pure CRLF or lacks a marker), `check` (blocks up to date,
    §4 total line, §3 graph / threshold table and the A.2 total row against A.1; exit code 1 on a
    mismatch), `report` (helper data for the hand-written sections), `selfcheck`. Writes no
    bytecode. JC6416 only (fixed row lists, stops on a missing or new unit). The script for the
    §5 / §6 group numbers stays out of `tools/` (owner's decision).
    - **`selfcheck`:** `git archive 9c75812` into a temporary folder, compared with the document at
      `e7f8efb`: OK. §4: 374 rows, #, from, to, references and mark identical; examples in another
      tie order in 94 rows; identifier count differs only in the two known edges. A.2, A.3
      identical; A.1 only `Prefs → States` `inc`; A.4 only the unit names in parentheses and the
      `UserPreferences` include. These are the allowed differences, encoded in the script.
  - **`CLAUDE.md`:** working rules — exception to "edit only with the editor tools": `gen_deps_doc.py
    write` may rewrite only the marked blocks of `dependencies.md`, with CRLF. Stage line: next is
    replicating 2a.1 to JC4020.
  - **`dependencies.md` regenerated** (`write`, then hand edits with the editor tool; `check` OK,
    421 edges, 7,164 references). Diff against `72b432e`, classified by a scratchpad script:
    - Generated blocks: §4 rows 369–370 (`DataPrefs → DB/Place`, `→ DB/Shita`) removed, rows
      371–423 renumbered (53 rows, `#` column only); A.1 `Prefs → DB` 2 → empty; A.4
      `Preferences/DataPrefs` loses `DB 2`. §9, A.2, A.3 identical.
    - Hand-written, all following from the exclusion: §1 the collision moves from "known tool
      limitations" to "manual exclusions"; §1 totals 421 / 7,164; §1 "updating the document" names
      the generator and drops the collisions from the mark rule; §3 threshold row `Prefs → DB`
      removed; §4 legend "name collision" removed and total line 421 / 7,164; §5.5 "from
      Preferences 2" removed; §5.6 graph edge `DATA → DB` and its note removed; §7.1 "not
      included" note removed; A.1 note on `Prefs → DB` removed.
    - One more hand edit, not in the approved list: §1 base line, "counted with the tool of 2a.2.8
      (`bc7d1b5`)" → "the tool of 2a.2.10", which the exclusion made wrong.
    - `git ls-files --eol`: `w/crlf`, no bare LF or CR.
  - No firmware source changed; no build.
- **2a.1** (JC4020) — per-layer preference views, replicated from JC6416 (first replication step):
  - **Mapping (before editing):** `JC4020/src/Preferences/UserPreferences.h` is byte-identical to
    the JC6416 file at `d01dd0f` (port 7.08; same blob), and so is `UserPreferences.cpp`. No field
    exists in only one model; no shared field differs in name, type, index or default. `textPrefs`
    exists and is used (`TextCommandHandler` r6; F3 does not change this), so `UserContent` is the same.
  - **Files:** `DataPrefs.h`, `LogicPrefs.h`, `PresentationPrefs.h`, `DisplayPrefs.h`,
    `SystemPrefs.h`, `UserContent.h`, `PrefsViews.cpp` under `JC4020/src/Preferences/`,
    byte-identical to the JC6416 files (`cmp`): same form, structs, field names and order as
    2a.1 (JC6416); 72 `static_assert`s (71 fields + `userContent.textPrefs`). Written with the
    editor tool; LF in the working copy, like the JC6416 views (owner's decision; F20).
  - **Not in any struct:** `forceWrite` (central registry).
  - **No consumer changes.** No existing file changed.
  - **Verification rule for replicating 2a.1** (approved; applies to JC6432 too):
    - Binary: `firmware.bin`, RAM and Flash unchanged; `nm -C --size-sort` identical; ELFs
      identical after `objcopy --strip-debug`; `tools/compare_bins.py` reports "identical" or
      "Only metadata differs".
    - `tools/count_prefs.py`: output byte-identical (text and `--json`); it skips the view units.
    - `tools/count_deps.py`: not identical, because the view units are new units. Every edge of
      the base is unchanged (refs, ids, labels); the new edges start only in the view units and
      `PrefsViews`, and each equals the matching edge in JC6416; the consumer sum (consumers →
      `UserPreferences` and the views, `dependencies.md` §10) is unchanged, per consumer.
    - Coverage: every `UserPreferences` field except `forceWrite` and `textInputN` is in exactly
      one struct, the one of its layer in `preferences.md` §4, in BLE index order; `textInputN`
      through `userContent.textPrefs`.
  - **Verification** (reference: clean build of `3c02e13`, built before editing; both builds
    clean, with `SOURCE_DATE_EPOCH=1763337600`):
    - `pio run -d JC4020` (env `esp32dev`) succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,055,536 bytes before and after (delta 0). RAM 61,132 and Flash 2,048,961
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "identical" (same md5). The full ELF is byte-identical too, so the
      ELF SHA-256 in `app_desc` does not change. Cause: `PrefsViews.cpp.o` has no code or data,
      and the linker (`--gc-sections`) drops it entirely, debug sections included (listed only
      under "Discarded input sections" in `firmware.map`); no other file includes the view headers.
    - `count_prefs.py`: identical (text and `--json`).
    - `count_deps.py`: 350 → 363 edges, 6,825 → 7,125 references. No edge removed or changed. The
      13 new edges (300 references) all equal JC6416: `PrefsViews → UserPreferences` 72,
      `→ LogicPrefs` 27, `→ DataPrefs` 26, `→ DisplayPrefs` 9, `→ PresentationPrefs` 8,
      `→ SystemPrefs` 1, `→ UserContent` 1; `→ UserPreferences` from `LogicPrefs` 56, `DataPrefs`
      54, `DisplayPrefs` 20, `PresentationPrefs` 18, `SystemPrefs` 4, `UserContent` 4.
    - Replication progress (`dependencies.md` §10): consumer sum 820 before and after, equal for
      each of the 25 consumers; all accesses still direct (moved in 2a.2).
    - Coverage script against `preferences.md` §4: 71 fields, each exactly once, each in the
      struct of its layer, index order kept; `forceWrite` absent; `UserContent` refers to `textPrefs`.
    - `git status`: only the 7 new files and the two documents. Keys, indexes, types, defaults,
      load order and contract strings unchanged (`UserPreferences.*` untouched).
    - `git ls-files --eol`: new files `w/lf`, like the JC6416 views.
  - `preferences.md` §8: one line on the JC4020 views. `dependencies.md` is regenerated after
    the replication to JC6432.
  - **Clock test:** not needed; the image is byte-identical.
- **2a.2** (JC4020) — replication of 2a.2: same rule and layer order as 2a.2 (JC6416). Sub-steps
  2a.2.1–2a.2.5; there is no 2a.2.6 (the tools already count access through the views), and the
  four `isZeetPref` lines of `CoreService` (2a.2.7 in JC6416) move with Data in 2a.2.5.
  Verification of every sub-step (approved plan): reference = clean build of the previous
  sub-step's tree, candidate = clean build after editing, both with `SOURCE_DATE_EPOCH=1763337600`;
  `nm -C --size-sort` identical; ELFs identical after `objcopy --strip-debug`; `compare_bins.py`
  only `app_desc` (ELF SHA-256) and trailer; `count_prefs.py` byte-identical to the output after
  2a.1 (JC4020); `count_deps.py`: every consumer's sum (`dependencies.md` §10) unchanged, only its
  split moves from `UserPreferences` to the view, all other edges unchanged; occurrence counts as
  in the plan; 0 compiler warnings; edited files keep `w/crlf`. Scripts in the scratchpad.
- **2a.2.1** (JC4020) — System: `userPreferences.bt` → `systemPrefs.bt`, 6 places:
  `src/States/ConfigState.cpp` (5) and `src/main.cpp` (1), plus `#include "Preferences/SystemPrefs.h"`
  after the last existing include in both files. Same as 2a.2.1 (JC6416).
  - Edits made with the editor tool only (per-field `replace_all`).
  - **Verification** (reference: the 2a.1 (JC4020) candidate build, same source tree as `109bbb2`):
    - `pio run -d JC4020` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,055,536 bytes before and after (delta 0). RAM 61,132 and Flash 2,048,961
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256) and
      33 in the trailer.
    - `count_prefs.py`: identical. `count_deps.py`: consumer sum 820 → 820; `ConfigState` 9
      (`SystemPrefs` 5, `UserPreferences` 4), `main` 4 (`SystemPrefs` 1, `UserPreferences` 3);
      all other edges unchanged.
    - `grep`: no `userPreferences.bt` outside `Preferences/`; `systemPrefs.bt` 6 times.
    - `git diff --stat`: 2 files, 8 insertions, 6 deletions (6 replaced lines + 2 includes).
      `git ls-files --eol`: both `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.2** (JC4020) — UserContent and Presentation:
  - `userPreferences.textPrefs` → `userContent.textPrefs`, 7 places in
    `src/BLE/TextCommandHandler.cpp`, plus `#include "Preferences/UserContent.h"`. One of them
    (`:79`) is inside the commented-out TEXT write block (F3); replaced by the 2a.2 rule. JC6416
    has no commented-out line here.
  - `userPreferences.<field>` → `presentationPrefs.<field>` for `leil`, `dateFormat`,
    `clockFormat`, `timeFormat`, and → `presentationPrefs.layout.<field>` for `middleLine`,
    `upLine`: 74 occurrences (27 of them `.layout.`) on 62 lines in 8 files: `src/States/SetClockState.cpp`
    (26), `src/States/SetTochenState.cpp` (17, JC4020 only), `src/Screens/RegsScreen.cpp` (12),
    `src/States/MainState.cpp` (9), `src/Logic.cpp` (4), `src/DB/Zman.cpp` (3), `src/DB/DayInfo.cpp`
    (2), `src/States/MainStateTimeSets.cpp` (1), plus `#include "Preferences/PresentationPrefs.h"`
    in each. `safa` and `layout.screen` have no consumers in JC4020.
  - Differences from 2a.2.2 (JC6416; 50 occurrences, 4 `.layout.`, 7 files): `middleLine` and
    `upLine` are used (`Logic`, `MainState`, `SetTochenState`); `dateFormat` is read twice in
    `MainState` and not in `MainStateTimeSets`; `leil` is also read in `MainStateTimeSets`.
  - Not changed: the string literal in `src/States/MainStateTimeSets.cpp:53`
    (`Serial.println("if(userPreferences.leil==1 && dayInfo.afterShkiaa)");`, live code, owner's
    decision; F21). Only the condition on the line above was replaced (single-line edit, no
    `replace_all` in this file).
  - Edits made with the editor tool only (per-field `replace_all` elsewhere).
  - **Verification** (reference: the 2a.2.1 (JC4020) candidate build, source tree of `70b1b3b`):
    - `pio run -d JC4020` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,055,536 bytes before and after (delta 0). RAM 61,132 and Flash 2,048,961
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256) and
      33 in the trailer.
    - `count_prefs.py`: identical. `count_deps.py`: consumer sum 820 → 820, each consumer's sum
      unchanged. Moved: `TextCommandHandler` → `UserContent` 6 (the commented line is not
      counted); → `PresentationPrefs`: `SetClockState` 26, `SetTochenState` 17, `RegsScreen` 12,
      `MainState` 9, `Logic` 4, `Zman` 3, `DayInfo` 2, `MainStateTimeSets` 1 (74). All other edges
      unchanged.
    - `grep`: none of the 7 fields remains as `userPreferences.<field>` outside `Preferences/`,
      except the string literal above; `userContent.textPrefs` 7, `presentationPrefs.` 74.
    - `git diff --stat`: 9 files, 78 insertions, 69 deletions (69 replaced lines + 9 includes).
      `git ls-files --eol`: all 9 files `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.3** (JC4020) — Display:
  - `userPreferences.<field>` → `displayPrefs.<field>` for `brightness`, `colorUp`, `colorMiddle`,
    `colorBottomT`, `colorBottomV`, `colorYom`, `colorParasha`, `colorIluy`, `clockFont`:
    43 occurrences on 35 lines in `src/Screens/RegsScreen.cpp` (16), `src/Logic.cpp` (11),
    `src/States/ColorState.cpp` (8), `src/States/FontState.cpp` (3), `src/main.cpp` (2),
    `src/States/BrightnessState.cpp` (2), `src/States/MainState.cpp` (1), plus
    `#include "Preferences/DisplayPrefs.h"` in each. Same files as 2a.2.3 (JC6416; 55 occurrences):
    in JC4020 `colorYom`, `colorParasha` and `colorIluy` are read only by `RegsScreen` (not by
    `Logic` or `ColorState`). No commented-out lines in this layer.
  - Edits made with the editor tool only (whole-file `replace_all` in `ColorState.cpp`,
    `FontState.cpp` and `BrightnessState.cpp`, where every `userPreferences.` access is a Display
    field; per-field elsewhere).
  - **Verification** (reference: the 2a.2.2 (JC4020) candidate build, source tree of `52654a8`):
    - `pio run -d JC4020` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,055,536 bytes before and after (delta 0). RAM 61,132 and Flash 2,048,961
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256) and
      33 in the trailer.
    - `count_prefs.py`: identical. `count_deps.py`: consumer sum 820 → 820, each consumer's sum
      unchanged. Moved to `DisplayPrefs`: `RegsScreen` 16, `Logic` 11, `ColorState` 8, `FontState`
      3, `main` 2, `BrightnessState` 2, `MainState` 1 (43); `ColorState`, `FontState` and
      `BrightnessState` no longer reference `UserPreferences`. All other edges unchanged.
    - `grep`: none of the 9 fields remains as `userPreferences.<field>` outside `Preferences/`;
      `displayPrefs.` 43 times.
    - `git diff --stat`: 7 files, 42 insertions, 35 deletions (35 replaced lines + 7 includes).
      `git ls-files --eol`: all 7 files `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.4** (JC4020) — Logic:
  - `userPreferences.<field>` → `logicPrefs.<field>` for the Logic fields used in JC4020: 254
    occurrences on 220 lines in `src/States/SetTochenState.cpp` (120, JC4020 only),
    `src/Screens/RegsScreen.cpp` (48), `src/States/MainStateInfoSets.cpp` (43),
    `src/States/MainStateTimeSets.cpp` (36), `src/Logic.cpp` (4), `src/DB/DayInfo.cpp` (2),
    `src/States/MainState.cpp` (1), plus `#include "Preferences/LogicPrefs.h"` in each. `loazi` has no
    consumer in JC4020; `intervalIluy`, `intervalTime` and `intervalInfo` are read only by `RegsScreen`.
    No commented-out lines in this layer. No line mixes a Logic field with another layer's field;
    `eda`, `hul`, `homa` in `MainStateInfoSets.cpp` / `MainStateTimeSets.cpp` stay on
    `userPreferences` (Data layer, next sub-step).
  - Differences from 2a.2.4 (JC6416; 223 occurrences, 9 files): `SetTochenState` replaces
    `SetTochenInfoState`, `SetTochenTimeState` and `SetInputText`; `interval` is used instead of the
    three `interval*`; `yom`, `parasha`, `ZSZ`, `ZYS`, `ZPS` and `IPO` are used
    (`MainStateInfoSets`, `MainStateTimeSets`); `Logic.cpp` reads 4 (JC6416: 8).
  - Edits made with the editor tool only: whole-file `replace_all` in `SetTochenState.cpp`, where
    after 2a.2.2 every `userPreferences.` access is a Logic field; per-field `replace_all` elsewhere
    (`interval*` before `interval`, `ZSZ1` before `ZSZ`). The string literal in
    `MainStateTimeSets.cpp` (now `:54`) is untouched (F21).
  - **`SetTochenState.cpp` check** (approved addition): before the edit, 120 `userPreferences.`
    accesses, all of them one of 23 fields that are all Logic in `preferences.md` §4; after the edit,
    120 `logicPrefs.` and 0 `userPreferences.`. The parameter name `userPreferencesZman` (no dot) is
    not affected.
  - **Verification** (reference: the 2a.2.3 (JC4020) candidate build, source tree of `b7498c6`):
    - `pio run -d JC4020` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,055,536 bytes before and after (delta 0). RAM 61,132 and Flash 2,048,961
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256) and
      33 in the trailer.
    - `count_prefs.py`: identical. `count_deps.py`: consumer sum 820 → 820, each consumer's sum
      unchanged. Moved to `LogicPrefs`: `SetTochenState` 120, `RegsScreen` 48, `MainStateInfoSets`
      43, `MainStateTimeSets` 36, `Logic` 4, `DayInfo` 2, `MainState` 1 (254). All other edges
      unchanged.
    - `grep`: no Logic field remains as `userPreferences.<field>` outside `Preferences/`;
      `logicPrefs.` 254 times.
    - `git diff --stat`: 7 files, 227 insertions, 220 deletions (220 replaced lines + 7 includes).
      `git ls-files --eol`: all 7 files `w/crlf`, as before.
  - **Recorded:** F21 (documentation only, no code change).
  - **Clock test:** not needed; compiled code identical.
- **2a.2.5** (JC4020) — Data (last layer; includes the 2a.2.7 (JC6416) `CoreService` lines):
  - `userPreferences.<field>` → `dataPrefs.place.<field>` (`textPlace`, `ofek`, `nz_lat`,
    `nz_long`, `nz_height`, `nz_hul`, `timezone`, `shaonKaiz`, `homa`), `dataPrefs.zmanim.<field>`
    (`shita`, `zriha`, `shkiaa`, `rabenuTam`, `zeetCochavim`, `zmanTalit`, `alotHashahar`,
    `minhaG`, `sozksMga`, `soztMga`, `plagMinha`, `zeetShabat`, `zeetZom`, `nerot`) and
    `dataPrefs.minhagim.<field>` (`eda`, `hul`, `shanim`): 401 occurrences (place 89, zmanim 245,
    minhagim 67) on 348 lines in 16 files: `src/DB/Shita.cpp` (144), `src/States/MinhagState.cpp`
    (48), `src/Screens/RegsScreen.cpp` (42), `src/States/OfekState.cpp` (41), `src/DB/DayInfo.cpp`
    (40), `src/DB/Place.cpp` (19), `src/Logic.cpp` (19), `src/States/EdotState.cpp` (17),
    `src/States/MainStateInfoSets.cpp` (7), `src/DB/Omer.cpp` (6), `src/States/SetClockState.cpp`
    (5), `src/BLE/CoreService.cpp` (4, the `isZeetPref` range check), `src/DB/DB.cpp` (3),
    `src/States/ShitaState.cpp` (3), `src/States/MainStateTimeSets.cpp` (2), `src/States/MainState.cpp`
    (1), plus `#include "Preferences/DataPrefs.h"` after the last existing include in each.
  - Same files and the same count per file as 2a.2.5 + 2a.2.7 (JC6416) (397 + 4). The views are
    references to the same objects (`PrefsViews.cpp` asserts the addresses), so the pointer
    comparison in `isZeetPref` is unchanged.
  - Commented-out debug lines replaced too, including the label text inside their string literals
    (owner's decision in 2a.2.5 (JC6416)): `src/DB/Place.cpp:127-132` and
    `src/States/OfekState.cpp:259-260`.
  - Edits made with the editor tool only. Files whose remaining `userPreferences.` accesses are all
    Data fields: whole-file `replace_all` into the file's main group, then per-field `replace_all`
    to move the fields of the other groups (`DB.cpp`, `Omer.cpp`, `ShitaState.cpp`,
    `SetClockState.cpp`: one group, no correction; `DayInfo.cpp`, `Place.cpp`, `Shita.cpp`,
    `Logic.cpp`, `RegsScreen.cpp`, `EdotState.cpp`, `MinhagState.cpp`, `OfekState.cpp`: with
    corrections). Per-field `replace_all` in `CoreService.cpp` (registry members and a comment),
    `MainStateTimeSets.cpp` (F21 string), `MainStateInfoSets.cpp` and `MainState.cpp`.
  - **Verification** (reference: the 2a.2.4 (JC4020) candidate build, source tree of `1cc19bf`):
    - `pio run -d JC4020` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,055,536 bytes before and after (delta 0). RAM 61,132 and Flash 2,048,961
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256) and
      33 in the trailer.
    - `count_prefs.py`: identical. `count_deps.py`: consumer sum 820 → 820, each consumer's sum
      unchanged; 393 references moved to `DataPrefs` (the 8 in commented-out lines are not
      counted). All other edges unchanged.
    - `grep`: none of the 26 fields remains as `userPreferences.<field>` outside `Preferences/`,
      comments included; every `dataPrefs.<group>.<field>` uses the group the field belongs to
      (script check).
    - `git diff --stat`: 16 files, 364 insertions, 348 deletions (348 replaced lines + 16
      includes). `git ls-files --eol`: all 16 files `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
  - **End of 2a.2 (JC4020):** `grep "userPreferences\s*\."` outside `Preferences/` finds only:
    - Registry members:
      - `resetSimplePrefs` — `src/States/ConfigState.cpp:81`, `:143`.
      - `resetTextPrefs` — `src/States/ConfigState.cpp:101`, `:142`.
      - `simplePrefs` — `src/BLE/CoreService.cpp:563`, `:710`.
      - `allPrefs` — `src/BLE/CoreService.cpp:644`.
      - `printAllValues` — `src/main.cpp:63`, commented out.
    - Not accesses:
      - A Hebrew comment that ends with the word: `src/BLE/CoreService.cpp:614`.
      - The debug string `src/States/MainStateTimeSets.cpp:55` (F21; documented exception).
    - Same list as at the end of 2a.2 (JC6416), plus the F21 string; `dayIndex` was removed in 7.08.
    - **Replication progress** (`dependencies.md` §10, consumers only): 820 references before 2a.2
      and after it, equal for each of the 25 consumers. By target after 2a.2: `DataPrefs` 393,
      `LogicPrefs` 254, `PresentationPrefs` 74, `DisplayPrefs` 43, `SystemPrefs` 6, `UserContent`
      6, `UserPreferences` direct 44 (registry members, `extern UserPreferences userPreferences;`
      declarations, `UserPref` types in `TextCommandHandler`, `setupPreferences`). The §10 baseline
      for JC4020 was Data 393, Logic 254, Presentation 74, Display 43, System 6, `UserPreferences`
      direct 50; the 6 `textPrefs` references of `TextCommandHandler` moved from the direct row to
      `UserContent`.
  - `CLAUDE.md`: stage line — 2a.1–2a.2 done in JC6416 and JC4020; next JC6432, after deciding
    the classification of `colorIvri`, `colorLoazi` and `colorParashaV`.
- **2a.1** (JC6432) — per-layer preference views, replicated from JC6416:
  - **Mapping (before editing):** `JC6432/src/Preferences/UserPreferences.cpp` is identical to
    JC6416. `UserPreferences.h` differs only as documented (`preferences.md` §8, F2, F9): three
    fields only in JC6432, `colorIvri` (72, default 6), `colorLoazi` (73, 1), `colorParashaV` (74, 6),
    all U8, read by `Logic` (→ `mainScreen.colorX` → `Text` color in `MainScreen`) and edited by
    `ColorState`, colors only; `screen` 75 (default 2) and `bt` 76; defaults `colorYom` 1,
    `colorParasha` 1, `leil` 1. No name or type difference. `textPrefs` exists and is used
    (`TextCommandHandler`, 7, no commented-out line), so `UserContent` is the same.
  - **Classification (owner's decision):** the three colors in `DisplayPrefs`, in BLE index order
    like every field, so they come after `clockFont` at the end of the struct; `screen` in
    `presentationPrefs.layout`.
  - **Files:** `DataPrefs.h`, `LogicPrefs.h`, `PresentationPrefs.h`, `SystemPrefs.h`,
    `UserContent.h` byte-identical to JC6416 (`cmp`). `DisplayPrefs.h`: JC6416 plus 3 fields and 3
    initializers at the end. `PrefsViews.cpp`: JC6416 plus 3 `static_assert`s after `clockFont`
    (75 in total: 74 fields + `userContent.textPrefs`). LF in the working copy, like the other views
    (F20). No existing file changed; no consumer changes.
  - **Verification** (2a.1 replication rule, with the exact expectations for the three colors
    approved before the step; reference: clean build of `39840bf`, built before editing; both
    builds clean, with `SOURCE_DATE_EPOCH=1763337600`):
    - `pio run -d JC6432` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,072,400 bytes before and after (delta 0). RAM 61,924 and Flash 2,065,825
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical. The full ELF is
      byte-identical too; `tools/compare_bins.py`: "identical" (`PrefsViews.cpp.o` is discarded by
      `--gc-sections`, as in JC4020).
    - `count_prefs.py`: identical (text and `--json`).
    - `count_deps.py`: 395 → 408 edges, 7,579 → 7,891 references. No base edge removed or changed.
      13 new edges, all from view units: `PrefsViews → UserPreferences` 75, `PrefsViews →
      DisplayPrefs` 12 and `DisplayPrefs → UserPreferences` 26, exactly as expected (JC6416: 72, 9,
      20; +3 fields); the other 10 equal JC6416. Consumer sum 847 → 847, equal for each of the 29
      consumers.
    - Coverage script (layers from `preferences.md` §4, the three colors from §8; indexes from
      JC6432's `UserPreferences.h`): 74 fields, each exactly once, each in the struct of its layer,
      index order kept in every struct (`DisplayPrefs` ends with 72, 73, 74; `layout.screen` 75;
      `bt` 76); `forceWrite` absent; `UserContent` refers to `textPrefs`.
    - `git status`: only the 7 new files and the documents. Keys, indexes, types, defaults, load
      order and contract strings unchanged (`UserPreferences.*` untouched).
  - **Found while mapping (no change):** `dependencies.md` §10 gives the three JC6432 colors as
    "9 / 3" (references / consumers). The 9 references are right, but only 2 consumers reference
    them (`Logic` 3, `ColorState` 6). To be corrected when `dependencies.md` is regenerated.
  - `preferences.md` §8 JC6432: one line on the views. `notes.md` (main-screen layout direction):
    `Screens/MainScreen.cpp:91` reads `dateFormat` from Presentation, a cross-layer coupling for the
    layer-isolation stage; not changed in 2a.
  - **Clock test:** not needed; the image is byte-identical.
- **2a.2** (JC6432) — replication of 2a.2, same rule, layer order and verification as 2a.2 (JC4020)
  (sub-steps 2a.2.1–2a.2.5; the `CoreService` `isZeetPref` lines move with Data). Expected
  `TextCommandHandler → UserContent`: 7 (no commented-out `textPrefs` line in JC6432). The three
  JC6432 colors move with Display, `screen` with Presentation (`layout`).
- **2a.2.1** (JC6432) — System: `userPreferences.bt` → `systemPrefs.bt`, 6 places:
  `src/States/ConfigState.cpp` (5) and `src/main.cpp` (1), plus `#include "Preferences/SystemPrefs.h"`
  after the last existing include in both files. Same as 2a.2.1 (JC6416).
  - Edits made with the editor tool only (per-field `replace_all`).
  - **Verification** (reference: the 2a.1 (JC6432) candidate build, source tree of `2dcc4e5`):
    - `pio run -d JC6432` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,072,400 bytes before and after (delta 0). RAM 61,924 and Flash 2,065,825
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 31 bytes in `app_desc` (ELF SHA-256; one
      byte happens to match) and 33 in the trailer.
    - `count_prefs.py`: identical. `count_deps.py`: consumer sum 847 → 847; `ConfigState` 9
      (`SystemPrefs` 5, `UserPreferences` 4), `main` 4 (`SystemPrefs` 1, `UserPreferences` 3);
      all other edges unchanged.
    - `grep`: no `userPreferences.bt` outside `Preferences/`; `systemPrefs.bt` 6 times.
    - `git diff --stat`: 2 files, 8 insertions, 6 deletions (6 replaced lines + 2 includes).
      `git ls-files --eol`: both `w/crlf`, as before.
  - F20: "Models" line updated (JC6432 has views since 2a.1).
  - **Clock test:** not needed; compiled code identical.
- **2a.2.2** (JC6432) — UserContent and Presentation:
  - `userPreferences.textPrefs` → `userContent.textPrefs`, 7 places in
    `src/BLE/TextCommandHandler.cpp`, plus `#include "Preferences/UserContent.h"`. Same as JC6416.
  - `userPreferences.<field>` → `presentationPrefs.<field>` for `leil`, `dateFormat`,
    `clockFormat`, `timeFormat`, and → `presentationPrefs.layout.<field>` for `middleLine`,
    `upLine`, `screen`: 62 occurrences (14 of them `.layout.`) on 50 lines in 8 files:
    `src/States/SetClockState.cpp` (27), `src/States/MainState.cpp` (13), `src/Screens/RegsScreen.cpp`
    (12), `src/Logic.cpp` (3), `src/DB/Zman.cpp` (3), `src/DB/DayInfo.cpp` (2),
    `src/Screens/MainScreen.cpp` (1), `src/States/FontState.cpp` (1), plus
    `#include "Preferences/PresentationPrefs.h"` in each. `safa` has no consumer.
  - Differences from 2a.2.2 (JC6416; 50 occurrences, 4 `.layout.`, 7 files): `layout.screen` is used
    (10: `MainState` 7, two of them writes on up/down in the main screen; `Logic`, `FontState`,
    `SetClockState` 1 each); `Screens/MainScreen.cpp:91` reads `dateFormat` (display layer reading
    a preference, `notes.md`); `MainState` reads `dateFormat` 3 times and `MainStateTimeSets` not
    at all. No commented-out lines in these two layers.
  - Edits made with the editor tool only (per-field `replace_all`).
  - **Verification** (reference: the 2a.2.1 (JC6432) candidate build, source tree of `fe1a932`):
    - `pio run -d JC6432` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,072,400 bytes before and after (delta 0). RAM 61,924 and Flash 2,065,825
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256) and
      33 in the trailer.
    - `count_prefs.py`: identical. `count_deps.py`: consumer sum 847 → 847, each consumer's sum
      unchanged. Moved: `TextCommandHandler` → `UserContent` 7; → `PresentationPrefs`:
      `SetClockState` 27, `MainState` 13, `RegsScreen` 12, `Logic` 3, `Zman` 3, `DayInfo` 2,
      `MainScreen` 1, `FontState` 1 (62). All other edges unchanged.
    - `grep`: none of the 8 fields remains as `userPreferences.<field>` outside `Preferences/`;
      `userContent.textPrefs` 7, `presentationPrefs.` 62.
    - `git diff --stat`: 9 files, 66 insertions, 57 deletions (57 replaced lines + 9 includes).
      `git ls-files --eol`: all 9 files `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.3** (JC6432) — Display:
  - `userPreferences.<field>` → `displayPrefs.<field>` for `brightness`, `colorUp`, `colorMiddle`,
    `colorBottomT`, `colorBottomV`, `colorYom`, `colorParasha`, `colorIluy`, `clockFont` and the
    JC6432 colors `colorIvri`, `colorLoazi`, `colorParashaV`: 64 occurrences on 56 lines in
    `src/Logic.cpp` (20), `src/States/ColorState.cpp` (20), `src/Screens/RegsScreen.cpp` (16),
    `src/States/FontState.cpp` (3), `src/main.cpp` (2), `src/States/BrightnessState.cpp` (2),
    `src/States/MainState.cpp` (1), plus `#include "Preferences/DisplayPrefs.h"` in each. Same
    files as 2a.2.3 (JC6416; 55 occurrences); the three JC6432 colors add 9 (`Logic` 3,
    `ColorState` 6). No commented-out lines in this layer.
  - Edits made with the editor tool only: whole-file `replace_all` in `ColorState.cpp`,
    `FontState.cpp` and `BrightnessState.cpp` (every remaining `userPreferences.` access is a Display
    field); per-field elsewhere, `colorParashaV` before `colorParasha` (prefix).
  - **Verification** (reference: the 2a.2.2 (JC6432) candidate build, source tree of `abda574`):
    - `pio run -d JC6432` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,072,400 bytes before and after (delta 0). RAM 61,924 and Flash 2,065,825
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256) and
      32 in the trailer (two ranges; one byte happens to match).
    - `count_prefs.py`: identical. `count_deps.py`: consumer sum 847 → 847, each consumer's sum
      unchanged. Moved to `DisplayPrefs`: `Logic` 20, `ColorState` 20, `RegsScreen` 16, `FontState`
      3, `main` 2, `BrightnessState` 2, `MainState` 1 (64); `ColorState` and `BrightnessState` no
      longer reference `UserPreferences`. All other edges unchanged.
    - `grep`: none of the 12 fields remains as `userPreferences.<field>` outside `Preferences/`;
      `displayPrefs.` 64 times; `displayPrefs.colorParashaV` 3 (`Logic` 1, `ColorState` 2).
    - `git diff --stat`: 7 files, 63 insertions, 56 deletions (56 replaced lines + 7 includes).
      `git ls-files --eol`: all 7 files `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.4** (JC6432) — Logic:
  - `userPreferences.<field>` → `logicPrefs.<field>` for the 27 Logic fields: 259 occurrences on
    226 lines in `src/States/SetTochenTimeState.cpp` (52), `src/Screens/RegsScreen.cpp` (48),
    `src/States/SetTochenInfoState.cpp` (46), `src/States/MainStateInfoSets2.cpp` (41),
    `src/States/MainStateInfoSets1.cpp` (36), `src/States/MainStateTimeSets.cpp` (21),
    `src/Logic.cpp` (8), `src/States/SetInputText.cpp` (4), `src/DB/DayInfo.cpp` (2),
    `src/States/MainState.cpp` (1), plus `#include "Preferences/LogicPrefs.h"` in each.
    No line mixes a Logic field with another layer's field; `eda`, `hul`, `homa` in
    `MainStateInfoSets1/2.cpp` / `MainStateTimeSets.cpp` stay on `userPreferences` (Data, next
    sub-step).
  - Differences from 2a.2.4 (JC6416; 223 occurrences, 9 files): `MainStateInfoSets` is split into
    `…1.cpp` and `…2.cpp` (77 together, JC6416 41); `loazi` is not read in `MainStateTimeSets`
    (21, JC6416 22); `SetTochenTimeState` reads `intervalTime` once more (52, JC6416 51).
  - One commented-out line, replaced by the 2a.2 rule: `src/States/MainStateInfoSets2.cpp:240`
    (`:239` before the include), `// if(!((dayInfo.anenu||dayInfo.yaaleVeyavo) && logicPrefs.tfila==1)) …`.
    JC6416 has no commented-out line in this layer.
  - Edits made with the editor tool only: whole-file `replace_all` in `SetTochenTimeState.cpp`,
    `SetTochenInfoState.cpp` and `SetInputText.cpp` (every `userPreferences.` access is a Logic
    field; the parameter `userPreferencesZman` has no dot and is not affected); per-field
    elsewhere (`interval*` before `interval`, `ZSZ1` before `ZSZ`).
  - **Verification** (reference: the 2a.2.3 (JC6432) candidate build, source tree of `17a1b2a`):
    - `pio run -d JC6432` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,072,400 bytes before and after (delta 0). RAM 61,924 and Flash 2,065,825
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256) and
      33 in the trailer.
    - `count_prefs.py`: identical. `count_deps.py`: consumer sum 847 → 847, each consumer's sum
      unchanged. Moved to `LogicPrefs`: `SetTochenTimeState` 52, `RegsScreen` 48,
      `SetTochenInfoState` 46, `MainStateInfoSets2` 40 (the commented line is not counted),
      `MainStateInfoSets1` 36, `MainStateTimeSets` 21, `Logic` 8, `SetInputText` 4, `DayInfo` 2,
      `MainState` 1 (258). All other edges unchanged.
    - `grep`: no Logic field remains as `userPreferences.<field>` outside `Preferences/`, comments
      included; `logicPrefs.` 259 times.
    - `git diff --stat`: 10 files, 236 insertions, 226 deletions (226 replaced lines + 10
      includes). `git ls-files --eol`: all 10 files `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
- **2a.2.5** (JC6432) — Data (last layer; includes the `CoreService` `isZeetPref` lines):
  - `userPreferences.<field>` → `dataPrefs.place.<field>`, `dataPrefs.zmanim.<field>` and
    `dataPrefs.minhagim.<field>` for the 26 Data fields: 408 occurrences (place 91, zmanim 245,
    minhagim 72) on 352 lines in 17 files: `src/DB/Shita.cpp` (144), `src/States/MinhagState.cpp`
    (48), `src/Screens/RegsScreen.cpp` (42), `src/States/OfekState.cpp` (41), `src/DB/DayInfo.cpp`
    (40), `src/Logic.cpp` (19), `src/DB/Place.cpp` (19), `src/States/EdotState.cpp` (17),
    `src/States/MainStateInfoSets1.cpp` (7), `src/States/MainStateInfoSets2.cpp` (7),
    `src/DB/Omer.cpp` (6), `src/States/SetClockState.cpp` (5), `src/BLE/CoreService.cpp` (4),
    `src/DB/DB.cpp` (3), `src/States/ShitaState.cpp` (3), `src/States/MainStateTimeSets.cpp` (2),
    `src/States/MainState.cpp` (1), plus `#include "Preferences/DataPrefs.h"` after the last
    existing include in each.
  - Same files and per-file counts as 2a.2.5 + 2a.2.7 (JC6416), except the `MainStateInfoSets`
    split (7 + 7; JC6416 7). Commented-out debug lines replaced, label text included, as in JC6416:
    `src/DB/Place.cpp:127-132` and `src/States/OfekState.cpp:260-261`.
  - Edits made with the editor tool only, as in 2a.2.5 (JC4020): whole-file `replace_all` into the
    file's main group, then per-field `replace_all` for the fields of the other groups, in files
    whose remaining accesses are all Data (`DB.cpp`, `Omer.cpp`, `ShitaState.cpp`,
    `SetClockState.cpp`, `MainStateTimeSets.cpp`: one group; `DayInfo.cpp`, `Place.cpp`,
    `Shita.cpp`, `Logic.cpp`, `RegsScreen.cpp`, `EdotState.cpp`, `MinhagState.cpp`,
    `OfekState.cpp`, `MainStateInfoSets1/2.cpp`: with corrections); per-field in `CoreService.cpp`
    (registry members and a comment) and `MainState.cpp`.
  - **Verification** (reference: the 2a.2.4 (JC6432) candidate build, source tree of `bb40ec0`):
    - `pio run -d JC6432` succeeds; 0 compiler warnings before and after.
    - `firmware.bin` 2,072,400 bytes before and after (delta 0). RAM 61,924 and Flash 2,065,825
      bytes, unchanged.
    - `nm -C --size-sort`: identical. `objcopy --strip-debug`: byte-identical.
    - `tools/compare_bins.py`: "Only metadata differs" — 32 bytes in `app_desc` (ELF SHA-256) and
      33 in the trailer.
    - `count_prefs.py`: identical. `count_deps.py`: consumer sum 847 → 847, each consumer's sum
      unchanged; 400 references moved to `DataPrefs` (the 8 in commented-out lines are not
      counted). All other edges unchanged.
    - `grep`: none of the 26 fields remains as `userPreferences.<field>` outside `Preferences/`,
      comments included; every `dataPrefs.<group>.<field>` uses the group the field belongs to
      (script check).
    - `git diff --stat`: 17 files, 369 insertions, 352 deletions (352 replaced lines + 17
      includes). `git ls-files --eol`: all 17 files `w/crlf`, as before.
  - **Clock test:** not needed; compiled code identical.
  - **End of 2a.2 (JC6432):** `grep "userPreferences\s*\."` outside `Preferences/` finds only:
    - Registry members:
      - `resetSimplePrefs` — `src/States/ConfigState.cpp:81`, `:143`.
      - `resetTextPrefs` — `src/States/ConfigState.cpp:101`, `:142`.
      - `simplePrefs` — `src/BLE/CoreService.cpp:563`, `:710`.
      - `allPrefs` — `src/BLE/CoreService.cpp:644`.
      - `printAllValues` — `src/main.cpp:63`, commented out.
    - A Hebrew comment that ends with the word: `src/BLE/CoreService.cpp:614`. Not an access.
    - Same list as at the end of 2a.2 (JC6416).
    - **Replication progress** (`dependencies.md` §10, consumers only): 847 references before 2a.2
      and after it, equal for each of the 29 consumers. By target after 2a.2: `DataPrefs` 400,
      `LogicPrefs` 258, `DisplayPrefs` 64 (the §10 rows `DisplayPrefs` 55 + JC6432 colors 9),
      `PresentationPrefs` 62, `UserContent` 7, `SystemPrefs` 6, `UserPreferences` direct 50
      (§10: 57; the 7 `textPrefs` references of `TextCommandHandler` moved to `UserContent`).
  - **End of 2a.1–2a.2:** all three models access preferences through the layer views; only the
    registry members remain on `userPreferences`.
  - `CLAUDE.md`: stage line — 2a.1–2a.2 done in all three models; next: regenerate
    `dependencies.md`, then 2a.3.
- **docs: `dependencies.md` regenerated after 2a.2 in all models** (rule in its §1):
  - `JC6416/src` unchanged since `7b60c79` (`git diff --stat` empty), so §2–§9 and the generated
    blocks stay as they are: `gen_deps_doc.py check` OK (421 edges, 7,164 references).
  - §1: base line notes the regeneration at `ae29f42`.
  - §10 re-checked against JC4020 and JC6432 at `ae29f42`: the model notes still hold (missing /
    extra units, the JC4020 `TextCommandHandler` edges 2 and 3, edges 2–4 of §7.1 absent in
    JC4020); added `Screens/MainScreen → Preferences/PresentationPrefs` 1 in JC6432. The table
    "before the replication of 2a" replaced by "after 2a.1–2a.2", from `count_deps.py`.
  - **Checks:** consumer sums JC6416 784, JC4020 820, JC6432 847, unchanged. Direct access to
    `UserPreferences` in every model only from registry members, `extern` declarations, the
    `UserPref` / `UserPreferences` types and `setupPreferences` (script over the edge labels). The
    §10 discrepancy is gone: the JC6432 colors are inside `DisplayPrefs`, 9 references from 2
    consumers. A second run of `count_deps.py`, `count_prefs.py` (all three models) and
    `gen_deps_doc.py print` gives identical output. `git ls-files --eol`: `w/crlf`, no bare LF
    or CR.
  - Not changed: `notes.md` cites `MainScreen.cpp:91` (correct at 2a.1 (JC6432)); the line is
    `:92` since the include of 2a.2.2.
  - `CLAUDE.md`: stage line — next is 2a.3, planned with the owner before any execution.
- **2a.3 — plan** (decided with the owner): each layer owns its global object in its own file
  (`DataPrefs dataPrefs;` in `DataPrefs.cpp`, etc.); `UserPreferences` keeps only pointers, the
  lists, load, reset and the `clk` namespace. The definitions (key, type, index, default) move with
  the objects as they are; a table in flash is a separate step (2a.4). The `CoreService` index
  checks and actions (`== 4`, `== 6`, the zeet keys) do not change until the actions mechanism. One
  table for all three models (same preferences and indexes, as in JC6432); defaults stay per model.
  The image changes from 2a.3.3 on, so the reference is a contract tool on the PC, and in the end a
  test on a clock.
- **2a.3.0** (all models) — preference contract tool, `tools/prefs_contract.py`:
  - **What it does:** compiles the real registry code of a model on the PC, against minimal host
    stubs (`tools/prefs_contract/stub/`: `String`, `Serial`, `Preferences`, an empty
    `States/States.h`), runs `setupPreferences()` and prints what was built: every entry of
    `simplePrefs`, `textPrefs` and `allPrefs` in list order (key, type tag and code, index,
    default, C++ type, namespace), every `Preferences` call made during the load (`[nvs-load]`:
    namespace, function, key, default passed), and every line printed to Serial meanwhile
    (`[serial]`). The firmware sources are only read.
  - **Compiler:** MSVC (VS 2022 Community, cl 14.44, found with `vswhere` / `vcvars64.bat`); g++
    if it is on PATH or with `--cxx g++`. There is no g++ on the PC (owner's decision: MSVC).
  - **Source file rule:** `<src>/Preferences/*.cpp` except `PrefsViews.cpp` (compile-time checks
    only), plus `tools/prefs_contract/main.cpp`. **To maintain:** when the preference files move
    (layer folders, or the per-layer owner files of 2a.3.3), `source_files()` must be updated so
    that every file that defines a preference object or the registry is compiled. Also in the
    tool's docstring.
  - **NVS name limit:** the tool fails if any key or namespace name, in the lists or in the NVS
    log, is longer than 15 characters (`NVS_KEY_NAME_MAX_SIZE` 16 with the terminator).
  - **Baselines:** `docs/contracts/prefs/JC6416.txt`, `JC4020.txt`, `JC6432.txt` (LF), written
    only by `prefs_contract.py write`. `check` compares, prints a unified diff and exits 1 on any
    difference.
  - **Verification:**
    - Counts: JC6416 and JC4020 `simplePrefs` 72, `textPrefs` 50, `allPrefs` 122, `nvs-load` 123
      (`begin` + 122 gets); JC6432 75 / 50 / 125 / 126. `[serial] 0` in all three. JC6416 and
      JC4020 outputs identical except the model name.
    - Script against the documents: key, index, type and default of every `simplePrefs` entry
      equal `docs/contracts/ble.md` §8 (main table, the † defaults and the 72–76 table) for all
      three models, and `preferences.md` §4 for JC6416: 0 differences. All 50 texts: `PT_STR`,
      index 0, default `""`, `clk`.
    - Sensitivity (scratch copies of `JC6416/src/Preferences`, one change each): `eda` default
      1 → 2 changes exactly its `simplePrefs`, `allPrefs` and `nvs-load` lines; `ofek` index
      6 → 16 changes exactly its `simplePrefs` and `allPrefs` lines; swapping the `push_back` of
      `eda` and `ofek` swaps exactly those lines in the three sections. A 16-character key fails
      the tool (exit 2) in all three sections.
    - Second run byte-identical for every model. `check` passes after `write`; with one baseline
      value changed by hand it reports the line and exits 1 (restored, identical to the first run).
    - The stub's `PreferenceType` matches
      `framework-arduinoespressif32/libraries/Preferences/src/Preferences.h:19-21` (2.0.17), same
      enumerators in the same order.
    - `git status`: only the new tool files and baselines, and the rule in `CLAUDE.md`. No firmware
      file changed, so no build is needed.
  - `CLAUDE.md`: second exception to the editor-tools rule (`prefs_contract.py write`, baselines
    only).
  - Follow-up commit: `check` reads a CRLF baseline as LF (`core.autocrlf=true` makes the
    baselines CRLF in the working copy after a checkout). Tested on a CRLF copy of `JC6432.txt`.
- **2a.3.1** (all models) — unused registry functions removed from
  `src/Preferences/UserPreferences.h`:
  - `saveAll`, `resetAll` (between `loadAll` and `resetSimplePrefs`), and `printAll`,
    `setValueByKey`, `getValueByKey`, `getPref` (after `resetTextPrefs`, up to the end of the
    class): 93 lines deleted per model, nothing else. `grep` in `src/`: none of them is called
    (`setValueByKey` called `p->set`, which does not exist; the template was never instantiated).
    `main.cpp:63` keeps the commented-out `printAllValues` (another name, never existed).
  - Not touched (owner's decision): `UserPrefBase` / `UserPref`, including `isModified()` and
    `print()` (`UserPreferences` itself has neither), the includes, and the remaining comments.
    Remaining registry functions: `init`, `loadAll`, `resetSimplePrefs`, `resetTextPrefs`.
  - **Since Sync 5:** `printAll` is back (production 7.09 keeps it for debug). Documented
    deviation from this step.
  - **Verification** (reference: clean builds of `bd8f222`, `SOURCE_DATE_EPOCH=1763337600` in
    reference and candidate):
    - `pio run -d <model>` succeeds for all three; 0 compiler warnings before and after.
    - `firmware.bin`: JC6416 2,060,800, JC4020 2,055,536, JC6432 2,072,400 bytes, before and after
      (delta 0). RAM 61,100 / 61,132 / 61,924 and Flash 2,054,229 / 2,048,961 / 2,065,825 bytes,
      unchanged.
    - `tools/compare_bins.py`: "Only metadata differs" for all three. `objcopy --strip-debug`:
      byte-identical. `nm -C --size-sort`: identical.
    - `prefs_contract.py check`: OK for all three.
    - `count_prefs.py`: identical. `count_deps.py --compare` (tree of `bd8f222` vs working tree):
      no edge changed in any model, so every consumer sum is unchanged (784 / 820 / 847).
    - `git diff --stat`: 3 files, 279 deletions. `git ls-files --eol`: `w/crlf`, as before.
  - **Docs:** `preferences.md` §7 (remaining registry functions) and §9.1 (`forceWrite` is not read
    anywhere; it stays because of the BLE contract, index 1). Recorded F22.
  - **Clock test:** not needed; compiled code identical.
- **2a.3.2** (JC6416, JC4020) — one preference table for all models. **Contract change**
  (owner's decision; documented, not in the field until this repo becomes production):
  - `src/Preferences/UserPreferences.h`: members `colorIvri`, `colorLoazi`, `colorParashaV` after
    `IORT`; in the constructor, between `IORT` and `screen`, `colorIvri` (72, default 6),
    `colorLoazi` (73, 1), `colorParashaV` (74, 6), each with `// 1-7`, as in JC6432; `screen`
    72 → 75, `bt` 73 → 76; the three `simplePrefs.push_back` after `IORT`. Existing defaults and
    the `screen` comment (per-model meaning) unchanged.
  - `src/Preferences/DisplayPrefs.h` (3 fields, 3 initializers) and `PrefsViews.cpp`
    (3 `static_assert`): now byte-identical to JC6432 in both models. JC6432 not changed.
  - **Whitespace (cosmetic):** the two separator lines after `colorIvri` / `colorLoazi` are empty
    in JC6416 / JC4020; in JC6432 they hold 24 spaces. The editor tool does not write
    whitespace-only lines, and a script edit is not allowed. Two whitespace-only differences that
    already existed are left as they are (the line before `colorIvri`: 24 vs 48 spaces; a blank
    line before `{` in JC6416 / JC4020).
  - **Verification** (reference: the 2a.3.1 candidate builds, clean builds of the tree of
    `9f9c39e`, `SOURCE_DATE_EPOCH=1763337600` in both):
    - `pio run -d JC6416` / `-d JC4020` succeed; 0 compiler warnings before and after.
    - JC6416: `firmware.bin` 2,060,800 → 2,061,040 (+240); RAM 61,100 → 61,172 (+72); Flash
      2,054,229 → 2,054,457 (+228). JC4020: 2,055,536 → 2,055,760 (+224); RAM 61,132 → 61,204
      (+72); Flash 2,048,961 → 2,049,181 (+220). RAM: 3 `UserPref<uint8_t>` objects of 24 bytes.
      The image fits the OTA slot as before (31.3%).
    - `prefs_contract.py print` against the 2a.3.0 baselines, JC6416 and JC4020 (same diff):
      exactly 3 new entries (`colorIvri` 72 / 6, `colorLoazi` 73 / 1, `colorParashaV` 74 / 6) in
      `simplePrefs`, `allPrefs` and `nvs-load` (`getUChar`, after `IORT`), and the indexes of
      `screen` (75) and `bt` (76); counts 75 / 50 / 125 / 126. Nothing else. JC6432 unchanged.
      The JC6416 output against JC6432 differs only in the defaults of `colorYom`, `colorParasha`,
      `leil` and `screen`. Baselines rewritten with `write`; `check` OK for all three.
    - `diff -w` of `UserPreferences.h`, JC6432 vs JC6416 / JC4020: only the defaults of
      `colorYom`, `colorParasha`, `leil`, `screen`, the `screen` comment and the existing blank
      line before `{`. JC6416 and JC4020 `UserPreferences.h` byte-identical.
    - `count_prefs.py`: identical. `count_deps.py --compare` (tree of `9f9c39e`): only edges of the
      view units changed — `DisplayPrefs -> UserPreferences` +6, `PrefsViews -> DisplayPrefs` +3,
      `PrefsViews -> UserPreferences` +3. Every consumer sum unchanged (784 / 820).
    - Contract strings: UUIDs, namespaces (`clk`, `sec`, `sys`) and the advertisement prefix not
      touched; keys: 3 added, none changed.
    - `git ls-files --eol`: `UserPreferences.h` `w/crlf`, the views `w/lf` (F20), as before; no
      mixed line endings (byte count).
  - **Contract change, recorded:**
    - **NVS:** existing keys and types unchanged; the index is not stored in NVS. The 3 new keys
      are not written at boot (load only reads). They are written by a BLE `PREF_OP_WRITE` of one
      of them, and by a reset from the menu: `resetSimplePrefs` (`SetResetPrefState`,
      `SetResetAllState`) calls `reset()` → `save()` for every `simplePrefs` entry. 3 more u8
      entries in `clk`.
    - **BLE (JC6416, JC4020):** `PREF_OP_SYNC` sends 75 / 76 instead of 72 / 73 for `screen` /
      `bt`, and 72–74 when a color differs from its default. `PREF_OP_READ` / `PREF_OP_WRITE`
      accept the 3 keys (before: `INVALID_KEY`). Nothing reads them on these models.
    - **App:** per the owner, the table in `preference_constants.dart` ends at `IORT` (71) and
      `getDefinitionByIndex` returns null for an unknown index; no effect on the app.
    - **Clock test in 2a.3.5:**
      - JC6416 / JC4020: SYNC returns 75 when `screen` differs from its default, 76 when `bt` is
        off.
      - READ of `colorIvri` returns 6.
      - "Reset settings", then reboot: no change on the display.
      - A clock with 7.08 NVS keeps all its settings after the update.
      - JC6416: BLE write `colorIvri` = 3, then SYNC sends 72; the app keeps working without error
        (`getDefinitionByIndex` returns null); then reset.
      - JC6432: confirm explicitly that SYNC sends 72–76 when they differ from the defaults (as
        today).
  - **Docs:** `preferences.md` §2, §3, §4 (rows 72–76), §8 (`MainScreen.cpp:92`);
    `ble.md` §7 item 1 and §8 "In this repo since 2a.3.2" (the 7.08 snapshot kept); `notes.md`
    (`MainScreen.cpp:92`; direction "colors per area" in the layout model); F2 status; "Planned for
    next production release" (sync note).
  - `CLAUDE.md`: stage line — 2a.3.0–2a.3.2 done; next 2a.3.3 (ownership in JC6416), then stop
    for review with the owner.
- **2a.3.3 — plan for JC6416 alone cancelled** (owner's decision, Sync 6): 2a.3.3 is planned again
  for all three models.
- **2a.3.3** (all models, one step; 2a.3.4 cancelled) — the layer objects own their preferences.
  Commits: one per model (`src/Preferences/` only), then one docs commit.
  - **Commit fix** (owner's decision): the staged `git rm` of `PrefsViews.cpp` in JC4020 and JC6432
    first went into the JC6416 commit (as in Sync 6). The three commits were rebuilt with plumbing
    (`read-tree` into a temporary index, `update-index --cacheinfo`, `write-tree`, `commit-tree`,
    same messages and dates), `main` moved with `update-ref` after a backup branch; local, not
    pushed. Final tree identical to the original (`HEAD^{tree}` = `76efa5c^{tree}`); each commit
    holds only its model's files. Backup branch deleted after the checks. New rule in `CLAUDE.md`:
    commit with a path in multi-model steps.
  - **Method** (same in every model):
    - Each layer has a header and its own `.cpp` (new: `DataPrefs.cpp`, `LogicPrefs.cpp`,
      `PresentationPrefs.cpp`, `DisplayPrefs.cpp`, `SystemPrefs.cpp`, `UserContent.cpp`). Global objects
      without `new` (`DataPrefs dataPrefs;` …), declared `extern` in the header instead of
      `inline constexpr`. Fields are `UserPref<T>` without `&`; one constructor per struct that holds
      `UserPref` fields (`PlacePrefs`, `ZmanimPrefs`, `MinhagimPrefs`, `LogicPrefs`, `LayoutPrefs`,
      `PresentationPrefs`, `DisplayPrefs`, `SystemPrefs`, `UserContent`).
    - Split: Data 26 (place 9, zmanim 14, minhagim 3), Logic 27, Presentation 8 (5 + layout 3),
      Display 12, System 1, UserContent 50 = 124. `forceWrite` stays in the registry.
    - Each `.cpp` has `static Preferences &prefs = userPreferences.prefs;`, so every definition line
      (key, default, type, index, `&prefs`) and its comment lines moved as they are. The constructor
      header is on its own line (`X::X() :`); the only change in a moved line is the dropped comma
      after the last entry of each constructor (8 lines), and the `forceWrite` line
      (`UserPreferences::UserPreferences() : forceWrite(...)`).
    - `UserContent` keeps `std::vector<UserPrefBase *> &textPrefs` (first member, bound to
      `userPreferences.textPrefs` in its constructor), so `userContent.textPrefs[i]` in
      `TextCommandHandler` is unchanged.
    - Registry (`UserPreferences.h`): the 124 members and the inline constructor removed; it keeps
      `forceWrite`, the three vectors, `prefs`, `init`, `loadAll`, `resetSimplePrefs`,
      `resetTextPrefs`, `printAll`, `UserPrefBase` / `UserPref` (unchanged). Its constructor is in
      `UserPreferences.cpp`: the same 125 `push_back` lines in the same order and indentation, the
      target changed only (`&textPlace` → `&dataPrefs.place.textPlace`, `&bt` → `&systemPrefs.bt`,
      `&textInput1` → `&userContent.textInput1`), and the two `insert` lines as they were.
    - `PrefsViews.cpp` deleted (`git rm`). `CoreService`, consumer code and the tools not changed.
    - Static initialization: no constructor depends on another translation unit. Layer constructors
      take only the address `&userPreferences.prefs`; the registry constructor stores constant
      addresses and does not read through them; the first read is `setupPreferences()` in `setup()`.
  - **Editing:** editor tools only. The deletions in `UserPreferences.h` matched the whitespace-only
    lines with Edit, so the approved byte-range script fallback was not needed. Whitespace-only
    lines in the moved block (71 × 24 spaces, 1 × 48) are empty in the new files.
  - **Reference:** clean builds of `f084e48` (`SOURCE_DATE_EPOCH=1763337600` in reference and
    candidate), `git archive HEAD` for `count_deps` / `count_prefs`.
  - **Verification** (all passed in every model before the first commit):

    | Model | `firmware.bin` | RAM | Flash | Compiler warnings |
    |---|---|---|---|---|
    | JC6416 | 2,061,072 → 2,061,744 (+672) | 61,172 → 61,172 (0) | 2,054,501 → 2,055,161 (+660) | 0 |
    | JC4020 | 2,055,680 → 2,056,336 (+656) | 61,204 → 61,204 (0) | 2,049,097 → 2,049,753 (+656) | 0 |
    | JC6432 | 2,072,448 → 2,073,120 (+672) | 61,924 → 61,924 (0) | 2,065,869 → 2,066,549 (+680) | 0 |

    - Contract tool: `check` OK for all three, without `write` (75 / 50 / 125 / 126, `[serial] 0`).
      With the `.cpp` files in reverse order (scratch wrapper around `source_files()`, `main.cpp`
      last; MSVC runs the constructors in link order) the output is byte-identical to the baseline.
    - Moved lines (script): only whitespace-only lines ignored, all other lines byte for byte. All 125
      blocks (entry + comments) once each, in source order per constructor; the only differences are
      the dropped last commas and the `forceWrite` line. Struct order = constructor order (no
      `-Wreorder`), field types equal the removed registry members, 125 `push_back` in the same order
      with the right layer path, `insert` lines identical.
    - Across models after the step: all new files identical, except `DisplayPrefs.cpp` in JC6432
      (`colorYom`, `colorParasha` default 1). `UserPreferences.h`: only the two lines that differed
      before (`~UserPreferences` indentation in JC6432, a whitespace-only line in JC4020 / JC6432).
    - `count_deps --compare` (archive of HEAD vs working tree): the same 19 edge changes in all three
      models, all inside `Preferences/`: the 7 `PrefsViews` edges (150) removed;
      `UserPreferences →` Data 26, Logic 27, Presentation 8, Display 12, System 1, UserContent 50
      (124, the `push_back` lines); layer → `UserPreferences`: Data 54 → 29, Logic 56 → 30,
      Display 26 → 15, Presentation 18 → 11, System 4 → 4, UserContent 4 → 55. These are
      **references** on one edge each; "UserContent 4 → 55" is the reference count of the single edge
      `UserContent → UserPreferences` (`UserPref` ×50, `UserPrefBase`, `UserPreferences`, `extern`,
      `userPreferences.textPrefs`, `userPreferences.prefs`). Totals: JC6416 421 / 7,175 → 420 / 7,131;
      JC4020 392 / 7,135 → 391 / 7,091; JC6432 439 / 7,891 → 438 / 7,847 (−1 edge, −44 references
      each: −150 + 124 − 18). Consumer sums unchanged: 784 / 820 / 847.
    - `count_prefs`: 124 differences per model, every one an added `UserPreferences r1/w0` (the
      `push_back` lines). The split between existing and new output lines is not fixed (JC6416: 69 / 55;
      five preferences had no mention before).
    - RAM: `userPreferences` (4,512 bytes) became seven `.bss` objects — `dataPrefs` 688,
      `displayPrefs` 288, `logicPrefs` 648, `presentationPrefs` 192, `systemPrefs` 24, `userContent`
      2,604, `userPreferences` 68 — contiguous, 4,512 bytes, the same span, no gaps, in all three
      models. The local `prefs` references take no memory (no symbol).
    - Symbols added / removed (all three, script against the expected set): the 9 layer constructors,
      `UserContent::~UserContent`, `_GLOBAL__sub_I/D_*` of the new files, the six layer objects;
      removed `UserPreferences::~UserPreferences` (now inlined) and the old `_GLOBAL__sub_I/D_`. No
      other data object changed size. `UserPreferences::UserPreferences()`: 8,918 → 2,145 bytes.
    - Flash: every function whose size changed classified by the flash check below — JC6416 101,
      JC4020 103, JC6432 114 functions; none left unexplained:

      | Category | JC6416 | JC4020 | JC6432 |
      |---|---|---|---|
      | pref-addressing | 23 | 25 | 26 |
      | rodata-moved | 6 | 8 | 7 |
      | alignment | 43 | 44 | 47 |
      | regalloc | 9 | 10 | 10 |
      | scheduling | 8 | 8 | 9 |
      | ref-indirection | 3 | 1 | 3 |
      | same-effects | 7 | 5 | 10 |
      | comdat | 1 | 1 | 1 |
      | planned (registry constructor) | 1 | 1 | 1 |

      Two-bases and registry-offset occur, always together with a later category, so no function is
      counted under them alone (each function gets one category, the first level that matches).
      `compare_bins.py`: code differs, as expected; not a criterion. The image fits the OTA slot (31.4%).
    - Contract strings: no UUID, `LEDHAARETS`, namespace or `prefs.begin` line in any diff.
    - `git ls-files --eol`: `UserPreferences.*` `w/crlf`; the headers and the six new `.cpp` `w/lf`
      (F20 now also covers the new files). No mixed line endings (byte count). Scope: only
      `<model>/src/Preferences/`.
  - **Flash check when the image is not identical** (owner's decision; permanent criterion, applies
    to 2a.4 too). It is a **filter for surprises, not a proof of equivalence**. The proofs are the
    contract tool in both file orders, the moved source lines, `count_deps`, RAM, and the clock test.
    - Scope: every function present in both images whose size changed (`nm -C -S`), plus the expected
      set of added / removed symbols and data objects.
    - Decoding (scratch script `flashcheck2.py`): instruction regions from `.xt.prop` (all
      `.xt.prop*` sections), jump tables (`.rodata` words pointing into the function), exception
      landing pads (unreached region starts and blocks after a jump or no-return call; entry state =
      intersection of the states after every call). Calls to no-return functions end a block.
    - A dataflow over the CFG tracks registers and stack slots holding a preference address; every
      access is named by field and `UserPref` member (`[ofek._value]`). Non-preference literals: same
      symbol, `.rodata` with the same bytes (moved), pointer words inside `.rodata` that point to the
      same content, or the same constant. Calls through a literal (`l32r` + `callx`, linker
      relaxation) count as calls to that function; argument registers by the callee's arity.
    - Accepted categories, each function in exactly one (the first that matches):
      pref-addressing (only preference addressing differs, e.g. a removed `addmi`), two-bases (the
      number of preference base loads differs), registry-offset (offsets on `this` inside a
      `UserPreferences` member), rodata-moved, alignment (narrow / wide forms, NOPs, zero fill),
      regalloc (consistent register renaming), scheduling (same instructions per basic block, other
      order), ref-indirection (the extra load of `userContent.textPrefs`; cost of the design, to be
      revisited in 2a.4), same-effects, comdat (a template instance kept from another translation
      unit; calls may differ only in inlined standard helpers), planned (the registry constructor).
    - **Same-effects** ("different code, same effects"), mechanical, by multisets, not order: every
      preference access maps to the same field and member, with the same kind (read / write) and the
      same count; the same calls with the same count; every non-preference literal as above. A
      function that fails is a deviation: stop.
    - **Tool:** `tools/flash_check.py` (with its base module `tools/flashcheck.py`); usage in the
      header. `python -I -B tools/flash_check.py <ref.elf> <cand.elf> <ref UserPreferences.h>
      <cand Preferences/>`. The layouts are those of 2a.3.3; 2a.4 adapts them first.
  - **Tools:** not changed. The docstrings of `count_deps.py` (`inline constexpr` view globals) and of
    `prefs_contract.py` / `tools/prefs_contract/main.cpp` (`PrefsViews.cpp`) still describe the views;
    correct for trees before 2a.3.3, to be updated in the docs step. The flash check was added to
    `tools/` in a separate commit ("tools: flash symbol check"), without logic changes (copied byte
    for byte, then only the header docstrings edited); run from `tools/` on JC6416 it gives a
    byte-identical classification.
  - **Docs:** `dependencies.md` (`gen_deps_doc.py write`; by hand §1 unit rule and totals, §2,
    §4 total, §5.6 graph and notes, §8 globals, §10 per-model totals after 2a.3.3, A.1 note);
    `check` OK (420 edges, 7,131 references). `preferences.md` §1, §2, §7, §8. `notes.md` status.
    `ble.md` not changed: it describes production, where the constructor is still in
    `UserPreferences.h`.
  - **Clock test (added to 2a.3.5, all three models):**
    - Before flashing, on 709A: change at least one preference of every layer from its default (Data,
      Logic, Presentation incl. layout, Display, System) and one text; note the values. After
      flashing: all of them, and the rest of the settings, are kept.
    - Change one preference from the clock menu, reboot: it is kept.
    - BLE SYNC; READ / WRITE of one preference per layer, including `shita` and `ofek` (range check
      and immediate apply).
    - Text write and read (JC6416, JC6432; JC4020 by key with `PREF_OP_WRITE`, F3).
    - "Reset settings" and "Reset texts", then reboot.
- **2a.3.5** (all models) — clock test of 2a.3, by the owner: **passed** on JC6416, JC4020 and
  JC6432 (23.11.2026), per the lists in 2a.3.2 ("Clock test in 2a.3.5") and 2a.3.3 ("Clock test
  (added to 2a.3.5)"). The preferences and the text changed on 709A were kept after flashing. The
  contract checks, READ / WRITE from every layer, texts and both resets passed.
- **tools: flash_check** (after 2a.3.5) — `tools/flashcheck.py` merged into `tools/flash_check.py`
  (only the parts it used, byte for byte; v1 of the check removed), then dead code removed:
  - The second fixpoint loop of `analyze()` (`changed = False; while changed`) never ran. The first
    loop exits only after a full pass with no change (propagation, new landing-pad roots,
    landing-pad states), so one more pass of the same propagation cannot change anything. Its body
    has no `changed = False`, so enabling it as written would never end. Leftover of a version
    before the landing pads were handled in the first loop. Experiment (scratch copy, one extra
    pass without `while`, state compared before and after): 226 / 222 / 258 calls of `analyze()` on
    JC6416 / JC4020 / JC6432, covering all 101 / 103 / 114 functions; no state changed. Removed.
  - `Elf.function_heuristic`: never called (decoding is `Elf.function`, by `.xt.prop`). Removed.
  - Kept, recorded only (no effect): in `analyze()` the lines `IN = {a: init}`, `work = [a]`,
    `for t in tables.values(): pass`; in `ElfBase.__init__` the loop `for o in objs: … pass`.
  - Check after the merge and after the removal: flash_check on the three models (`f084e48` vs
    2a.3.3 builds, `SOURCE_DATE_EPOCH=1763337600`) gives output byte-identical to the run before
    the change: 101 / 103 / 114 functions, manual 0.
- **Docs step: symbol references** (after 2a.3.5; plan approved by the owner) — `file:line`
  references replaced by file + symbol (function, class, field, macro, `switch` case), and "view"
  replaced by the layers as they are after 2a.3.3 (layer objects / layer units).
  - Commits: `ble.md`; `preferences.md`; `dependencies.md`; `notes.md` + `models-plan.md` +
    `baseline.md`; refactor-log Findings; tools (`count_deps.py` docstring and two comments,
    `count_prefs.py`, `prefs_contract.py`, `tools/prefs_contract/main.cpp`; no code change); this
    entry with `CLAUDE.md`. The firmware `main.cpp` has no comment on `PrefsViews` (the one was in
    `tools/prefs_contract/main.cpp`), so no firmware file changed and no image was built for it.
  - Base lines on line numbers dropped (`ble.md`, `preferences.md`, `notes.md`, Findings) or
    narrowed (`dependencies.md`: only the generated §9 block).
  - Line numbers left, each with its reason:
    - `dependencies.md` §9, block `generated:includes` (9 lines): output of `gen_deps_doc.py`, written
      only by the tool, current tree.
    - References to the app source (outside the repo, as reported by the owner; symbols unknown):
      `ble.md` (2), `preferences.md` (3), Findings F9 (1).
    - refactor-log step entries (42 lines): history tied to the commit of each entry (owner's
      decision). "view" in step entries, in `baseline.md` (2a.2.7 and the Sync 7.09 / Sync 6
      results, marked as the state at that sync) and in `CLAUDE.md` stage 2a sub-step 1 is history too.
    - Not a reference: the mermaid subgraph id `VIEWS` in `dependencies.md` §5.6 (its label says
      layers).
  - **Verification:** every relative link in the tracked `.md` files opens (scratch script: 77 links,
    0 problems; no `#L` anchors left). `git grep` for `file.ext:N` and `#LN` leaves only the list
    above. Every symbol added exists in the code (scratch check). `gen_deps_doc.py check` OK (420
    edges, 7,131 references); `prefs_contract.py check` OK (all three); `count_deps` / `count_prefs`
    output unchanged on the three models. flash_check on the three models identical to the run
    before the tool changes (entry above). `git ls-files --eol`: line endings unchanged. No path
    under `JC*/` changed.
  - **Clock test:** not needed; no firmware change.
- **2a.4** (all models, one step) — preference metadata table in flash. Goal: RAM, with no contract change
  (keys, types, indexes, per-model defaults, NVS, list and load order unchanged). Plan approved by the owner,
  with additions (ranges, `static_assert`, roadmap, P# list).
  - **Commits:** docs `aeb682e` (`docs/architecture/roadmap.md`), `b8c6cc9` (`CLAUDE.md`: plans are checked
    against the roadmap; P# proposals); tools `bec0b75` (`prefs_contract` reads the 2a.4 registry), `1c65a19`
    (`flash_check`); firmware `2847dca` (JC6416), `9a198f9` (JC4020), `4e406d7` (JC6432), each with its path;
    then this docs commit.
  - **What changed** (`src/Preferences/` only, same in all three models):
    - `UserPreferences.h`: `PrefMeta` (key, type, index, `Preferences *`), `PrefRange<R>` (kind `PR_OPEN` /
      `PR_MIN_MAX` / `PR_LIST`, min, max, step, list), `PrefStore<T>` (default type; `String`: `const char *`,
      range in bytes as `uint16_t`), `PrefDef<T> : PrefMeta` (default and range; `constexpr` constructors with
      the old `UserPref` arguments in the same order, then the range), `prefDefaultInRange` (compile-time
      check), `PrefList` (pointer and count; `begin` / `end` / `size` / `operator[]`). `UserPrefBase` holds
      `_meta` and `_isModified`; `UserPref<T>` holds `_value` only, and reads key / type / index / prefs /
      default through `_meta` (mechanical replacements; getters and API unchanged). `UserPreferences`: the
      three `std::vector` replaced by `static UserPrefBase *const allPrefsArray[125]` and the views
      `static constexpr PrefList allPrefs / textPrefs / simplePrefs`.
    - `UserPreferences.cpp`: `forceWriteDef`; the constructor only builds `forceWrite`; the 125 `push_back`
      and the two `insert` lines became the initializer of `allPrefsArray`, texts first then simple (the
      order of `allPrefs` and of the load), the same order inside each list.
    - Layer `.cpp` files: per preference `static constexpr PrefDef<T> <name>Def(<old arguments>, <range>);`,
      a `static_assert(prefDefaultInRange(<name>Def), "<key>")` for every entry that is not `PR_OPEN`, the
      comment lines moved as they are; the constructor builds `<name>(<name>Def)` in field order. The local
      reference became `static constexpr Preferences &prefs = userPreferences.prefs;` (MSVC does not accept a
      non-`constexpr` reference in a constant expression; owner's decision).
    - `UserContent.h`: `static constexpr PrefList textPrefs{UserPreferences::textPrefs};` instead of the
      reference member; the header comment says so. Layer headers otherwise unchanged. No file outside
      `Preferences/` changed (CoreService, TextCommandHandler, ConfigState, RegsScreen, Place as they were).
    - Per-model: `DisplayPrefs.cpp` of JC6432 is still the only file with different content (`colorYom`,
      `colorParasha` default 1; `clockFont` range 0..2). `UserPreferences.h` keeps its two existing
      whitespace-only differences.
  - **Ranges** (owner's decisions): the range is the domain that has meaning and that the code handles
    correctly, not the menu limit; `step` is information for the UI only. **The ranges of this step are a
    draft**; their classification by enforcement layer is decided when 2b is planned (`roadmap.md`). Only
    documented: no code reads them, and the `CoreService` checks are unchanged. Sources (code, not comments):
    - `shita` 0..9 (`numOfShitot` 10, `shitot[10]`, BLE check); `eda` 1..6 (`EdotState`, `enum Minhag`);
      `ofek` 0..94 (`numOfOfeks` 95 = `places[]`, BLE check); the 12 colors 0..6 (`%7` in `ColorState`,
      `color_list[7]`); `clockFont` 0..4 JC6416 / JC4020, 0..2 JC6432 (`numOfFonts` 5 / 3, `font_list`);
      `dateFormat` 1..8 (`numOfFormats`, `LoaziDate::toString`); `clockFormat` {12, 24} (`SetClkFormat`);
      `shaonKaiz`, `zriha`, `shkiaa`, `minhaG`, `plagMinha` 1..3 (`numOfKaiz`, `numOfZS`, `numOfMinhaG`,
      `numOfPlag` and their `switch`); `middleLine` 1..2, `upLine` 1..3 (JC4020 menus); `rabenuTam`,
      `zeetCochavim`, `zeetShabat`, `zeetZom` 1..28 (`numOfZeetCochavin`, `zeetMethod[29]`); `zmanTalit` 1..10,
      `alotHashahar` 1..7, `sozksMga` / `soztMga` 1..4 (`numOfTalit`, `numOfAlot`, `numOfSozMga`); `netzClk`
      0..60 and the four intervals 5..600 step 5 (the menu domain, which agrees with the comment; the code
      accepts any value); the 0/1 preferences (`nz_hul`, `homa`, `hul`, `leil`, `shanim`, `timeFormat`, `bt`,
      the ten display booleans); `TAZ` … `ZSZ` 0..2; `ZYS`, `ZPS`, `IPO`, `IORT` 0..3 (two-bit mask);
      `textPlace` length 0..19 bytes (rationale updated in Sync 7: since F25 `Place::Place` copies at most
      19 bytes, so 19 is only the display limit; the stored value and `PREF_OP_READ` keep the full string. The
      range value is unchanged; to be decided in 2b, P9).
    - `PR_OPEN`, with the reason: `forceWrite` and `safa` (no code reads them); `timezone` (comment −12..14,
      menu −12..12); `brightness` (comment "1-12 ×20, valid 0-255", menu 20..220 step 20, driver 0..255);
      `nerot` (comment 0..40, menu 0..60); `nz_lat` / `nz_long` (comment ±90 / ±180, menu ±89.99 / ±179.99;
      the calculation breaks at exactly ±90, the exact bound is not set in code); `nz_height` (no range in
      the comment, menu −200..990 step 10, the calculation takes any value, the app's values are unknown);
      `screen` (comment 1..4, JC6432 code 1..2, no consumer in the other models); `textInput1..50` (the limit
      is the pixel width of `validateTextLen`, not bytes; texts unused in JC4020).
    - zeet keys: `zeetMethod[0]` is `" "`. The menus never produce 0 (they wrap 1..28) and the shita
      `setDefault` functions write 1 and up; a 0 comes only from BLE (`PREF_OP_WRITE` checks
      `> numOfZeetCochavin`), is shown as `" "` and falls to the `default` branch of
      `Shita::zeetCochavimMethods` (4.725°). The draft range stays 1..28. Whether the app sends 0: P8.
  - **Reported, not changed — what the resets do:** `resetSimplePrefs` and `resetTextPrefs` **write the
    defaults into NVS** and do not delete keys: `reset()` sets the value to the default, clears
    `_isModified` and calls `save()` (`put*`); there is no `remove` / `clear`. After "Reset settings" all 75
    simple keys exist in `clk` with their default; after "Reset texts" the 50 text keys exist with `""`. A
    later change of a firmware default does not reach a clock that was reset (P5, roadmap open question).
  - **Baseline, Sync 6:** not changed. `UserPreferences.h` / `.cpp` are identical (without CR) between 709A
    and the Sync 6 commits in all three models, so the original wording is correct (owner's decision).
  - **Reference:** clean builds of HEAD before the firmware commits (firmware identical to `744a820`),
    `SOURCE_DATE_EPOCH=1763337600` in reference and candidate, same build path; `git archive` of HEAD for
    `count_deps` / `count_prefs`.
  - **Verification** (all passed in every model before the first firmware commit):

    | Model | `firmware.bin` | RAM | Flash | Compiler warnings |
    |---|---|---|---|---|
    | JC6416 | 2,061,744 → 2,059,392 (−2,352) | 61,172 → 59,012 (−2,160) | 2,055,161 → 2,052,821 (−2,340) | 0 |
    | JC4020 | 2,056,336 → 2,053,936 (−2,400) | 61,204 → 59,052 (−2,152) | 2,049,753 → 2,047,365 (−2,388) | 0 |
    | JC6432 | 2,073,120 → 2,070,752 (−2,368) | 61,924 → 59,772 (−2,152) | 2,066,549 → 2,064,173 (−2,376) | 0 |

    - RAM, static: the seven preference objects 4,512 → 2,356 (−2,156) in all three models, exactly as
      computed: `dataPrefs` 688 → 360, `logicPrefs` 648 → 324, `presentationPrefs` 192 → 96, `displayPrefs`
      288 → 144, `systemPrefs` 24 → 12, `userContent` 2,604 → 1,400, `userPreferences` 68 → 20; the rest of
      the pio delta is alignment (±4). `sizeof` from DWARF, before → after: `UserPref<uint8_t / int8_t /
      uint16_t / int16_t>` 24 → 12, `<double>` 40 → 24, `<String>` 52 → 28; `UserPrefBase` 20 → 12.
    - RAM, heap (**measured on a clock, JC6416 only**; local patch, not committed, identical in reference
      and candidate: `ESP.getFreeHeap()`, `getMinFreeHeap()`, `getMaxAllocHeap()` printed at the first line
      of `setup()` and at its end; two runs per build, identical): reference setup-start free 213,648 /
      min 213,616 / maxAlloc 110,580, setup-end 140,732 / 140,620 / 110,580; candidate setup-start
      217,132 / 217,100 / 110,580, setup-end 144,224 / 144,120 / 110,580. Difference **+3,484** at
      setup-start (2,160 static per pio plus **1,324 heap**: the three vectors, 128 / 64 / 125 pointers =
      1,268 bytes plus block headers, and the `_defaultValue` buffer of `textPlace`; computed about 1.3KB) and
      +3,492 at setup-end; maxAlloc unchanged. In JC4020 and JC6432 only the static part is measured (build).
    - Contract tool: `check` OK for all three without `write` (75 / 50 / 125 / 126, `[serial] 0`), also with
      the `.cpp` files in reverse order (scratch wrapper). Before the change, on a scratch copy: MSVC accepts
      the `constexpr` form, the output is byte-identical to the baseline, and a default outside the range
      fails `static_assert` (C2338) for a min/max (`ofek`), a length (`textPlace`) and a list
      (`clockFormat`); the copy was deleted.
    - Moved lines (scratch script, HEAD vs working tree): 375 entries (125 × 3); the arguments
      `("key", default, PT_X, index, &prefs` identical to the old lines, the comment lines moved with them,
      constructor order = old order, `allPrefsArray` order = the old `push_back` order of each list, a
      `static_assert` after every entry that is not `PR_OPEN` and none after `PR_OPEN`; the only other
      change is the declared `constexpr` line of `prefs`. 0 problems.
    - Table placement: 127 objects (125 `…Def`, `allPrefsArray` 500 bytes, `clockFormatValues`) inside
      `.flash.rodata` (DROM) in all three; no symbol for `prefs` and none for `prefDefaultInRange` (compile
      time only).
    - Symbols: data objects of changed size — only the seven preference objects (local symbols listed in
      another order are not changes). Removed: the `std::vector<UserPrefBase*>` code (`_M_range_insert`,
      `emplace_back`, `_M_check_len`, `~_Vector_base`, `__copy_m`, `__throw_bad_alloc`), the old
      `UserPref<String>` constructor, `SystemPrefs::SystemPrefs()` (inlined), the weak
      `resetSimplePrefs` / `resetTextPrefs`. Added: the new `UserPref<String>` constructor, the `isra` clones
      `resetSimplePrefs$isra$1` / `resetTextPrefs$isra$2`; JC4020 also `String::equals(const char *)`.
      Renumbered: `Shita::calcTimeZmaniot$constprop$3` → `$4` (same size).
    - `count_deps --compare`: the same 6 edges in all three models, all layer → `UserPreferences`
      (`PrefDef`, `PR_*`, `prefDefaultInRange`, `PrefList`): Data 29 → 102, Logic 30 → 111, Presentation
      11 → 32, Display 15 → 50, System 4 → 7, UserContent 55 → 155 (+313). No edge added or removed;
      consumers unchanged (784 / 820 / 847). Totals: JC6416 420 / 7,444, JC4020 391 / 7,404, JC6432
      438 / 8,160. `gen_deps_doc.py check` failed as expected; `write` in this commit, then OK.
      Confirmed after the docs commit (`count_deps --json`, tree of `1c65a19` vs HEAD): in every model the
      whole difference of +313 references is in the 6 edges with both ends in `Preferences/`, no edge outside
      `Preferences/` changed, and the consumer sums are 784 / 820 / 847 before and after.
    - `count_prefs`: two differences per model, both declared: `forceWrite: UserPreferences r1/w0` (the
      array names `&userPreferences.forceWrite`) and `prefs: UserPreferences r1/w0` (the `constexpr` line in
      `UserPreferences.cpp`; owner's decision: second declared difference; P7).
    - flash_check (HEAD vs candidate, the categories of 2a.3.3 plus those of this step, below):

      | Category | JC6416 | JC4020 | JC6432 |
      |---|---|---|---|
      | pref-addressing | 32 | 30 | 37 |
      | rodata-moved | 7 | 6 | 6 |
      | alignment | 39 | 37 | 50 |
      | regalloc | 0 | 1 | 2 |
      | scheduling | 5 | 5 | 4 |
      | meta-indirection | 9 | 7 | 9 |
      | list-access | 5 | 4 | 5 |
      | same-effects | 41 | 42 | 55 |
      | string-default | 3 | 3 | 3 |
      | isra-clone | 3 | 3 | 3 |
      | planned | 12 | 12 | 12 |
      | manual | 0 | 0 | 0 |

      154 / 148 / 184 size-changed functions, plus the 2 isra clones compared with the reference functions
      (both list-access). `meta-indirection`: the menu `okAction`s that change a preference (the inlined
      `setValue` prints `getKey()` through `_meta`: `SetBTState`, `SetBrightnessState`, `SetFontState`,
      `SetTimeZoneCustomState`, `ShitaState`, the interval states) and `initPlace` (`ofek.getDefault()`);
      `RegsScreen::printValues` (the `getDefault` reads) is same-effects; `list-access`:
      `CoreCallbacks::onWrite` (`handlePref`), `setupPreferences`, `handleWriteText` (JC6416, JC6432), the two
      clones; `string-default`: `UserPref<String>::load` / `reset` / `_hasChangedFromDefault`; `isra-clone`: the three reset `okAction`s; `planned`: the eight layer
      constructors in both images, `UserContent::~UserContent`, `UserPreferences::UserPreferences()`
      (2,145 → 28 bytes), two `_GLOBAL__sub_I/D_`.
    - Contract strings: no UUID, `LEDHAARETS`, namespace or `prefs.begin` line in any diff. The image fits
      the OTA slot (31.3%). `git ls-files --eol`: `UserPreferences.*` `w/crlf`, the other layer files `w/lf`
      (F20), no mixed line endings. Scope: only `<model>/src/Preferences/`.
  - **flash_check adapted first** (`1c65a19`, separate commit before the firmware): layouts per side from
    `UserPreferences.h` (members up to 2a.3.3, `_meta` since 2a.4), the reference may be a `Preferences/`
    directory. Categories added (owner's decisions): `meta-indirection` (a load of `X._meta` and loads
    through it, named as the members they replace), `list-access` (reference vector begin / end and candidate
    `allPrefsArray` literals as `LIST@<offset>`; fallback: same effects without the `LIST@` literals),
    `string-default` (`UserPref<String>` members only: the String-default calls mapped to their
    `const char *` forms), `isra-clone` (below), `planned` extended to the definition sites. Fixes of
    existing rules, found on this pair: the high word of a `double` default is named on both sides; a
    literal inside a function (not at its start) or a 64 KiB multiple in the code range is a constant
    compared by value (`0x40100000`, the high word of `double` 4.0, was named after whatever function lay
    there); aliases (`esp_timer_get_time` / `esp_timer_impl_get_time`, one address) are one callee.
    **Check:** on the 2a.3.3 pair (builds of `f084e48` and HEAD) the output is identical to the previous tool
    except the four new category lines at 0: 101 / 103 / 114, manual 0.
  - **isra-clone** (owner's definition): the static lists made `resetSimplePrefs` / `resetTextPrefs`
    independent of `this`, and the compiler emits `X$isra$N` clones without the object argument. In the
    caller: a call to `X$isra$N` instead of `X`, where the only argument removed is the object pointer
    `&userPreferences` (accepted only when `X` takes nothing but `this`); every other effect identical. The
    body of `X$isra$N` is compared with `X` of the reference by the same levels (including list-access and
    same-effects) and is a deviation if it fails; a plain `X` kept in the candidate is compared too (none
    here).
  - **Docs:** `roadmap.md` (new), `dependencies.md` (`gen_deps_doc.py write`; by hand §1 and §4 totals,
    §5.6 notes, §10 per-model totals after 2a.4), `preferences.md` §2, §7, `notes.md` status; P1–P8;
    F24–F26; `CLAUDE.md` stage line. `ble.md` not changed (it describes production).
  - **Clock test (2a.4.x, all three models):**
    - Before flashing, on the current test build: change from its default at least one preference of
      every type and every layer — u8 (a color, `dafHayomi`, `dateFormat`, layout), i8 `timezone`, i16
      `nz_height`, double `nz_lat` / `nz_long` (custom place, `ofek` 0), u16 an interval, String
      `textPlace` (BLE WRITE) — and one text; not `bt`. Photograph the registers screen (value / default)
      and note the SYNC list.
    - After flashing: all values kept; the registers screen identical to the photo (defaults now read from
      flash); SYNC returns the same list.
    - BLE READ of one preference per type (u8, i8, i16, u16, double, String): same value and type code.
    - BLE WRITE: `shita` 10 → INVALID_VALUE, a valid value is applied at once; `ofek` 95 → INVALID_VALUE, a
      valid value is applied; `zeetCochavim` 29 → INVALID_VALUE; wrong type → TYPE_MISMATCH; unknown key →
      INVALID_KEY; a PIN change works.
    - Texts (JC6416, JC6432): write, read, swap, delete with shift, count. JC4020: by key with
      `PREF_OP_WRITE` (F3).
    - Change a preference from the menu, reboot: kept.
    - "Reset settings", reboot: **SYNC returns 0 indexes** (all 75 defaults checked through the table), the
      registers screen shows value = default, texts kept. "Reset texts": texts empty, settings kept. "Reset
      all".
    - JC6432: `colorYom` / `colorParasha` default 1 on the registers screen; JC6416 / JC4020: 6.
    - OTA from the app to the same build succeeds; a few hours of normal use, BLE connect / disconnect.
- **2a.4.x** (all models) — clock test of 2a.4, by the owner, on the commit builds (`db59120`, byte-identical
  to the verified candidates): **passed** on JC6416, JC4020 and JC6432.
  - JC6416: before flashing (on the heap reference build, HEAD before 2a.4) 12 preferences of all six types
    (u8, i8, i16, u16, double, String) were changed from their defaults. After flashing, SYNC returned the
    same 12 indexes, and all 12 READ answers were byte-identical before and after (checked in the app log).
    The registers screen was identical, including the 12 red cells (the comparison with the defaults, now
    read from flash). Texts, a change from the menu, the resets (SYNC count = 0 after "Reset settings") and
    OTA: correct.
  - JC4020, JC6432: the registers screen identical before and after flashing; texts, resets and OTA correct.
    JC6432: the default of `colorYom` and `colorParasha` is 1.
  - Skipped (owner's decision): the BLE WRITE of invalid values (the `shita` / `ofek` / zeet range checks,
    type mismatch, unknown key). Reason: the `CoreService` source did not change, `handlePref` was classified
    by flash_check with the same effects (list-access), and a valid write passed.
  - 2a.4 is closed. The next step is set by the owner.

### Stage 2b — preference write and apply

- **2b — plan** (approved by the owner on 25.11.2026, with the changes below; read-only mapping and
  questions before it, in the same session). Goal of part 1 (2b.1–2b.2): infrastructure only. One write
  entry in the registry, checks registered by the owning layer, derivations, and the success screen moved
  out of the BLE callback. No user-visible change except the documented exceptions. From BLE, only `ofek`
  and `shita` apply, as today.
  - **Owner's decisions:**
    1. **"Always" flag for `ofek` and `shita`:** when set, the derivation and the apply run even if the value
       did not change; the NVS save still happens only on a change. Reason: today both apply unconditionally,
       from the menu and from BLE. The same `shita` resets the 12 methods (`setDefault`). The same city
       rewrites `nerot`, `homa`, `nz_hul` and `hul`. `ofek` = 0 when it is already 0 applies the custom place,
       and the app's place group ends with it.
    2. **BLE saves only on a change, from 2b.1 on.** Effect: a write of a value equal to the one in RAM does
       not create or rewrite the NVS key. SYNC is not affected (it compares RAM with the default,
       `hasChangedFromDefault`), and nothing reads key existence in `clk`. Recorded with P5.
    3. **F28 is fixed in 2b.2** as a documented exception, by the fixed apply order (writes and derivation
       first, `initPlace` after them).
    4. **No mutex in part 1** (2b.2 below: the computation stays in the writer's context).
    5. **`nz_hul` → `hul` is deferred** (P15).
  - **Names:** the entry point is `UserPreferences::write` / `writeBytes` (the registry). `Preferences` is the
    ESP32 NVS class (`UserPreferences::prefs`). New code in `Preferences/` includes no DB, Logic or FreeRTOS
    header: `tools/prefs_contract.py` compiles it against host stubs. Links outward are function pointers
    registered at init.
  - **2b.0** (docs): this plan, P10–P15, F28, the role of `updateState` (`preferences.md` §6.7), the
    `roadmap.md` 2b section.
  - **2b.1** — one write entry, `decode`, registered checks; BLE goes through them:
    - `UserPref<T>::decode` (replaces `fromBytes`; does not write `_value`). `UserPreferences::write<T>` and
      `writeBytes` with a result: decode, then the registered check, then `setValue` (save only on a change).
      A table of checks that the owning layer registers: Place (`ofek` < `numOfOfeks`) and Shita (`shita` <
      `numOfShitot`; the four zeet keys ≤ `numOfZeetCochavin`, 0 accepted as today, P8). The six existing
      checks move as they are, not broadened.
    - `handlePref`, `PREF_OP_WRITE`: steps up to the type check unchanged, so the order of error codes is
      kept (`INVALID_PAYLOAD`, `INVALID_KEY`, `TYPE_MISMATCH`, then `INVALID_VALUE`). The range checks,
      `fromBytes` and `save` are replaced by `writeBytes`. The apply of `ofek` / `shita` (`getIndex() == 6 /
      4`) stays in the callback for now, unconditional as today.
    - Files per model: `Preferences/UserPreferences.h/.cpp`, `BLE/CoreService.cpp`, `DB/Place.cpp`,
      `DB/Shita.cpp/.h` (registration), `main.cpp` (one registration call, before `initBluetooth`).
    - Behavior: identical, except decision 2 (NVS content for an unchanged value) and the serial lines of
      `setValue` on BLE writes.
    - Verification: `pio run` for every env, no new warnings; `prefs_contract.py check` unchanged; a new tool
      `tools/prefs_write_test.py` (same stub harness; boundaries of the six keys, short lengths per type,
      String with and without `\0`, negative `I8` / `I16`, `double`, unchanged value not saved);
      `count_deps --compare` (expected: BLE → DB edges removed, DB → Preferences added) and `gen_deps_doc`;
      contract strings; `git ls-files --eol`; bin size and RAM. `flash_check` does not apply (intended logic
      change); its categories are reported for information.
    - Clock test (app): `shita` 9 OK, 10 rejected; the last `ofek` OK, the next rejected; zeet 0 and 28 OK, 29
      rejected; unknown key; wrong type; `pin`; negative `nz_lat`, `nz_height` and `timezone`; long
      `textPlace`; the intervals; SYNC after writing a default value; city and shita selection behave as
      today.
    - Commits: the tool first (`2b.1a: prefs_write_test (tools)`), then `2b.1: single write entry for BLE
      (<model>)` per model with a path, then docs.
    - **Stop after 2b.1** for the owner's clock test. With the stop, the detailed 2b.2 plan (files, behavior
      changes, verification, clock tests) is sent for approval before execution.
  - **2b.2** — derivations, apply and feedback (owner's change: **no mutex; the computation stays in the
    writer's context, only the feedback moves to `loop`**). Reason: a mutex is needed only if the computation
    (`initPlace`, `configStates`, `setDefault`) runs in `loop` while the callback keeps writing preferences,
    `String` among them, in another task. In part 1 only `ofek` and `shita` apply, and each is a single write
    or the last one in a group, so merging the apply into one round gains nothing now.
    - **BLE (`handlePref`):** `writeBytes` → check → write (only on a change) → the registered derivation
      (on a change, or always for the flagged keys) → the apply through a function that Logic registers. It
      runs the marked apply classes in a fixed order, place (`initPlace`) → config (`configStates`) → day
      (`updateDayValues`), and then `sendOk`. All of this in the callback, with the swap to `updateState`
      only during the computation, and no message. (Today `sendOk` comes before the apply and the message;
      the EVT will come after the computation.)
    - **Menu (`okAction`):** `write` → the apply at once, by the same code → the feedback at once →
      `showStateScreen`. The order stays as today: write, apply, message, next screen.
    - **Feedback from BLE:** the apply marks a feedback kind and a time; `loop` shows one screen after a quiet
      period (`PREF_APPLY_QUIET_MS` = 600), for the longest duration among the events collected, then
      `currentState->showStateScreen()`. The mark is a small datum (kind + time) protected by `portMUX`, the
      only protection needed. The kind carries a message id (city and shita: "...ohbnz ifsgn"; custom place:
      "...ohbuwb ifsgn"), and the `ofek` = 0 apply keeps `globalchangedOfek = false`.
    - **Derivations registered by the owning layer:** `ofek` ≠ 0 → `nerot`, `homa`, `nz_hul`, `hul` from the
      city (`hul` written directly, as today); `shita` → `Shita::setDefault` (its writes stay on `operator=`).
      `ofek` = 0 has no derivation; the coordinate editors keep writing `ofek = 0` themselves.
    - **Out of `handlePref`:** `getIndex() == 4 / 6` and the `bl.*` calls of the preference path (P2). BLE
      knows only `UserPreferences` and the registered function.
    - **Editors moved to the entry point:** `ShitaState::okAction`, `SetOfekState::okAction`,
      `SetLon/LatCustomState::menuAction`, `SetGova/TimeZoneCustomState::okAction` (they mark place, config
      and day directly, without `applyClass`, temporary, P10), `SetHoma/HulCustomState::okAction` (write
      only). `ShitaState::setShita` and both `printUpdateSucc` are dismantled.
    - **Not changed in part 1:** `EdotChabad` (P14), the `initPlace` fallback (raw `operator=`; to the
      load-time check in 2b.3), the other editors, the TEXT, AUTH, TIME, SYS and `pin` paths, load and resets.
    - **Expected exceptions:** the write response of `ofek` / `shita` comes without waiting for the message;
      the BLE success screen comes about 0.6 s later, from `loop`; for a city the message comes after the
      apply (today before it); F28 fixed.
    - **Clock tests requested by the owner in addition:** overlapping events (an app write while a menu
      feedback is shown, and the reverse: no event lost, no two screens overlapping); the app's place group
      (no partial data drawn during the computation, the clock shows as usual during the quiet period until
      the feedback screen); a large clock (JC6416 or JC6432): the area outside the message screen is not
      updated during the feedback screen.
  - **2b.3** — the enforcement matrix (`roadmap.md` (א), (ב)). A separate stage, planned after the clock test
    of 2b.2. Outline: the final range table for the owner (P1, P3, P4, P8, P9; array-derived bounds linked
    to the owning layer), a contract step for the new `INVALID_VALUE` answers; `validate` from the table's
    `range` for every preference; load-time correction (writes NVS on field clocks with garbage); last
    protection (F27); `textInputN` through `PREF_OP_WRITE` (the width check registered by Logic, or rejected
    by key; contract decision).
  - **Roadmap:** prepares the enforcement matrix (the check entry point), a uniform BLE layer (`handlePref`
    without `bl.*`, `getIndex` or DB constants), the actions mechanism and SYNC by schema. Blocks nothing; the
    NVS split is not affected (`write` uses the preference's own `prefs` instance).
- **2b.0** (docs) — this plan; P5 note, P10–P15; F28; `preferences.md` §6.7 (`updateState`) and the §6.4
  and §9.9 pointers; `roadmap.md` 2b section; `CLAUDE.md` stage line. No code changed.
- **2b.1** (all models) — one write entry in the registry, checks registered by the owning layer; BLE goes
  through them. Commits: `d8b6bd6` (tool), `e395cf4` (JC6416), `39f0c95` (JC4020), `fbff5ed` (JC6432), then
  this docs commit. The change is identical in the three models (the `+`/`-` lines of the three diffs are
  byte-identical).
  - **Registry** (`Preferences/UserPreferences.h/.cpp`): `UserPref<T>::decode(data, length, out)` replaces
    `fromBytes` (same body, writes `out`, not `_value`). `PrefWriteResult` (`PW_CHANGED`, `PW_UNCHANGED`,
    `PW_BAD_BYTES`, `PW_REJECTED`). `UserPreferences::registerCheck<T>(pref, fn)`, `write<T>(pref, value)`
    (every registered check of the preference, then `setValue`; the value parameter is not deduced, so
    `write(pref, 4)` compiles) and `writeBytes(UserPrefBase &, data, length)` (through the protected virtual
    `decodeAndWrite`, which decodes and calls `write`). Check table: 8 entries (6 used), function pointers
    stored type-erased and cast back to `bool (*)(const T &)` in `write<T>`; zero-initialized, filled at
    init. No new include in `Preferences/`.
  - **Checks**, moved as they were: `ofekInRange` (`DB/Place.cpp`, `value < numOfOfeks`), `shitaInRange`
    (`value < numOfShitot`) and `zeetInRange` (`value <= numOfZeetCochavin`, 0 accepted, P8) for the four
    zeet keys (`DB/Shita.cpp`). `registerPlaceChecks()` / `registerShitaChecks()` (declared in `Place.h` /
    `Shita.h`), called from `setup` before `initBluetooth()`.
  - **`handlePref`, `PREF_OP_WRITE`:** up to the type check unchanged; then `userPreferences.writeBytes`,
    `PW_BAD_BYTES` / `PW_REJECTED` → `CORE_ERR_INVALID_VALUE` (the old range check and `fromBytes` failure
    gave the same code, so the error order is kept). The `ofek` / `shita` apply (`getIndex() == 6 / 4`) stays
    in the callback, unconditional. `#include "Preferences/DataPrefs.h"` and `extern int numOfOfeks` removed
    from `CoreService.cpp` (they served only the old check).
  - **Deviations from the plan text (form only):** the plan named `DB/Place.cpp`, `DB/Shita.cpp/.h` and "one
    registration call" in `main.cpp`. Done: one declaration line in `DB/Place.h` as well, and two calls in
    `main.cpp`, one per owning unit, so that each unit registers its own checks and neither needs the other.
  - **Behavior:** identical, except decision 2 (a BLE write of the value in RAM does not save, so it no longer
    creates a missing NVS key) and the serial lines of `setValue` on BLE writes ("Updating …" / "No change
    for …"). `isModified` is now set on a BLE change (it has no reader).
  - **Verification** (reference: builds of HEAD `68e8fc8` before editing; `SOURCE_DATE_EPOCH=1763337600` in
    every build):

    | Model | `firmware.bin` | RAM | Compiler warnings |
    |---|---|---|---|
    | JC6416 | 2,056,912 → 2,059,104 (+2,192) | 59,012 → 59,084 | 0 |
    | JC4020 | 2,051,664 → 2,053,728 (+2,064) | 59,052 → 59,116 | 0 |
    | JC6432 | 2,068,384 → 2,070,480 (+2,096) | 59,772 → 59,836 | 0 |

    - The flash growth is the six `write<T>` / `decodeAndWrite` instantiations (each with an inlined
      `setValue` and its serial prints). The image fits the OTA slot (31.3% / 31.2% / 31.5%).
    - `prefs_contract.py check`: OK in all three (no preference, key, index, type, default or load-order
      change).
    - `prefs_write_test.py`: source check PASS and 49/49 cases PASS in all three (all 125 defaults written
      back: `UNCHANGED`, no put; the six checks at their boundaries; short lengths per type; negative `I8` /
      `I16`; `double`; String with and without `\0`, cut at `\0`, 70 bytes; a text slot). The mutation run
      of the tool was done after the stop, with the owner's approval (2b.1.x below).
    - `count_deps --compare` (tree of `68e8fc8`), the same in all three: removed `CoreService → DB/Place`
      (2), `→ DB/Shita` (2), `→ DataPrefs` (4); added `main → DB/Shita` (1); `CoreService → UserPreferences`
      5 → 9; `DB/Shita → DataPrefs` +5, `→ UserPreferences` +5; `DB/Place → DataPrefs` +1, `→ UserPreferences`
      +1; `main → DB/Place` 1 → 2. Include edge removed: `CoreService → DataPrefs`. Totals: JC6416 418 /
      7,454, JC4020 389 / 7,414, JC6432 436 / 8,170. Consumer sums 784 / 820 / 847 → 796 / 832 / 859 (+12:
      layers +2, `UserPreferences` +10). `gen_deps_doc.py check` failed as expected (§3 `BLE → DB`); `write`
      and the hand-written parts (§1 and §4 totals, §3 graph and threshold table, the notes on BLE and DB,
      the per-model totals after 2b.1) in this commit, then OK.
    - flash_check (information only; intended logic change): JC6416 15 size-changed functions (alignment 3,
      same-effects 7, manual 5), JC4020 11 (3 / 3 / 5), JC6432 10 (3 / 2 / 5). Manual, in all three:
      `CoreCallbacks::onWrite` (`handlePref`) and `setup()` (intended), and `Shita::alotMethods`,
      `soztMgaMethods`, `zeetCochavimMethods`, whose only difference is the callee
      `Shita::calcTimeZmaniot…$constprop$4` → `$constprop$5` (GCC clone numbering, shifted by the new
      functions in `Shita.cpp`); the clone body is identical (32 instructions, call targets masked).
      `nm`: removed `fromBytes` ×6 and the old clone name; added `write<T>` ×6, `decodeAndWrite` ×6,
      `registerCheck<uint8_t>`, `checks`, `numChecks`, `ofekInRange`, `shitaInRange`, `zeetInRange`,
      `registerPlaceChecks`, `registerShitaChecks`, the new clone name. Nothing else.
    - Contract strings: no UUID, `LEDHAARETS`, namespace or `prefs.begin` line in any diff. `git ls-files
      --eol`: the 24 edited files `w/crlf`; the new tool files LF, as the other tools.
  - **Docs:** `dependencies.md` (above), `preferences.md` §6 table and §6.4, a pointer in `notes.md` (2a.3,
    the order of the checks), `CLAUDE.md` stage line.
  - **Clock test (2b.1.x):** by the owner, on the commit builds; the list was sent with the stop. Then the
    detailed 2b.2 plan for approval.
- **2b.1.x** (all models) — clock test of 2b.1, by the owner: **passed**. Two remarks, neither in the
  firmware: the app keeps `homa` / `hul` on after a reset of the clock's preferences and a reconnect (AF1,
  app side, for information); saving the app's zmanim tab shows no success screen and does not apply at once,
  as in the field version (recorded in P10: the first candidate).
  - **Mutation run of `prefs_write_test.py`** (owner's approval; JC6416, on a scratch copy of `tools/` and
    `JC6416/src`, edited with the editor tool, one mutation at a time, restored before the next):
    1. `setValue` saves also when the value is unchanged: detected, 5 cases FAIL (`shita same again`, `ofek 0
       again`, `double same again`, `String without \0, same`, and the round trip of all 125 defaults); exit 1.
    2. `zeetInRange` with `<` instead of `<=` in `DB/Shita.cpp`: detected by the source check only (the
       boundary cases run the tool's copy of the check, by design); exit 1.
    3. `UserPreferences::write` ignores the result of the checks: detected, 13 cases FAIL (every rejected
       boundary of `shita`, `ofek` and the four zeet keys, and the cases after them); exit 1.
  - **Owner's approval of the detailed 2b.2 plan** (sent with the stop), with additions: in one quiet window
    with a city and a custom place, the last message wins; `servicePrefFeedback` shows nothing while
    `currentState == &bl.updateState` (OTA, before init, during the computation) and keeps the mark until the
    state changes; a menu message while BLE feedback is pending: implementer's choice, with the reason in the
    report; clock tests add the app's content and zmanim tabs as a regression (no success screen, as today);
    measure `configStates` and `initPlace` per model (micros in the log), to decide whether P10 for the
    zmanim group can apply in the writer's context (13 `configStates` in one save) or needs the merge in
    `loop` first. After 2b.2: the owner decides between 2b.3 and P10 for the zmanim group.
- **2b.2** (all models) — registered derivations, apply in a fixed order in the writer's context, the BLE
  success screen from `loop`; `ofek` and `shita` only. Commits: `ca712f7` (tool), `3f41cb6` (JC6416),
  `e3ac557` (JC4020), `87e43e7` (JC6432), then this docs commit. The change is identical in the three models
  (the `+`/`-` lines of the three diffs are byte-identical).
  - **Registry** (`Preferences/UserPreferences.h/.cpp`): `PrefApplyClass` (`PA_PLACE`, `PA_CONFIG`, `PA_DAY`),
    `PrefFeedback` (`PF_NONE`, `PF_ZMANIM`, `PF_CUSTOM_PLACE`, ids only), `PrefOrigin` (`PO_MENU`, `PO_BLE`).
    `registerAction(pref, derive, classes, always)` (4-entry table, 2 used), `registerApplier(fn)`.
    `writeAndApply<T>` / `writeBytesAndApply` = `write` / `writeBytes`, then, for an accepted value that
    changed or whose action is "always", the derivation and then the applier with the action's classes, the
    derivation's feedback and the origin. `write` / `writeBytes` stay as in 2b.1 (no derivation, no apply).
    No new include in `Preferences/`.
  - **Derivations, registered by the owning layer:** `ofekDerive` (`DB/Place.cpp`, moved from
    `SetOfekState::printUpdateSucc`: a city writes `nerot`, `homa`, `nz_hul`, `hul` with `operator=`; 0
    returns the custom-place feedback and writes nothing), classes place + config + day, always;
    `shitaDerive` (`DB/Shita.cpp`, moved from `ShitaState::setShita`: `setDefault`, its writes on
    `operator=`), classes config + day, always. `registerPlaceChecks` / `registerShitaChecks` renamed
    `registerPlacePrefs` / `registerShitaPrefs` (checks and action).
  - **Applier** (`Logic::applyPrefs`, registered in `Logic::init`): from BLE swaps `currentState` to
    `bl.updateState` during the computation only; `initPlace()` → `bl.configStates()` →
    `mainState.updateDayValues = true`; the custom place clears `globalchangedOfek`. Menu: the message at
    once (`printMessages`, default 1,000 ms), and it clears a pending BLE feedback. BLE: a mark (kind, time,
    longest duration) under a `portMUX`, the only shared datum; the last kind wins (owner's decision).
    `Logic::servicePrefFeedback`, first in `loop`: nothing while `currentState` is `updateState` or null (the
    mark is kept); after `PREF_APPLY_QUIET_MS` = 600 without a new mark, one screen, then
    `currentState->showStateScreen()`.
  - **Menu message while a BLE feedback is pending (owner left it to the implementer): one screen.** The menu
    message swallows the pending BLE feedback. Reason: the menu apply runs after the BLE apply, so its
    message describes the final state; the BLE feedback shown after it would be older and out of order (for
    example "zmanim updated" for a city after the menu set a custom place). It is the same rule as "the last
    message wins" inside a quiet window. The BLE change itself is applied in both cases; only its screen is
    merged. A BLE write that arrives during the menu message gets its own screen after it.
  - **Measurement** (owner's addition 5): `Logic::applyPrefs` prints `apply: initPlace N us` and `apply:
    configStates N us` to the serial log (`micros`), for every apply from the menu and from BLE. To be read on
    the owner's clocks; they decide whether P10 for the zmanim group (13 `configStates` in one save) can
    apply in the writer's context. The prints stay until the owner decides; their removal is a later step.
  - **`handlePref`:** `writeBytesAndApply(*pref, valueStart, valueLen, PO_BLE)`, then `sendOk`. The
    `getIndex() == 6 / 4` blocks, `bl.setOfekState` / `bl.setCustomState` / `bl.shitaState` and the
    `currentState` swap are gone (P2 done).
  - **Editors:** `ShitaState::okAction`, `SetOfekState::okAction` → `writeAndApply(…, PO_MENU)`;
    `SetLon/LatCustomState::menuAction` → `write(nz_long / nz_lat)`, then `writeAndApply(ofek, 0, PO_MENU)`;
    `SetGova/TimeZoneCustomState::okAction` → `write`, then `Logic::applyPrefs(place | config | day,
    PF_NONE, PO_MENU)` directly, no message (temporary, P10); `SetHoma/HulCustomState::okAction` → `write`
    only. `ShitaState::setShita`, `SetOfekState::printUpdateSucc` and `SetCustomState::printUpdateSucc`
    removed (`SetCustomState` stays, empty: the base of the two coordinate editors).
  - **Behavior changes (documented exceptions of the plan):** the BLE write response of `ofek` / `shita` comes
    after the computation and without the message (before 2b.2: before the apply); the BLE success screen
    comes about 0.6 s after the last write, from `loop`, one per group; for a city the message comes after
    the apply, from the menu as well (before: first); F28 fixed (custom place from the menu while a city is
    selected: `initPlace` runs after `ofek` = 0).
  - **Found while implementing (a consequence of the approved design, for the owner):**
    1. **The custom place in the city list.** `SetOfekState` lists `places[0]` (the custom place) as entry 0.
       Choosing it in the menu now goes the `ofek` = 0 way, as from BLE: no derivation, the "custom place"
       message, `globalchangedOfek` cleared. Before: the city path, so `nerot`, `homa`, `nz_hul` and `hul`
       were rewritten from `places[0]`, and the message was "zmanim". `places[0]` is built from those same
       preferences at the last `initPlace`, so the rewrite changed nothing, except after `homa` or `nz_hul`
       was toggled in the menu without an `initPlace` (P11): then the old value came back. That revert no
       longer happens. If the owner wants the old behavior, the derivation can treat the menu origin
       differently (a small change in `ofekDerive` and its signature).
    2. **The city's `nz_hul` / `hul` are written before `initPlace`** (before: after it). `initPlace` builds
       `places[0]` from `nz_hul`, so while a city is active `places[0].hul` now follows the city at once; it is
       rebuilt at every `initPlace` and is not the active place, so nothing visible.
  - **Verification** (reference: the 2b.1 builds, same sources as HEAD `edaea7b`; `SOURCE_DATE_EPOCH=1763337600`):

    | Model | `firmware.bin` | RAM | Compiler warnings |
    |---|---|---|---|
    | JC6416 | 2,059,104 → 2,059,280 (+176) | 59,084 → 59,148 | 0 |
    | JC4020 | 2,053,728 → 2,053,904 (+176) | 59,116 → 59,180 | 0 |
    | JC6432 | 2,070,480 → 2,070,688 (+208) | 59,836 → 59,908 | 0 |

    - `prefs_contract.py check`: OK in all three.
    - `prefs_write_test.py` (extended, `ca712f7`): source check PASS, 64/64 PASS in all three (the 2b.1 cases;
      write / writeBytes never derive or apply; the action rules: on a change or always, never on a rejected
      or bad write, derivation before the applier, the classes, the feedback and the origin; a key without
      an action; "not always" on an unchanged value).
    - `count_deps --compare` (tree of `edaea7b`), the same in all three: removed `CoreService →
      States/ShitaState` (1), `→ States/OfekState` (2), `States/OfekState → Screens/messageScreen` (2),
      `States/ShitaState → Screens/messageScreen` (1); added `Logic → UserPreferences` (24), `Logic →
      Screens/messageScreen` (2), `Logic → States/OfekState` (2, `globalchangedOfek`); `CoreService →
      States/State` 28 → 18, `CoreService → Logic` 13 → 8, `States/OfekState → UserPreferences` 2 → 28,
      `DB/Place → DataPrefs` 14 → 22, `DB/Place → UserPreferences` 3 → 10, `DB/Shita → UserPreferences`
      7 → 12. Totals: JC6416 418 / 7,454 → 417 / 7,488; JC4020 389 / 7,414 → 388 / 7,448; JC6432 436 /
      8,170 → 435 / 8,204. Consumer sums 796 / 832 / 859 → 861 / 897 / 924 (+65, all `UserPreferences`;
      the layers unchanged). `gen_deps_doc.py check` failed as expected (§3 graph: `main → Logic` 10 crosses
      the threshold); `write` and the hand-written parts in this commit, then OK.
    - flash_check (information only; intended change): JC6416 13 size-changed functions (alignment 1, manual
      12), JC4020 15 (alignment 1, same-effects 2, manual 12), JC6432 13 (alignment 1, manual 12). Manual, in
      all three: the edited functions (`CoreCallbacks::onWrite`, `Logic::init`, `loop`, the nine editors) and
      `initPlace()`, whose only difference is that the `setValue<uint8_t>` of its `ofek` fallback is now an
      out-of-line call instead of inlined (Place.cpp has more call sites). `nm`: removed `setShita`, both
      `printUpdateSucc`, `register*Checks`, the out-of-line `UserPref<double>::setValue` (now inlined);
      added `Logic::applyPrefs`, `Logic::servicePrefFeedback`, `UserPreferences::actions` / `numActions` /
      `applier` / `registerAction` / `applyAfterWrite`, `writeAndApply<uint8_t>`, `ofekDerive`, `shitaDerive`,
      `showPrefFeedback`, the four feedback statics, `register*Prefs`. Nothing else.
    - grep: no `getIndex() ==`, `bl.shitaState`, `bl.setOfekState`, `bl.setCustomState`, `printUpdateSucc` or
      `setShita()` of `ShitaState` left in the code. Contract strings: no UUID, `LEDHAARETS`, namespace or
      `prefs.begin` line in any diff. `git ls-files --eol`: the 39 edited source files `w/crlf`; the tool files
      LF.
  - **Docs:** `preferences.md` §4 (the `shita` row), §5 (writes from the domain), §6.1–6.4, §6.6 (`shita`
    from the app), §6.7; `dependencies.md` (above, and the notes on BLE, DB and the settings states); F28 removed
    (fixed; text in git at `edaea7b`); P2 done; `CLAUDE.md` stage line.
  - **Clock test (2b.2.x):** by the owner, on the commit builds; the list was sent with the stop.
- **2b.2.x** (owner's clocks) — clock test of 2b.2: **passed**. Tested: `shita` and a city from the app; the
  app's place group (from a city to the custom place, and sending it again while `ofek` = 0, through the
  "always" flag); the menu (a shita, the same city again, F28); saving the content tab; OTA; power off and on
  with SYNC.
  - **Measurements** (serial, `apply: … us`): JC6416 `initPlace` 34–54 µs, `configStates` 3,719–3,931 µs.
  - **Conclusion for P10 (owner):** `configStates` takes about 4 ms, so saving the zmanim group (13 writes) is
    about 50 ms inside the callback, which is acceptable. The merge in `loop` is not needed for that group.
  - **Entry 0 of the city list** (custom place, "found while implementing" 1 of 2b.2): the new behavior is
    accepted (the custom-place way, no derivation).
  - **How the derivations write** (checked for the owner's decision 2 below): `ofekDerive` and
    `Shita::setDefault` (through `shitaDerive`) write with `operator=`, that is `setValue` only: no check, no
    derivation, no apply and no message. Already as decided.
  - App side, for information: AF1b (the tabs load their values only in `initState`) and AF2 (`nz_hul` = 1
    abroad means the US DST dates).
  - Owner's design decisions after 2b.2 ("Decisions": the uniform preference table; a derived write is
    `setValue` only), also in `roadmap.md` (2b section), and a new roadmap entry by the owner (diagnostics and
    support in three tracks, Later; `1896d32`). The next task: a read-only mapping for the uniform table,
    stopped for the owner's approval.
- **Uniform-table mapping** (docs, `f8b153f`) — read-only mapping and a proposed plan in
  `docs/architecture/pref-table-mapping.md` (draft); F29 and P16 recorded. **Owner's decisions on it**
  (29.11.2026): "Decisions" ("The uniform table after the mapping", "Preference feedback", "The place
  model"); P10, P11, P15, P16 and F29 updated; app tasks in AF3; `preferences.md` §6.6 (`bt`). Where §4 of
  the mapping differs, these decisions replace it. Next: a format for the decisions page (one row per
  preference, per model), with the zmanim group as a sample, for the owner's approval before the page is
  filled.
- **Decisions page** (docs) — `docs/architecture/pref-decisions.md` (draft, for the owner's review): one row
  per preference and model, in the format the owner approved (identical rows merged, one models column, the
  column "where the value is read" before the proposed apply, one table per group, Hebrew). **Owner's
  decisions** (30.11.2026): `bt` without special protection ("Decisions", "The uniform table after the
  mapping"); feedback by the row's field only ("Preference feedback"); the preview mechanism, chosen per
  preference in the page (P16; the principle of 29.11.2026 removed); app tasks added to AF3. Found while
  filling it: F30, F31, F32 (handled separately), F33; `showIsraeli` added to P11; a check under "The place
  model" (`getZriha`); a correction in `pref-table-mapping.md` §1.5 (`upLine`). Next: the owner's review of
  the page row by row, on the desired behavior.

### שדרוג שרשרת הכלים (שינוי חוזה 7; ענף `toolchain-upgrade`)

החלטות הבעלים: "Decisions", "שדרוג שרשרת הכלים". פירוט טכני, בדיקות התאימות, בסיס האזהרות, מדידת הזיכרון
ומטריצת בדיקות השעון: `docs/toolchain.md`.

- **שלב A** (אבחון, בלי commit): בנייה של שלושת הדגמים עם שינוי ב-`platformio.ini` בלבד. ארבע שבירות: נתיב
  יחסי לגופן של GFX ב-`.pio/libdeps` (`Text.h`), `mbedtls/md5.h` שלא קיים ב-IDF 6 (`BLE/OtaProtocol.cpp`),
  `esp_efuse_mac_get_default` בלי `esp_mac.h` (`BLE/CoreService.cpp`, `Screens/VersionScreen.cpp`), והבנאי של
  `VirtualMatrixPanel_T` ב-HUB75 3.1 (JC6432 `Display.cpp`). בדיקות קריאה בלבד לפני U1 (SRAM1 כ-IRAM, תאימות
  ה-bootloader הישן, סימון האפליקציה כתקינה, `spi_flash_mode`): כולן עברו (`toolchain.md` §2).
- **U1** (`f2fef63` JC6416, `7847080` JC4020, `9d72fc3` JC6432): שלושת תיקוני ה-include, תקפים בשתי שרשראות
  הכלים; הבנייה נשארה על 6.12.0. ניטרלי בבינארי על 6.12.0 מול ייחוס שנבנה לפני הצעד. להודעות ה-commit של U1
  אין שורה ריקה אחרי הכותרת; הבעלים החליט להשאיר אותן.
- **U2** (`908fc10` JC6416, `68ed194` JC4020, `a0448d0` JC6432): `platformio.ini` (הפלטפורמה, `lib_deps`,
  הסרת `platform_packages` והדגלים המתים של התקן), ובנאי `VirtualMatrixPanel_T` ב-JC6432 `Display.cpp` (מקבל
  את `dma_display` בבנאי, במקום `setDisplay`). 0 שגיאות בשלושתם; גדלים ו-RAM ב-`toolchain.md` §3; טבלת
  המחיצות זהה; `esp_app_desc_t` תקין (מודל וגרסה במקומם); `prefs_contract.py check` ו-`gen_deps_doc.py check`
  תקינים; מחרוזות החוזה (7 UUID, מפתחות NVS, `LEDHAARETS`) קיימות. ההבדלים בסמלים של הקוד שלנו מוסברים
  (מהקומפיילר החדש, לא משינוי קוד).
- **U4** (מדידת זיכרון, JC6432, 6.12.0 מול 9.0.0; הבעלים מדד ב-9.12.2026): עלייה על ה-bootloader הישן,
  NVS, תצוגה, ריצה של כ-4 שעות בלי דליפה, OTA מ-9.0.0 ומ-6.12.0, ואין rollback אחרי שתי הפעלות מחדש. כולם
  עברו. אחרי BLE פנויים 48,488 בתים לעומת 72,684 (הפרש של 24,196). הפירוק והמרווח ב-`toolchain.md` §7. נמצאו F40
  ו-F41.
- **U5** (`79a8197` JC6416, `37462eb` JC4020, `174b716` JC6432): F40. הוסרה הקריאה ל-`esp_task_wdt_reset()`
  ב-`OtaProtocol::_workerTaskLoop`, יחד עם `#include <esp_task_wdt.h>` שכבר לא בשימוש. ההתנהגות כמו ב-7.x,
  בלי השורה ב-serial (החלטת הבעלים, 9.12.2026).
  - אימות מול ייחוס שנבנה לפני הצעד: ב-`nm` רק `_workerTaskLoop` משתנה (0x19e → 0x19c), ובפירוק הוסרה רק
    הקריאה.
  - גודל ה-bin לא השתנה. אזהרות `OtaProtocol` זהות לבסיס.
  - המחרוזות, `prefs_contract.py check` ו-`gen_deps_doc.py check` תקינים.
  - בדיקת OTA בשעון: `toolchain.md` §8, בדיקה 7.
  - רישום ה-worker ב-watchdog: P22.
- **U4b** (`f1ba0c1`, `6ca8b01`, JC6432; פירוק 11KB הזיכרון שלא זוהו ב-U4, החלטת הבעלים 9.12.2026): env
  `esp32dev_debug` (`-D LH_DEBUG` ו-`-Wl,--wrap` על פונקציות הבסיס של ה-heap ב-IDF 6) ו-`src/Debug/MemProbe`,
  כולו מאחורי `LH_DEBUG`; הקריאות ב-`main.cpp` וב-`Display.cpp` בתוך `#ifdef`. בניית 6.12.0 להשוואה: עותק של
  `9d72fc3` עם אותם קבצים, מחוץ ל-repo (`C:\Users\yeuda\LedHaarets\measure\u4b\`, החלטת הבעלים).
  - אימות של `esp32dev` מול ייחוס שנבנה לפני הצעד (אותו `SOURCE_DATE_EPOCH`, בנייה נקייה): `compare_bins.py`
    "Only metadata differs", ה-ELF בלי debug זהה בבתים, `nm` זהה, bin ללא שינוי, 57 אזהרות = הבסיס (§6),
    `prefs_contract.py check` ו-`gen_deps_doc.py check` תקינים. `count_deps`: קשתות חדשות רק אל
    `Debug/MemProbe` (ועוד אחת של המנתח, `__attribute__`).
  - `6ca8b01`: הטבלאות הוגדלו (288 → 448, 96 → 128) אחרי שההרצה הראשונה התמלאה בחלון התצוגה; `esp32dev` זהה בבתים.
  - הבעלים מדד ב-10.12.2026. כל ה-11KB מוסברים, וגם כל הזיכרון התפוס: `toolchain.md` §7.1. עיקר הממצאים:
    עיגול ה-allocator ב-IDF 6 (1,803 בעלייה, 4,276 בתצוגה), ה-task `Tmr Svc` שלא קיימת ב-6.12.0 (4,448),
    PSA crypto (1,408). אין מה לכוונן בקוד שלנו בתוך ה-11KB; הכוונון בתצורת ה-framework: P23 (לא עכשיו).
    הצעה מחוץ ל-11KB: P24.
- **U3** (מסמכים): `toolchain.md` (חדש), חוזה 7 ובדיקה 1 ב-`CLAUDE.md`, פרק שרשרת הכלים ב-`baseline.md`,
  כאן: הרשומה הזו, "Decisions", "Planned for next production release", P18, P19, F36, F37, F38, ו-F39 (נמצא
  בסיווג האזהרות של JC6432).
- **מטריצת בדיקות השעון** (`toolchain.md` §8; הבעלים, 10.12.2026): JC6432 בסבב מלא, JC6416 ו-JC4020 בסבב
  מקוצר (הבדיקות שתלויות רק בקוד המשותף נבדקו על JC6432). עדיפות 1 סגורה בשלושת הדגמים; עברו גם 5, 7א, 8, 9.
- **הבא:** בדיקה 10 (ריצת לילה של JC6432), 2 ו-2א (OTA מ-7.03 ומ-6.x), 11 (צריבה בכבל); לפני 11 הצעד של `find_boot_app0` בכלי הבנייה (באישור
  הבעלים); דף הוראות המעבר לפרודקשן בסוף.
- **סגירה** (הבעלים, 10.12.2026; commit המסמכים האחרון בענף; הבעלים ממזג ל-`main`, merge רגיל):
  - המצב הסופי, הפתוחים וההחלטות: `toolchain.md` §9. ההחלטות גם כאן ב-"Decisions".
  - דף ההוראות להכנסת U1 לפרודקשן: `docs/production-u1.md`.
  - בדיקה 10 נדחתה. היא פתוחה ותנאי לפני פרסום של גרסה 8.
  - בדיקה 11 נוסחה מחדש ל-bootloader C, ונבדקת אחרי התיקון של כלי הבנייה (`toolchain.md` §9.4).
  - נמצא בתכנון הצעד בכלי: F42.
  - **תוצאות נוספות** (הבעלים, 10.12.2026; `toolchain.md` §8, "תוצאות"):
    - צריבה בכבל של התמונה החדשה עם A, B ו-C (JC6432 על LH0826): עברה. על C גם חזרה ל-7.11 עברה.
    - בדיקה 2א (JC4020, מ-6.20, עם A ועם C): עברה.
    - בדיקה 2 (JC4020, מ-7.03 עם ערכים שאינם ברירת המחדל): עברה.
    - 6.10 לא מקבל OTA, ויצא מהמטריצה.
    - נמצא: P25.
  - **פתוח:** בדיקה 10, ובדיקה 11 בנושא של כלי הבנייה (הפלט של הכלי). לא מוחקים עכשיו קבצים מ-`BuildTool`.

### Decisions

- **Flash check when the image is not identical** (owner's decision, 2a.3.3; applies to 2a.4 and
  later): a filter for surprises, not a proof of equivalence. Accepted categories and the
  "same-effects" rule as recorded in 2a.3.3. The proofs are the contract tool in both file orders,
  the moved source lines, `count_deps`, RAM and the clock test. Tool: `tools/flash_check.py`.
  Since 2a.4 also `meta-indirection`, `list-access`, `string-default`, `isra-clone` and `planned` for the
  definition sites, as defined in the 2a.4 entry. A new category still stops a step.
- **Preference ranges** (owner's decision, 2a.4): the range in the table is the domain that has meaning and
  that the code handles correctly, not the menu limit; `step` is information for the UI only. A range that
  is not known for certain from the code is `PR_OPEN`, with the reason recorded. The ranges of 2a.4 are a
  draft; their classification by enforcement layer is decided when 2b is planned. Every entry that is not
  `PR_OPEN` has a `static_assert` in its layer file that the default is in range, per model.
- **New generation after the refactor (major 8)** (owner's decision, after Sync 6; also in
  `CLAUDE.md`, with the contract rule):
  - App and firmware versions depend on each other, and the app forces updates. No BLE
    compatibility with old versions is needed.
  - Frozen, must stay compatible: the advertisement (`LEDHAARETS` + version), authentication, OTA
    and the partition table. The build must fit the existing slot. There is no update by cable.
  - NVS: on the first boot the firmware migrates. Texts, shita, location and eda carry over, the
    rest is reset, and a generation key is written. The migration is safe to run again. Before
    OTA the app keeps a backup of the same data, as a safety net, and guides the new setup with a
    wizard.
  - The app checks `MAX_SUPPORTED_FW_MAJOR` and shows an "app update required" banner. This check
    goes into the app before the new generation is released. Downgrade is not offered to users,
    only as a support action.
    Done: the check is in the app since 3.3.0, in the stores (Apple and Android) since 7.12.2026.
  - The legacy checks in the app and `docs/contracts/ble.md` §9 are removed when the new
    generation is released.
  - Until then, the current contract rule applies.
- **Writing a preference** (owner's decision, 2b plan): every write from BLE and from the editors moved
  in 2b goes through the registry entry point and saves only on a change; `ofek` and `shita` derive and
  apply always, even when the value is unchanged. Details: "2b — plan" above.
- **The uniform preference table** (owner's decision after 2b.2; design only, documented after 2b.2.x; the
  plan is a separate step):
  - Every preference has one row in a `const` table in flash: `{ pref, check, derive, apply, feedback,
    flags }`. Any field can be `nullptr`.
    - `check`: a check in addition to the range in the metadata table, for example a range that depends on
      the size of an array.
    - `derive`: the effect on other preferences.
    - `apply`: bringing the change into effect, with only the lines that concern this preference. (The
      heavy actions of the first version, PLACE / CONFIG / DAY / RESTART once at the end of the round,
      were dropped after the mapping: "The uniform table after the mapping", below.)
    - `feedback`: the kind of message.
    - `flags`: for example "always".
  - The functions and the rows live in Logic (for example `Logic/PrefHandlers/<group>Handlers.cpp`), one file
    per group of preferences.
    - Preferences knows only the shape of the row and a pointer to the list of tables, so
      `tools/prefs_contract.py` is not affected.
    - Defaults and ranges stay in the Preferences data, as today.
    - The table is `const`, without constructors, so that it sits in flash; checked with `nm`.
  - Goal: full control of every preference (a change to one touches only its row); fewer side effects, for
    example no full `configStates` for one row: `configStates` is broken up gradually into targeted actions.
  - One row for every preference, also when all its fields are empty. A tool checks that every preference has
    exactly one row.
- **A derived write is `setValue` only** (owner's decision after 2b.2):
  - `derive` writes other preferences with a plain assignment: no check, no further derivation, no apply and
    no message. The values come from internal tables and are valid.
  - The apply of the primary preference covers all the effects, including those of the preferences it
    derived. There are no chains, so no depth limit is needed.
  - Therefore the P10 item "`Shita::setDefault` must write through `write`" is removed.
  - Instead of a runtime check: `prefs_write_test.py` checks that every value in the internal tables
    (`places[]`, every shita in `setDefault`) is within the range of its preference.
  - Checked in the 2b.2 code (2b.2.x): `ofekDerive` and `Shita::setDefault` already write with
    `operator=` (`setValue`).
- **The uniform table after the mapping** (owner's decisions on `pref-table-mapping.md` §4, 29.11.2026):
  - The row is `{ pref, check, derive, apply, feedback, flags }`. No `heavy` field, and no action
    categories (PLACE / CONFIG / DAY / RESTART) in the definition. Shared helper functions are allowed,
    for code reuse, but not as a category in the definition.
  - `Logic::configStates` stays as it is, for its common use: setting everything once, for example at
    init. The `apply` of each preference holds only the lines that concern it (taken from `configStates`
    or from elsewhere) and does not call `configStates`. So the breakup of `configStates` (§4.4, 4d)
    does not wait for a separate step: it happens while the rows are written.
  - The menu and BLE behave the same. The flag `PH_BLE_APPLY` (§4.3) is dropped. The only difference is
    that the app can present the options more conveniently.
    - **`bt`: no special protection** (owner's decision, 30.11.2026; replaces the exception recorded on
      29.11.2026, under which a BLE write was to be rejected). Its row is the same as in the menu
      (`bleApplyState`). No flag and no new error code. The app does not show it (AF3). This is an
      interface rule, not a contract change. What a BLE write of 0 does today: F32. `preferences.md` §6.6.
  - Direct and derived writes:
    - A direct write, from the menu or from BLE, runs the `apply` of that preference.
    - A derived write (from `derive`) is `setValue` only (above).
    - The `apply` of the primary preference covers all the effects of the values it derived.
  - The 12 methods: each has its own `apply`, which recomputes the day times, without `setDefault`.
  - The place fields (height, longitude and the others) written directly: `apply` = rebuild `place` and
    compute the times. In the app's custom-place group (9 writes) the intermediate states are
    acceptable: they affect only the global `place`, not the times computation.
- **Preference feedback** (owner's decision, 29.11.2026):
  - One success screen, the same for every preference update. Time sync and firmware update, which are
    not preferences, get their own text.
  - The row's `feedback` field stays, as a decision per preference: show the success screen or not. The
    default is to show it. Some preferences show no screen even on a direct write, mostly visual ones,
    where the change is seen on the display at once. The decision per preference goes into the decisions
    page.
  - `derive` does not return a feedback kind (§4.1), since the screen is the same for all.
  - A failure, for any reason: a new error screen on the clock. When the action came from the app, the
    app shows an error as well.
  - The feedback follows only the row's `feedback` field, with no detection of the origin (menu or BLE)
    (30.11.2026). The app's behavior (apply at once or a save button, rate limiting on sliders) is decided
    in the app stage (AF3).
- **The place model** (redesign; owner's decision on the design, 29.11.2026; **done in production 7.11**,
  synced in Sync 8; what 7.11 implements is in the last items of this list):
  - The fields in NVS are the source of truth. `place` is always built from the fields.
  - The city list is a list of preset values:
    - Choosing a city (from the menu, from the app, or on the map when the place is identified as a city
      in the list) writes into the fields: latitude, longitude, height, time zone, `nz_hul`, `homa`,
      `nerot` and the place name.
    - On the map the list wins: when a city is identified, the list's data are used, which match the
      known calendars, and not the point chosen.
  - `ofek`: an index into the table of visible sunrise and sunset. Set by a choice from the list, or by
    the app's identification of the near area. 0 = astronomical computation.
  - `hul` is turned on and off by `nz_hul` on every change of place. A user who does not want it turns
    it off. This closes P15.
  - `shaonKaiz` is not affected by choosing a place. In automatic mode, the algorithm is chosen by the
    region.
  - Editing a field after choosing a city is the user's choice, and nothing intervenes. The only
    exception:
    - In the menu, editing the latitude or the longitude (not the height) resets `ofek` to 0 and the
      name to "custom" ("מותאם אישית").
    - In the app, a manual edit does not change `ofek`.
  - The place name (`textPlace`) is a field like the others: from the list, the city's name; from the
    app, the name from the map or a name the user edited; set by hand in the menu, "custom". In the
    menu's city list, entry 0 is shown with the stored name.
  - Field clocks need a one-time conversion: if `ofek` ≠ 0, the city's data are written into the
    fields. This is a contract change, and a topic of its own.
  - When: done in production 7.11 (Sync 8). Still open and separate: the change of `nz_hul` to a region
    (0 Israel, 1 USA, 2 Europe, and a region without daylight saving; AF2) and moving the visible table to
    the zmanim category.
  - What 7.11 implements (owner's decisions on the 7.11 plan):
    - `migratePlaceFields` in `setup`, before `initPlace` (F34): when `forceWrite` < 1 and `ofek` ≠ 0, the
      city's data are written into the fields (`writeCityToFields`), then `forceWrite` = 1. `forceWrite` is
      the data version (name kept, default 0); a reset of the preferences runs the conversion again; safe
      to run again, since `forceWrite` is written last.
    - `hul = nz_hul` only on a change of place: a city, and entry 0 (in the repo, both branches of
      `ofekDerive`). Not in the height and time zone editors (cancelled after the first plan).
    - A BLE write of a place field stays without apply, as before.
    - The menu lat / long editors write `textPlace` = default ("custom"); the app's manual edit still sends
      `ofek` = 0 in 7.11. The app task "a manual edit does not send `ofek` = 0" (AF3) waits for the firmware
      with the uniform table.
    - `getZriha` (`DayInfo::getZriha`, `getZriha(i)` in `MinhagState.cpp`, decisions page §9): no change.
      `ofek` still selects the tables, and `ofek` > 4 still means a city with only `luchotChai`.
- **`colorDown` in JC6416 / JC4020 — open** (owner, 3.12.2026, Sync 9): not added, not even as an unused row.
  Deferred to major 8 or to the "color per element" model (`display-elements-mapping.md` §6); until then the
  tables are as in production (JC6432 76 simple preferences, JC6416 / JC4020 75). Options and reasons: the
  Sync 9 entry ("Production ports").
- **The place rows** (owner, 3.12.2026; `pref-decisions.md` §1, the "החלטה" column; no code in this step):
  - `ofek`, `nz_lat` / `nz_long`, `nz_height` / `timezone`, `homa`: as proposed in the page. The height and
    time zone editors get the success screen (new there).
  - `nz_hul`: a direct write, from the menu and from BLE, is a change of place, so its row derives
    `hul` = `nz_hul` (`setValue` only); apply P, D, which covers `hul` too. This extends the 7.11 rule
    ("`hul` = `nz_hul` only on a change of place", "The place model"): until now a write of `nz_hul` alone
    did not touch `hul`. The menu editor (`SetHulCustomState`) stops writing `hul` itself.
  - `textPlace`: the exception is approved: apply = P only (builds `place`, no times computation).
  - Feedback: the rule of 30.11.2026 stays ("Preference feedback": by the row's field only, no detection of
    the origin). Every place row shows the success screen. From the app a group gives one screen in the quiet
    window; a single BLE write of a place field shows its own. `ofek` from BLE keeps its screen.
  - `shaonKaiz` moves from the place category to the zmanim category (`pref-decisions.md` §2,
    `preferences.md` §3 and 9.5). Choosing a place does not affect it ("The place model"). In the code it
    stays in `PlacePrefs` (`dataPrefs.place.shaonKaiz`); moving the field is a separate step, with no NVS
    change. Its row, together with P12 (`appliedDst`), is decided there. App: the place group stops writing
    it, as with `hul` (AF3).
  - Ranges, enforced in 2b.3 (the table in `DataPrefs.cpp` is not changed now):
    - `textPlace`: a maximum length of 19 (what fits on the display), from a new shared constant. A longer
      write is cut to 19, not rejected, from the menu and from BLE. For the implementation: the name is
      stored reversed, so the cut keeps the last 19 bytes (the beginning of the name), as `Place::Place`
      does. A derived write (`writeCityToFields`) is not checked; the city names are at most 19 bytes, and
      `prefs_write_test.py` checks that. App: limit the name to 19, instead of 70 (AF3). Closes P9.
    - `ofek`: 0 to the number of entries in `places[]` minus 1, derived at compile time (P17's suggestion).
      Closes P17.
    - `nz_lat` ±90, `nz_long` ±180, `timezone` −12..14, `nz_height` −500..5000 (the Dead Sea is about −430,
      and places abroad are above 2000), `nerot` 0..120, `nz_hul` 0..1 (changes if the region of AF2 is
      decided).
    - `prefs_write_test.py`: the height domain −200..990 → −500..5000 (commit `720ecc3`, 72 passed in all
      three models before and after).
    - The menus narrower than these ranges (height −200..990, time zone −12..12, `nerot` 0..60) stay as
      they are for now (P3, P4).
- **שדרוג שרשרת הכלים** (החלטות הבעלים, 9.12.2026; שינוי חוזה 7; פירוט ב-`docs/toolchain.md`):
  - יעד: espressif32 9.0.0 (Arduino-ESP32 4.0.0, ESP-IDF 6.1.1, GCC 15.2.0), Adafruit GFX 2.0.0, HUB75 3.1.3,
    NimBLE-Arduino 2.6.0, בלי `platform_packages`. בשלושת הדגמים, ב-repo הזה בלבד; הפרודקשן לא משתנה עד
    שהכול עובר, ואז מעבר ידני ("Planned for next production release").
  - תקן ה-C++ בא מהליבה: `gnu++2a` (C++20). ה-`cpp_flags` של הליבה מכילים `-std=gnu++26` ואחריו
    `-std=gnu++2a`, והאחרון קובע. הדגלים המתים (`build_unflags = -std=gnu++11`, `-std=gnu++17`) הוסרו ב-U2.
  - ההתקנה בכבל (installer של כלי הבנייה) ממשיכה לצרוב את ה-bootloader הישן (IDF 4.4) מה-`conf` של כלי
    הבנייה, ולא את זה שנבנה ב-9.0.0. כך שתי האוכלוסיות (שעונים מהשטח ושעונים חדשים) נשארות עם אותו
    bootloader.
    - **הוחלף ב-10.12.2026** (בהמשך הרשימה). גם העובדה כאן לא נכונה: מ-7.01 הכלי מפיץ את ה-bootloader שנבנה
      ב-`.pio`, ולא את זה שב-`conf` (F42).
  - אזהרות: לא מתקנים בשדרוג, רק רושמים. הרשימה המלאה היא בסיס האזהרות החדש (`docs/toolchain.md` §6); "בלי
    אזהרות חדשות" בבדיקה 1 נמדד מולו. שלוש נרשמו כ-Findings עם ההשפעה בשעון (F36, F37, F38) ויתוקנו בהמשך
    כתיקונים נקודתיים, כמו F24 ו-F25. רביעית (F39) נמצאה בסיווג המלא, אחרי ההחלטה.
  - מדידת הזיכרון (U4): הקריאות למדידה מאחורי דגל בנייה של גרסת דיבאג בלבד, לא commit ו-revert. השם של
    הדגל וה-env ייקבעו אחרי המדידה, בהתאם ל-Logger המתוכנן (`roadmap.md`, "אבחון ותמיכה"). **הוחלט (הבעלים,
    9.12.2026):** דגל `LH_DEBUG` כללי, בסביבה `esp32dev_debug`.
  - `find_boot_app0` בכלי הבנייה (מחוץ ל-repo הזה) ייקשר לגרסת הליבה של הפרויקט: צעד נפרד אחרי U3, באישור
    הבעלים.
  - **סגירת השדרוג** (החלטות הבעלים, 10.12.2026; פירוט ב-`toolchain.md` §9.3):
    - שרשרת הכלים נכנסת לפרודקשן בגרסה 8, לא לפני.
    - **bootloader C בגרסה 8:** התקנה בכבל צורבת את ה-bootloader שנבנה ב-9.0.0 (23,536 בתים,
      `063D3B00CB23891B`). שעונים בשטח נשארים עם ה-bootloader של IDF 4.4. ההחלטה מחליפה את "ההתקנה בכבל
      ממשיכה לצרוב את ה-bootloader הישן".
    - **כלי הבנייה חסום** לבנייה ולפרסום של 9.0.0, עד שהוא מתוקן. התוכנית הממתינה: `toolchain.md` §9.4.
      - המחיקה של `credentials.json`, `token.json` ו-`sftp_config.json` מ-`BuildTool` רשומה שם.
      - לא מוחקים עכשיו. ההחלטה על השלבים שמשתמשים בקבצים האלה נשארת לנושא של כלי הבנייה.
    - **U1 לפרודקשן עכשיו**, ידנית אצל הבעלים, לפי `docs/production-u1.md`.
    - **7.12 עם התיקונים של F37 ו-F39.**
    - בדיקה 10 פתוחה ותנאי לפני פרסום של גרסה 8.

## Planned for next production release

Decided by the owner. To be done outside this repo, then ported here with the next sync.

- **שדרוג שרשרת הכלים (כיוון הפוך: מה-repo לפרודקשן; ממתין).** תיקוני ה-include של U1 (`f2fef63` /
  `7847080` / `9d72fc3`) ושינויי U2 נכנסים לפרודקשן רק יחד, אחרי שכל השדרוג עובר את כל הבדיקות, כולל
  בדיקות השעון (`docs/toolchain.md` §8). הבעלים מעביר ידנית, לפי דף הוראות שיוכן בסוף. עד אז הפרודקשן
  נשאר על espressif32 6.12.0 בלי שינוי.
  - **עודכן ב-10.12.2026 (הבעלים):**
    - U1 נכנס לפרודקשן עכשיו, ידנית, לפי `docs/production-u1.md`.
    - U2 ושאר שרשרת הכלים נכנסים בגרסה 8, עם bootloader C בהתקנה בכבל (`toolchain.md` §9.3).
- **7.12** (הבעלים, 10.12.2026): התיקונים של F37 ו-F39 (JC6432), לפני פסח תשפ"ז. התיקונים נעשים בפרודקשן,
  ונכנסים ל-repo בסנכרון הבא כ-hotfix port.
- **לפני ש-U1 נכנס לפרודקשן:** לבנות מחדש במחשב הזה את בסיס ההשוואה של הפרודקשן (7.11 / `v7.11b`). ליבת
  2.0.17 נמצאת עכשיו בתיקייה אחרת, והנתיב נכנס לבינארי דרך `__FILE__` (+336 בתים, P19), ולכן בסיס שנבנה
  קודם או במחשב אחר אינו בר השוואה. נכלל בדף ההוראות (`docs/production-u1.md`, צעד 1).

## Improvement proposals (P#)

Collected while working (`CLAUDE.md`, working rules). Each one: current behavior, why it matters, suggested
change, impact on field clocks / app / contract. **None is implemented without the owner's explicit
decision**; refactor steps stay behavior-identical. Numbers are not reused.

### P1 — Range checks scattered in BLE (2a.4)

- **Now:** `PREF_OP_WRITE` (`handlePref`, `src/BLE/CoreService.cpp`) checks only `shita`, `ofek` and the four
  zeet keys (the zeet check is `> numOfZeetCochavin`, so 0 passes, P8). Every other preference accepts any
  value of its type, with no range check: `switch` selectors such as `dateFormat` (`screen`: see F27);
  numeric values outside the menu domain, which make the step menus run past their limit (P4). The preferences that are
  used as an array index without protection are a finding of their own (F27); the length of `textPlace`
  is P9. Same in all three models. (Until Sync 7 this was part of F25.)
- **Why:** an out-of-range value reaches code that does not expect it; the check lives in the transport
  layer and covers only six keys.
- **Suggested:** one check in Preferences from the table's `range` (2b), plus the enforcement matrix of
  `roadmap.md` (structure and size in BLE, context checks registered by the owning layer).
- **Impact:** field clocks: values written today stay as they are until a load-time check replaces them;
  app: new `INVALID_VALUE` answers for keys that were accepted before; contract: BLE error behavior changes
  (contract step).

### P2 — `getIndex() == 4 / 6` in BLE (2a.4)

- **Now:** `handlePref` recognizes `shita` and `ofek` by their BLE index, both for the range check and for
  the immediate apply.
- **Why:** a special case by number in the transport layer; it blocks a uniform BLE layer and ties BLE to
  index values.
- **Suggested:** the actions mechanism of 2b (apply functions registered by the owning layer, shared with
  the menu).
- **Impact:** none on the field or the app if the behavior is kept; internal only.
- **Decided (2b plan):** the range check moves to the registered checks in 2b.1; the apply in 2b.2.
- **Done:** 2b.1 (checks) and 2b.2 (apply: `handlePref` has no `getIndex()`, no `bl.*` and no DB constant in
  the preference path).

### P3 — Contradicting bounds between the menu, the app and the comments (2a.4)

- **Now:** `timezone` (comment −12..14, menu −12..12); `nz_height` (menu −200..990, lower than the Dead Sea
  is not reachable, the app's limits unknown); `nerot` (comment 0..40, menu 0..60); `brightness` (comment
  "1-12 ×20", menu 20..220, driver 0..255); the colors (code 0..6, comments 1-7); also `shita` (comment 0..7,
  code 0..9), `clockFont` in JC6432 (comment 0-4, code 0..2), the intervals ("use in 6416 only", also used in
  JC6432) (F26).
- **Why:** the range in the table and a future schema need one answer per preference.
- **Suggested:** the owner sets each range with the app; then the menu, the app, the comments and the table
  agree.
- **Impact:** a narrower range may reject values stored on field clocks (load-time replacement); the app
  must use the same ranges (schema).
- **Decided for the place fields** (owner, 3.12.2026; "Decisions", "The place rows"): `timezone` −12..14,
  `nz_height` −500..5000, `nerot` 0..120, `nz_lat` ±90, `nz_long` ±180. The menus stay narrower for now:
  height −200..990 (the Dead Sea, about −430, is not reachable), time zone −12..12, `nerot` 0..60. Aligning
  the menus is left for later, with P4. The other preferences in this list are still open.

### P4 — Step menus go wrong with an off-step value (2a.4)

- **Now:** the step menus (brightness, intervals, `nz_height`, `timezone`, `nerot`) wrap only when the value
  hits the exact limit; a value written by BLE that is not on the step runs past it.
- **Why:** BLE and the menu disagree on what is valid; the menu can reach out-of-range values.
- **Suggested:** the menus clamp or round to the step; or the range check (P1) rejects off-step values.
- **Impact:** none on stored values; menu behavior only.
- **Related (3.12.2026):** the decided ranges of the height, time zone and `nerot` are wider than their menus
  (P3). A value written from BLE within the range but outside the menu reaches these menus; they are not
  changed now.

### P5 — Reset that writes defaults vs reset that deletes keys (2a.4)

- **Now:** `resetSimplePrefs` / `resetTextPrefs` write every default into NVS (`put*`); load only reads.
- **Why:** after a reset, a later change of a firmware default does not reach the clock; on a clock that
  was never reset it does. Also more NVS writes.
- **Suggested:** decide in the roadmap open question: write defaults, or only values the user chose (reset
  = `remove` of the keys).
- **Impact:** field clocks: behavior after a default change differs by history; app: SYNC compares to the
  firmware default, unchanged; contract: NVS content (not keys) changes.
- **Related (2b, owner's decision 2):** from 2b.1 a BLE write saves only on a change, as the menu does. A
  write of a value equal to the default therefore no longer creates the key in NVS when it is missing. This
  touches the default-value policy, which is still open.

### P6 — Texts handled differently in JC4020 (2a.4)

- **Now:** JC4020 has `numOfNameSets` = 0 and the BLE text write is commented out; texts can be written only
  by key with `PREF_OP_WRITE` (F3).
- **Why:** blocks a BLE layer identical in all models.
- **Suggested:** the decision on texts moves to Logic (F3, roadmap); BLE identical.
- **Impact:** app: JC4020 answers to `TEXT_OP_*` change; field: none on stored texts.

### P7 — `count_prefs` counts every `userPreferences.<name>` (2a.4)

- **Now:** `tools/count_prefs.py` counts any `userPreferences.<name>`; in 2a.4 it counted `prefs` (the
  `Preferences` instance) as a preference.
- **Why:** the tool should count preferences only.
- **Suggested:** count only members of type `UserPref` (from the layer headers and the registry).
- **Impact:** tools only.

### P8 — Does the app send 0 for a zeet key? (2a.4, for the 2b session)

- **Now:** a zeet value 0 can come only from BLE (the menus wrap 1..28); it is shown as `" "` and computed by
  the `default` branch (4.725°). The draft range is 1..28; `PREF_OP_WRITE` accepts 0.
- **Why:** decides whether 0 is a value with meaning or an error.
- **Suggested:** check in the app; then either 0 is rejected (range 1..28) or documented.
- **Impact:** app / contract, decided in 2b.

### P9 — The draft range of `textPlace` (Sync 7, for the 2b session)

- **Now:** the 2a.4 table gives `textPlace` a length range of 0..19 bytes (`textPlaceDef`, `DataPrefs.cpp`,
  all three models). Since F25 (production `v7.10`, Sync 7) the code handles any length: `Place::Place`
  keeps the last 19 bytes of the reversed name (the beginning of the name) for the display, while NVS and
  `PREF_OP_READ` keep the full string. The app sends up to 70 characters (`maxLength` in `TextProcessor`).
- **Why:** if 2b enforces the range as it is, normal names longer than 19 characters are rejected; 19 is
  the display limit, not a limit of the stored value. 70 is the app's limit, so it is not a reason on its
  own.
- **Suggested:** decide in 2b: `PR_OPEN`, or a maximum length derived from the shared constant for texts
  (structure and size of the message, checked in BLE, the first row of the `roadmap.md` matrix).
- **Impact:** none until 2b; then the range value in the table (all three models) and possibly the BLE
  error behavior for long names (contract step).
- **Decided (owner, 3.12.2026; "Decisions", "The place rows"):** a maximum of 19 from a new shared constant,
  in 2b.3. A longer write is cut to 19, not rejected, from the menu and from BLE, so the BLE error behavior
  does not change. The app limits the name to 19 (AF3). Closed.

### P10 — Immediate BLE apply for the other preferences (2b plan)

- **Now (after 2b.2):** only `ofek` and `shita` have an apply class; every other preference written from BLE
  takes effect when its mechanism reads it again (`preferences.md` §6.2, §6.6).
- **Why:** the requirement of `preferences.md` 9.9 (every change applies at once with a success screen).
- **Suggested:**
  - An `applyClass` (and feedback kind) for every row of the table; since the owner's decision after 2b.2,
    a row of the uniform preference table ("Decisions").
  - When more preferences apply: merge the apply into one round in `loop`, after the quiet period. That
    needs a mutex between the writes in the BLE task and the computation in `loop` (`String` writes against
    `initPlace`). It is linked to the move from `String` to C strings; after it, a race at worst shows a
    garbled text for a moment and does not damage the heap. Not needed for the zmanim group (2b.2.x
    measurements, below).
  - The direct marking from the height and time zone editors (without `applyClass`) is temporary in part 1;
    it is removed when `applyClass` covers all preferences.
  - (Removed by the owner's decision after 2b.2: "`Shita::setDefault` must write through `write`". A derived
    write is `setValue` only; the apply of the primary preference covers the derived ones.)
- **First candidate (owner, 2b.1.x):** the app's zmanim tab: the 12 methods (`zriha`, `shkiaa`, `rabenuTam`,
  `zeetCochavim`, `zmanTalit`, `alotHashahar`, `minhaG`, `sozksMga`, `soztMga`, `plagMinha`, `zeetShabat`,
  `zeetZom`) and `nerot`, apply classes config and day, as `Set<X>State::okAction` in the menu. Today, also in
  the field version, saving the tab shows no success screen and the change takes effect only when the
  mechanism reads it again. **Measured in 2b.2.x:** `configStates` about 4 ms on JC6416 (3,719–3,931 µs),
  `initPlace` 34–54 µs; a save of the group is about 50 ms in the callback, acceptable (owner): it can apply
  in the writer's context, without the merge in `loop`.
- **Owner's decision after the mapping (29.11.2026):** the menu and BLE behave the same, so the immediate
  BLE apply comes with the rows of the uniform table, not as a flag turned on per group. The success screen
  is the uniform one ("Preference feedback").
- **Impact:** app: a success screen after more writes (one per group); field: none on stored values.

### P11 — `eda`, `homa` and the custom-place toggles have no apply (2b plan)

- **Now:** `Edot<X>::okAction` (`eda`), `SetHomaCustomState::okAction` (`homa`) and
  `SetHulCustomState::okAction` (`nz_hul` + `hul`) only write, even from the menu; the change takes effect at
  the next day computation or `initPlace` (`preferences.md` §6.3).
- **Why:** not the same as the menu's other editors; blocks "one apply function per preference".
- **Suggested:** give them an apply class (day; place for `homa` and `nz_hul`) with P10.
- **After the mapping (29.11.2026):** `homa` and `nz_hul` are covered by "The uniform table after the
  mapping" ("Decisions"): a place field written directly rebuilds `place` and computes the times. The
  `apply` of `eda` is set by the owner in the decisions page.
- **Added (decisions page, 30.11.2026):** `showIsraeli` is of the same kind. It is read in the day
  computation (`DayInfo::setHaftara`, and `DayInfo::setTahanun` at mincha), but
  `SetTohenBottomLineIsraeli::okAction` only writes. The page proposes D for it.
- **Impact:** menu and app: the change shows at once; none on stored values.

### P12 — `SetShaonKaiz` moves the RTC by the chosen value, not the actual state (2b plan)

- **Now:** `SetShaonKaiz::okAction` (`States/SetClockState.cpp`) moves the RTC by the value chosen, not by
  what is applied: choosing 2 while DST is already applied adds another hour; choosing 1 does not correct.
  `shaonKaiz` written from BLE does not move the RTC. See also `preferences.md` 9.5 ("לבדיקה") and
  `MainState::setShaonKaitzHoref` (02:00).
- **Why:** the RTC can end up one hour off after repeated choices; menu and BLE differ.
- **Suggested:** keep the applied state (`appliedDst`), also updated by the 02:00 mechanism, and move the
  RTC only by the difference; the same apply from BLE.
- **Impact:** possibly a new NVS key (contract step); app: none.
- **Where it is decided (owner, 3.12.2026):** `shaonKaiz` moved to the zmanim category; P12 is decided with
  its row there (`pref-decisions.md` §2).

### P13 — Feedback and execution context of TIME, AUTH, SYS and PIN (2b plan)

- **Now:** `handleAuth` (HELLO / PIN), `handleTime` (`TIME_OP_SET`), `handleSys` (RESTART) and the disconnect
  message (`onDisconnect`, `BLE/Bluetooth.cpp`) draw from the NimBLE task with the `updateState` swap;
  `TIME_OP_SET` swaps to `bl.clockSetTime`, whose `stateLoop` reads the RTC in `loop` at the same time. `now`
  is a global `DateTime` written by both tasks; `Wire` locks each transaction only. `pin` and
  `SYS_OP_SET_NAME` show nothing.
- **Why:** after 2b.2 the preference feedback is drawn by `loop`; a message drawn from the callback at the
  same moment overlaps it. The concurrent RTC access exists today.
- **Suggested:** the same two-phase model: TIME writes the RTC in the callback and defers only the screen;
  the messages go through the feedback of 2b.2; a small mutex around `updateClockTime` / `setClockTime`.
- **Impact:** app: none (EVT unchanged); clock: messages shown from `loop`.

### P14 — `EdotChabad` writes `shita` = 4 without `setDefault` (2b plan)

- **Now:** `EdotChabad::okAction` (`States/EdotState.cpp`) writes `shita` = 4 and `eda` = 6 with
  `operator=`; the 12 methods are not reset and nothing is applied. Kept in 2b (raw write).
- **Why:** choosing the Chabad custom leaves the methods of the previous shita; differs from the shita menu.
- **Suggested:** write `shita` through `write` (derivation and apply), as the shita menu.
- **Impact:** user-visible change in the menu; owner's decision.

### P15 — Derivation `nz_hul` → `hul` (2b plan)

- **Now:** `nz_hul` and `hul` are written together by `SetHulCustomState::okAction` and by the city
  apply; the app writes both in the place group.
- **Why:** one derivation instead of two writers.
- **Suggested:** register `nz_hul` → `hul` together with the app change: the app stops writing `hul` in
  the place group, and reads back the derived preferences (`nerot`, `homa`, `nz_hul`, `hul`) after an `ofek`
  write. Not done in part 1: a BLE write of `nz_hul` alone would also change `hul`.
- **Impact:** app change; BLE behavior of `nz_hul`.
- **Status:** closed by "The place model" ("Decisions"): `hul` follows `nz_hul` on every change of place,
  and the app stops writing `hul` in the place group (AF3). Done in production 7.11, synced in Sync 8
  (`ofekDerive`: `hul = nz_hul` in both branches; not in the height and time zone editors).

### P16 — Editors that write the preference while scrolling (uniform-table mapping)

- **Now:** `SetTimeFormat::upAction` / `downAction` (all three models) write `timeFormat` on every press, and
  `menuAction` / `okAction` assign it to itself (F18). In JC4020, `SetTohenUpLine` / `SetTohenMiddleLine` write
  `upLine` / `middleLine` on every press, and `menuAction` writes the original value back. In JC6432,
  `MainState::upAction` / `downAction` write `screen` on every press of the main screen buttons. Every press is an
  NVS write (only when the value changes, but scrolling changes it every time).
- **Why:** NVS wear and time per press; and in the uniform table a write would run the row's apply on every
  press.
- **Suggested:** a preview from the editor's temp value, and one write on OK (the cancel path writes nothing).
  For `screen` (a direct toggle on the main screen, not an editor): one write per press is the intended
  behavior, so its row applies `setScreen` (after F29).
- **Owner's decision (29.11.2026, updated 30.11.2026):**
  - Which preferences get a preview is decided per preference, in the decisions page
    (`pref-decisions.md`, the column "תצוגה מקדימה"). The principle of 29.11.2026 (a preview only in visual
    preferences with single or binary options) is removed.
  - Without a preview: scrolling and going back save nothing; OK saves and returns.
  - The preview mechanism (30.11.2026):
    - Scrolling: the value goes into the preference's `_value` (RAM), and the row's `apply` runs. No NVS
      save and no success screen.
    - Back (cancel): the original value returns to `_value`, and the `apply` runs again.
    - OK: an explicit save to NVS (`save`, with no comparison to `_value`, which scrolling already
      updated), and feedback by the row.
    - The `apply` is the same on every screen. It does not depend on whether the clock shows the editor or
      the main screen.
  - `screen` is a separate case: it is a general setting of the clock, not part of a menu. Decided later.
- **Open for the implementation (not decided now): BLE during a preview.** While an editor previews a value,
  BLE can write or read the same preference:
  - a BLE write during the preview: the cancel puts the original value back into RAM over the value BLE
    wrote, while NVS keeps the BLE value, so RAM and NVS differ until the next boot;
  - a BLE read (`PREF_OP_READ`, `PREF_OP_SYNC`) during the preview returns the value in RAM, which is not
    saved.
  The implementation step must answer this. How is not decided.
- **Impact:** none on stored values; fewer NVS writes; a cancel also restores what the preview changed
  (today it does not in the font editor, F31).

### P17 — The draft range of `ofek` is a fixed number, not the size of `places[]` (Sync 8)

- **Now:** `places[]` (`src/DB/Place.cpp`) has 95 entries in all three models and in production 7.11:
  entry 0 (`Place()`, the custom place) and 94 cities, so `ofek` is 0..94. The draft range in `ofekDef`
  (`src/Preferences/DataPrefs.cpp`, `PR_MIN_MAX, 0, 94`) matches. The BLE check `ofekInRange` uses
  `numOfOfeks` (counted from the array in `initPlace`), so today the draft range is not enforced. The
  7.11 plan said "107 cities"; that was a counting error in the plan only, not in the repo or its docs.
- **Why:** the 94 is written by hand. When a city is added to `places[]` and the range is not updated,
  the city is valid for `ofekInRange` but outside the table range; once 2b.3 enforces the table ranges,
  it would be rejected. A removed city leaves a range that allows an index past the array. Today only
  `prefs_write_test.py` catches the first case (the last index must be within the range of `ofek`), and
  only when it is run.
- **Suggested:** with 2b.3, one compile-time count of the cities shared by `Place.cpp` and
  `DataPrefs.cpp` (for example a `constexpr` in `Place.h` used as the maximum of `ofekDef`, and a
  `static_assert` in `Place.cpp` that it equals `sizeof(places) / sizeof(places[0]) - 1`), so a change
  of the array without the range does not build. Until then, `prefs_write_test.py` could require the
  maximum to equal the last index exactly (today it checks only that it is within the range).
- **Impact:** none on field clocks, the app or the contract while the value stays 94 (the range is not a
  BLE or NVS contract); a firmware change, for the owner's decision.
- **Decided (owner, 3.12.2026; "Decisions", "The place rows"):** the range of `ofek` is 0 to the number of
  entries in `places[]` minus 1, derived at compile time, as suggested; implemented with 2b.3. Closed.

### P18 — לסמן את האפליקציה כתקינה רק אחרי שהתצוגה וה-BLE עלו (רעיון של הבעלים, לדור החדש)

- **עכשיו:** `initArduino` (בליבת Arduino, זהה ב-2.0.17 וב-4.0.0) מסמן אפליקציה חדשה כתקינה מיד בעלייה:
  `verifyRollbackLater()` מחזירה `false`, ואם המצב `PENDING_VERIFY` נקראות `verifyOta()` ואחריה
  `esp_ota_mark_app_valid_cancel_rollback()`. `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE` דלוק בשתי הליבות. לכן
  חזרה לתמונה הקודמת קורית רק אם התמונה החדשה קורסת לפני `setup`. תמונה שעולה ונתקעת אחר כך (תצוגה,
  BLE) נשארת.
- **למה:** אין עדכון בכבל. תמונה שמשביתה את ה-BLE משאירה את השעון בלי דרך להתעדכן.
- **מוצע:** בדור החדש (major 8): לדרוס את `verifyRollbackLater()` כך שתחזיר `true`, ולקרוא ל-
  `esp_ota_mark_app_valid_cancel_rollback()` רק אחרי שהתצוגה אותחלה וה-BLE מפרסם (אפשר גם אחרי זמן קבוע
  בלי קריסה). כשל לפני הנקודה הזו, או אתחול (watchdog), מחזיר את ה-bootloader לתמונה הקודמת.
- **השפעה:** לא משנה את פרוטוקול ה-OTA ולא את טבלת המחיצות. הבדיקה פועלת רק כשהיא בתוך התמונה שמותקנת,
  כלומר מהעדכון שאחרי הגרסה שמכניסה אותה. דורש בדיקת שעון עם תמונה שנכשלת בכוונה. פתוח; להחלטת הבעלים.

### P19 — בנייה שחוזרת על עצמה בין מחשבים ונתיבים (`-ffile-prefix-map`, רעיון פתוח)

- **עכשיו:** `__FILE__` בכותרות של הליבה ושל הספריות (`assert`, `log_x` וכו') מכניס לבינארי את הנתיב המלא:
  תיקיית המשתמש ושם תיקיית החבילה. אותו מקור שנבנה במחשב אחר או בנתיב אחר נותן תמונה אחרת. דוגמה מהשדרוג:
  אחרי התקנת espressif32 9.0.0, ליבת 2.0.17 עברה לתיקייה `framework-arduinoespressif32@3.20017.241212+sha.dcc1105b`
  (28 תווים יותר), ותמונת 6.12.0 גדלה ב-336 בתים (12 מופעים × 28) בלי שינוי קוד (`docs/toolchain.md` §4).
- **למה:** השוואות בין המחשב הזה, כלי הבנייה ומחשבים אחרים, ובסיס ההשוואה של הפרודקשן.
- **מוצע:** `-ffile-prefix-map=<packages>=<קבוע>` ו-`-fmacro-prefix-map=<packages>=<קבוע>` (וגם לתיקיית
  הפרויקט), ב-`build_flags` או ב-`extra_scripts`.
- **השפעה:** משנה את הבינארי (המחרוזות), ולכן צעד נפרד בעתיד אם יוחלט, ב-repo ובפרודקשן יחד, עם בסיס השוואה
  חדש. לא משנה חוזה. פתוח; לא הוחלט.

### P20 — `-Wall` בבנייה של הפרודקשן (רעיון פתוח)

- **עכשיו:** הפרודקשן נבנה על espressif32 6.12.0 (Arduino-ESP32 2.0.17), שהליבה שלו לא מוסיפה `-Wall -Wextra`.
  לכן אזהרות כמו אלה של F36–F39 לא מודפסות שם; הן נמצאו רק בבנייה על 9.0.0 (`docs/toolchain.md` §6).
- **למה:** באגים מהסוג הזה נכנסו לפרודקשן בלי שאיש ראה אזהרה (F37 ו-F39 ב-9.6.2026). עד שהשדרוג עובר
  לפרודקשן, קוד חדש בפרודקשן נכתב בלי הרשת הזו.
- **מוצע:** `-Wall -Wextra` ב-`build_flags` של הפרודקשן, או env נפרד לבדיקת אזהרות בלבד. דגלי אזהרה לא
  משנים את הקוד שנוצר; לאמת בהשוואת תמונות כשזה ייעשה. ב-PlatformIO `build_flags` חלים גם על הספריות, כך
  שיופיעו גם אזהרות שלהן.
- **השפעה:** אין על השעון, על האפליקציה או על החוזים. **הוחלט (הבעלים, 9.12.2026):** לא עכשיו; רעיון פתוח.

### P21 — core dump כמקור לאבחון קריסות אצל לקוחות (רעיון לתיעוד)

- **עכשיו:** כל שעון שומר core dump במחיצה `coredump` (64KB) כשהוא קורס, ובודק אותו בעלייה (F41). אף אחד
  לא קורא אותו: בשטח אין כבל, וה-ELF של כל גרסה לא נשמר בצורה מסודרת (לבדוק בכלי הבנייה).
- **למה:** קריסה בשטח (כמו הצפויה ב-F37) נראית היום רק כאתחול. ה-dump אומר איפה הקוד קרס.
- **מוצע:**
  1. לשמור את `firmware.elf` של כל גרסה שיוצאת לשטח, ליד ה-bin.
  2. בעלייה, אם יש dump תקין: `esp_core_dump_get_summary` נותן את שם ה-task, את ה-PC, backtrace של עד 16
     כתובות, ואת ה-SHA-256 של ה-ELF. שומרים סיכום קטן (מאות בתים), ואחר כך מוחקים את ה-dump
     (`esp_core_dump_image_erase`).
  3. דוח התמיכה (`roadmap.md`, "אבחון ותמיכה", מסלול ג) קורא את הסיכום ב-BLE, יחד עם `esp_reset_reason`.
  4. בצד שלנו: מזהים את ה-ELF לפי ה-SHA-256, ומפענחים את הכתובות עם `addr2line`.
  5. ניקוי חד-פעמי אחרי המעבר לדור החדש (הבעלים, 9.12.2026): מוחקים את מחיצת ה-core dump פעם אחת, למשל
     בהגירה של העלייה הראשונה. כך השורה של F41 לא מופיעה בכל עלייה, ו-dump חדש, אם יהיה, יהיה מהגרסה החדשה.
- **השפעה:** פקודת קריאה חדשה ב-BLE (שינוי חוזה, בדור החדש). מגדיל את קוד הקושחה במעט. לא משנה את המחיצות.
  שייך למסלולים ב ו-ג של "אבחון ותמיכה".
- **סטטוס:** רעיון פתוח.

### P22 — רישום ה-worker של ה-OTA ב-watchdog (רעיון לתכנון ה-OTA בדור החדש)

- **עכשיו:** `OTA_Worker` לא תחת watchdog. ה-TWDT בודק רק את ה-idle task של CPU0. הקריאה ל-`esp_task_wdt_reset`,
  שלא עשתה כלום, הוסרה ב-U5 (F40).
- **למה:** worker שנתקע (למשל ב-`Update.write`) משאיר את השעון במסך העדכון. היום רק הבדיקה של 5 שניות בלי
  נתונים, בתוך הלולאה של ה-worker, מגינה, וגם היא רק כשהלולאה רצה.
- **מוצע:** `esp_task_wdt_add(NULL)` בתחילת `_workerTaskLoop` ו-`esp_task_wdt_delete(NULL)` לפני
  `vTaskDelete`. `esp_task_wdt_reset()` בכל סיבוב של הלולאה, גם בלי חבילה (היא מתעוררת כל 100ms). לוודא שזמן
  הכתיבה ל-flash הארוך ביותר רחוק מ-5 שניות.
- **השפעה:** התנהגות חדשה: panic ואתחול באמצע עדכון אם ה-worker תקוע 5 שניות. כלום לא נצרב, והגרסה הקודמת
  עולה. לא משנה את פרוטוקול ה-OTA.
- **סטטוס:** החלטת הבעלים (9.12.2026): רעיון לתכנון ה-OTA בדור החדש, לא בשדרוג.

### P23 — כוונון זיכרון בתצורת ה-framework (U4b; לא רלוונטי כרגע)

- **עכשיו:** ב-9.0.0 חלק מהזיכרון שירד בעלייה ובתצוגה נקבע ב-sdkconfig של ליבת Arduino, שצרוב בספריות המוכנות
  שלה (`toolchain.md` §7.1).
- **מוצע (אם יידרש):** `esp_timer` 8,192 → 4,096, `Tmr Svc` 4,096 → 2,048, `ipc` 2,048 → 1,024 (כ-8KB; קודם
  למדוד את המחסניות עם BLE ובזמן OTA), וביטול ה-heap poisoning (12 בתים לבלוק, ומבטל את העיגול של שורות התצוגה,
  כ-4.5KB; מאבדים את הזיהוי של דריסת זיכרון ב-heap). בסך הכול כ-12KB.
- **השפעה:** המימוש דורש מעבר ל-pioarduino (`custom_sdkconfig`) או בנייה של ה-framework מקוד המקור; הפלטפורמה
  הרשמית `espressif32 @ 9.0.0` לא תומכת בזה. כלומר שינוי בחוזה 7.
- **סטטוס:** החלטת הבעלים (10.12.2026): לא רלוונטי כרגע. שינוי משמעותי, רווח קטן (כ-12KB), ויש מרווח מספיק
  (`toolchain.md` §7, "מרווח"). חוזרים לזה רק אם הזיכרון ייעשה צפוף.

### P24 — אובייקטי המסכים כאובייקטים סטטיים (U4b)

- **עכשיו:** בעלייה נוצרים ב-`new` 122 אובייקטים קטנים של המסכים (1,464 בתים; `RegsScreen` לבדו 63, ואחריו
  `MenuScreen`, `VersionScreen`, `SetClockScreen`, `TextScreen` ועוד). כל בלוק עולה כ-16 בתים של ניהול heap
  (כותרת ו-poisoning), כלומר כ-2KB, בשתי שרשראות הכלים.
- **למה:** זיכרון שהולך על ניהול ולא על תוכן, ופיצול קטן של ה-heap בעלייה.
- **מוצע:** אובייקטים סטטיים או מערכים בתוך המסכים במקום `new` לכל אחד.
- **השפעה:** אין על החוזים. כ-2KB RAM. **קשור:** ריפקטור התצוגה (`roadmap.md`, "ריפקטור התצוגה", בנייה מחדש
  של שכבת התצוגה); לבצע במסגרתו ולא בנפרד.
- **סטטוס:** נרשם (הבעלים, 10.12.2026).

### P25 — הגנה מפני התקנה של קושחה שלא תומכת בכרטיס של השעון (לדור החדש)

- **עכשיו:** אין שום בדיקה כזו, לא באפליקציה ולא בקושחה.
  - דוגמה (בדיקה 11, 10.12.2026): OTA ל-6.18 בשעון JC6432 על LH0826 עלה ונעצר במסך הפתיחה, כי 6.18 לא תומך
    בכרטיס הזה.
  - שעון שנעצר במסך הפתיחה כנראה לא מעלה BLE, ואז אפשר לשחזר אותו רק בכבל.
- **למה:** פעולה אחת לא נכונה, למשל חזרה לגרסה ישנה כפעולת תמיכה, משאירה שעון שצריך לשחזר בכבל.
- **מוצע (רעיון הבעלים):** לשמור בתמונה מידע על הכרטיסים שהיא תומכת בהם, ולבדוק אותו לפני ההתקנה, באפליקציה או
  בקושחה.
  - קשור לגרסת החומרה שמזוהה בזמן ריצה (`detectHardwareModel`) ומפורסמת ב-advertisement.
- **השפעה:**
  - ייתכן שינוי ב-metadata של התמונה (חוזה 5) או ב-OTA (חוזה 4), ולכן צריך תכנון ואישור.
  - האפליקציה יכולה לבדוק את זה לפני שליחת התמונה.
  - תמונות ישנות בלי המידע הזה לא מוגנות.
- **סטטוס:** נרשם (הבעלים, 10.12.2026), לדור החדש.

## Findings

References are by file and symbol (`src/` = `JC6416/src/` unless a model is named). Line numbers
remain only in references to the app source (as reported by the user).
Only findings that describe the current state are kept (open, accepted, intentional, won't fix,
documentation only). Fixed findings were removed; their text is in git at `707d5d2`. F24 and F25,
fixed in production `v7.10` and synced in Sync 7, were removed then; their text is in git at `33379aa`
(the open part of F25 is now P1, F27 and P9). F28, fixed in 2b.2, was removed then; its text is in git at
`edaea7b` (fixed in production 7.11 as well). F29, fixed in production `v7.11` and synced in Sync 8, was
removed then; its text is in git at `bb8b706`. F34 was found and fixed before the 7.11 release; it is
recorded only in the Sync 8 entry ("Steps", "Production ports"). The two issues fixed in production before
Sync 9 (the `colorDown` index, `SetDateFormat`) got no number; they are in the Sync 9 entry. F40, fixed in
U5 on branch `toolchain-upgrade` (production 7.11 still has the call, silently), was removed then; its text
is in git at `9b88825`. Numbers are not reused.

### F3 — JC4020: TEXT write and display over BLE are disabled

- **Where:** `JC4020/src/BLE/TextCommandHandler.cpp`
  - `handleWriteText` — body commented out; always returns `ERR_INVALID_INDEX`.
  - `handleDisplayText` — the `if` is commented out but its block remains, so it
    always returns `ERR_INVALID_INDEX`; the `try` block below is unreachable.
  - `handleDeleteText` — `numOfValidTexts` refresh commented out.
- **What:** JC6416 and JC6432 (identical file) implement these operations; JC4020 rejects them.
  Likely intentional (no free-text display on JC4020), but it is a per-model difference in
  BLE behavior for `TEXT_OP_WRITE` / `TEXT_OP_DISPLAY`.
- **Also:** `JC4020/src/States/States.h` sets `numOfNameSets = 0` (JC6416/JC6432: 50), so on
  JC4020 every index is invalid: READ, DELETE and SWAP also return `INVALID_INDEX`, and COUNT
  returns 0. The commented-out code in write/display does not change the wire behavior.
- **Models:** JC4020 differs; JC6416 and JC6432 are identical.
- **Also (JC4020):** the settings menu without `resetText` (`ResetPrefState::showStateScreen`,
  `ResetPassState::showStateScreen` in `JC4020/src/States/ConfigState.cpp`) is intentional: JC4020
  has no texts.
- **Status:** closed as a finding (owner's decision); moved to the refactor plan
  (`docs/architecture/models-plan.md` §6). Goal: the BLE layer is the same in all three models,
  and the decision whether to accept texts moves to the logic layer when logic is separated from
  BLE. On JC4020 the `TEXT_OP_*` responses stay `INVALID_INDEX`, because they are part of the
  contract; only the place where the decision is made changes. Closed.

### F4 — PREF STR value: READ returns a trailing `\0`, protocol comment says it doesn't

- **Where:** `UserPref<T>::toBytes`, `String` branch, in `src/Preferences/UserPreferences.h`
  (appends `0`) vs. the comment on `PREF_TYPE_STR` in `src/BLE/CoreProtocol.h` ("ללא null
  terminator בערך עצמו").
- **What:** `PREF_OP_READ` for a STR key (`textPlace`) returns `[type][bytes…][0x00]`.
  `PREF_OP_WRITE` parses the value as a C string (`UserPref<T>::fromBytes`, `String` branch).
- **Impact:** comment-only mismatch. The app truncates at the first `\0` on read and appends
  `\0` on write (`lib/services/user_preferences_service.dart`, as reported by the user), so the
  format with `\0` is what both sides expect and is the contract. The same comment also says
  "UTF-8", while the actual encoding is single-byte keyboard-layout transliteration
  (see `docs/contracts/ble.md` §6.5).
- **Models:** same in all three.
- **Status:** documentation only (owner's decision). The format with `\0` is the contract. Closed.

### F5 — OTA service is not behind the Core auth gate

- **Where:** the gate in `CoreCallbacks::onWrite` (`src/BLE/CoreService.cpp`) applies only to the Core CMD
  characteristic. `src/BLE/FirmwareService.cpp` and `src/BLE/OtaProtocol.cpp` do not reference
  `authManager`.
- **Impact:** a connected client can run OTA without HELLO/PIN. Recorded for awareness;
  behavior is part of the current field contract.
- **Models:** same in all three.
- **Status:** accepted risk (owner's decision). OTA is performed only through the app, and the
  app authenticates first. Closed.

### F6 — `MENU_OP_GOTO` accepts undefined menu codes

- **Where:** `handleMenu` (`src/BLE/CoreService.cpp`), the validity check after the cast to
  `MenuCommand`.
- **What:** the comment above that check says undefined values are rejected, but only `0` (NONE) is.
  Any other byte is cast to `MenuCommand` and acknowledged with OK.
- **Status:** documentation only (owner's decision). An undefined code is cast and acknowledged;
  `Logic::goToMenuCommand` (`src/Logic.cpp`, all three models) returns `&mainState` in its
  `default` branch, so the clock returns to the home screen.
- **Models:** same in all three.

### F7 — `SYS_ERR_NAME_TOO_LONG` is defined but never sent

- **Where:** defined in `src/BLE/CoreProtocol.h`; `SYS_OP_SET_NAME` over 24 bytes returns
  `CORE_ERR_INVALID_VALUE` (0x05) instead (`handleSys`, `case SYS_OP_SET_NAME`,
  `src/BLE/CoreService.cpp`).
- **Impact:** the app sees 0x05. The 0x05 response is the contract.
- **Models:** same in all three.
- **Status:** documentation only (owner's decision). 0x05 is the contract. Closed.

### F9 — Preference defaults differ between the app and the firmware

- **Where (firmware):** the `colorYom` and `colorParasha` initializers (production: the
  `UserPreferences` constructor in `src/Preferences/UserPreferences.h`; in this repo since 2a.3.3:
  `DisplayPrefs::DisplayPrefs` in `src/Preferences/DisplayPrefs.cpp`)
  - `colorYom` (18): JC6416 / JC4020 `6`; JC6432 `1`.
  - `colorParasha` (19): JC6416 / JC4020 `6`; JC6432 `1`.
- **Where (app, as reported by the user):** `lib/config/preference_constants.dart`,
  `lib/models/app_preferences.dart:90`, `lib/providers/ble/ble_preferences_mixin.dart:154-180`.
  App defaults: `colorYom` = 6, `colorParasha` = 6.
- **Mismatches:** `colorYom` and `colorParasha` on JC6432.
- **Impact:** `PREF_OP_SYNC` reports only values that differ from the *firmware* default. When
  the clock holds its firmware default, the index is not reported, and the app shows its own
  default, which is a different value. E.g. JC6432 with `colorYom` = 1 → app shows 6.
- **Action:** documentation only, no fix. Firmware defaults are part of the BLE contract
  (`docs/contracts/ble.md` §8).
- **Status:** won't fix (owner's decision). After the refactor the issue will no longer be
  relevant. Closed.

### F10 — Selecting a city overwrites `nz_hul`

- **Where:** `SetOfekState::printUpdateSucc` (`src/States/OfekState.cpp`), the writes of `nz_hul`
  and `hul`. Called from the menu (`SetOfekState::okAction`) and from BLE `PREF_OP_WRITE ofek` ≠ 0
  (`handlePref`, `case PREF_OP_WRITE`, `src/BLE/CoreService.cpp`).
- **What:** the function writes `nz_hul` (and `hul`) from `places[ofek].hul` of the selected
  city. Afterwards, when the user goes back to the custom place (`ofek` = 0), `nz_hul`
  still holds the city's value, not the value the custom place had before.
- **Impact:** `nz_hul` selects the DST rules (`DayInfo::setShaonKaitzHoref`, `src/DB/DayInfo.cpp`,
  Israel or USA) and
  `zmanTalit` in `myZmanim::setDefault` (F15).
- **Status:** intentional. `nz_hul` is the Israel/abroad flag of the *active* place, and selecting
  a city sets it, even at the expense of the custom place's value. Closed. Since the place model (7.11,
  Sync 8) this is the general rule: a city writes all the place fields (`writeCityToFields`, called from
  `ofekDerive`), and entry 0 keeps them.
- **Models:** same in all three.

### F11 — A rollback below 7.05 with a new `shita` or zeet value stored

- **What:** `numOfShitot` is 10 (`shita` 0–9: `myZmanim` = 8, `pozen` = 9) and
  `numOfZeetCochavin` 28 (`zeetMethod` rows 0–28; method 28 = 7.08°) (`numOfShitot`,
  `numOfZeetCochavin`, `zeetMethod` in `src/DB/Shita.h`). Firmware below 7.05 has 8 and 27. The
  arrays are indexed with the stored value without a check:
  - `shitot[userPreferences.shita]` in `DayInfo::initDay` (`src/DB/DayInfo.cpp`), at every day
    calculation including boot. Also in the `showStateScreen` of the ten method menu states in
    `src/States/MinhagState.cpp` (`SetZeetCochavimState` … `SetZeetZomState`) and in
    `ShitaState::setShita` (`src/States/ShitaState.cpp`).
  - `zeetMethod[...]` in the menu states (`showStateScreen` of `SetZeetCochavimState`,
    `SetRabenuTamState`, `SetZeetShabatState`, `SetZeetZomState`), with the temp value taken from
    `zeetCochavim`, `rabenuTam`, `zeetShabat`, `zeetZom` (`Logic::configStates`, and the
    `menuAction` of the same four states). The same list serves all four
    keys. The calculation itself (`Shita::zeetCochavimMethods`) is a `switch` with a `default`
    branch and does not index the array.
- **Risk:** rolling back to firmware below 7.05 with a new value already stored: `shitot[8]` /
  `[9]` reads past the array of 8 → most likely a crash in `initDay` at every boot (boot loop). A
  stored 28 in one of the four `zeetMethod` keys reads past the array when that menu is shown.
  NVS is not reset by an install. `pozen::setDefault` itself stores 28 in `zeetCochavim` and
  `zeetZom`, so selecting that shita is enough.
- **BLE:** out-of-range writes of `shita`, `ofek` and the four zeet keys are rejected
  (`docs/contracts/ble.md` §6.5; older firmware: §9).
- **Status:** accepted (owner's decision): the rollback is not blocked in the app, because it is a
  manual, deliberate install. Closed.
- **Models:** same in all three (`Shita.h`, `Shita.cpp` identical).

### F15 — `zmanTalit` is not updated after selecting a city

- **Where:** `myZmanim::setDefault` (`src/DB/Shita.cpp`), the choice of `zmanTalit`;
  `SetOfekState::printUpdateSucc` (`src/States/OfekState.cpp`).
- **What:** `myZmanim::setDefault` picks `zmanTalit` by `nz_hul`: 7 (10.2°) when `nz_hul` = 1,
  otherwise 10 (11.5°). Selecting a city changes `nz_hul` (F10), but the shita's `setDefault`
  does not run again, so `zmanTalit` stays as computed for the previous `nz_hul`.
- **Order in `SetOfekState::printUpdateSucc`:** success message; `nerot`, `homa` from the city;
  `initPlace()`; `nz_hul`, `hul` from the city;
  `configStates()`; `updateDayValues`. So `initPlace()` builds `places[0]` with the *previous*
  `nz_hul`. No effect when `ofek` ≠ 0, because `place` points to `places[ofek]`, not `places[0]`.
- **Since 2b.2 / Sync 8 (place model):** the order above no longer exists. `ofekDerive` writes the city's
  fields (`writeCityToFields`, including `nz_hul`) and `hul` before `Logic::applyPrefs` calls `initPlace`,
  and `place` is always `places[0]`. The `zmanTalit` part is unchanged.
- **Status:** won't fix (owner's decision: keep as is). Closed.
- **Models:** same in all three.

### F18 — `SetTimeFormat`: self-assignment in `menuAction` and `okAction`

- **Where:** `SetTimeFormat::menuAction` and `SetTimeFormat::okAction`
  (`src/States/SetClockState.cpp`).
- **What:** both assign `timeFormat` to itself. Both sides are `UserPref<uint8_t>`, so overload
  resolution picks the implicit copy assignment, not `UserPref::operator=(T)`
  (`src/Preferences/UserPreferences.h`): a memberwise self-copy, no write to NVS. The actual
  write happens immediately in `SetTimeFormat::upAction` / `downAction`, unlike the
  other menu states, which edit a temp value and write it in `okAction`.
- **Impact:** none on behavior. The two lines are no-ops; the menu writes `timeFormat` to NVS on
  every up/down press.
- **Status:** documentation only (owner's decision). No code change.
- **Models:** same in all three.

### F20 — Layer files are LF in the working copy

- **What:** the layer files under `src/Preferences/` are LF in the working copy, in all three
  models: the six layer headers (`DataPrefs.h` … `UserContent.h`) and, since 2a.3.3, their six
  `.cpp` files (`PrefsViews.cpp`, LF too, was deleted in 2a.3.3). All other
  source files are CRLF in the working copy (`core.autocrlf=true`; the index is LF for all). The
  editor tool writes
  LF, and the files have not been checked out since they were created.
- **Impact:** none on the build or the image. Git warns "LF will be replaced by CRLF the next time
  Git touches it".
- **Status:** closed, no action needed (owner's decision) — working copy only; the index is LF for all files, and a fresh
  checkout makes them CRLF like the rest.
- **Models:** JC6416, JC4020, JC6432.

### F22 — `fromBytes<String>` is not bounded by the value length

Fixed in JC6416/JC4020/JC6432; still open in BA6416, BC6416, JC8040, Laniado (out of refactor
scope).

### F23 — `stamp_app_desc.py`: two docstring lines joined

- **Where:** the module docstring of `stamp_app_desc.py` (all three models).
- **What:** the docstring text that dropped `HARDWARE_VERSION` joined two lines without a space: "…מזהה בוודאותדגם וגרסה — …"
  (should be "בוודאות" + newline + "דגם וגרסה").
- **Impact:** none. Docstring only; the script and the image are not affected.
- **Source:** the file is copied from `ledhaarets-build`, so a fix belongs there and comes in with
  a sync. Not changed here.
- **Models:** same in all three.

### F26 — Preference definition comments disagree with the code

- **Where:** the comments next to the definitions in the layer `.cpp` files.
- **What:** colors "1-7" (code 0..6); `shita` 0..7 (code 0..9); `clockFont` "0-4" in JC6432 (code 0..2);
  `intervalIluy` / `intervalTime` / `intervalInfo` "use in 6416 only" (also used in JC6432); `nerot` "0 - 40"
  (menu 0..60); `timezone` "-12 to 14" (menu −12..12); `nz_lat` / `nz_long` "-90 to 90" / "-180 to 180"
  (menu ±89.99 / ±179.99); `screen` four layouts (JC6432 code two); `brightness` "1-12 multiple by 20 (valid
  0-255)" (menu 20..220).
- **Impact:** none on the image. Misleading for the ranges and the future schema.
- **Status:** documentation only; the comments moved unchanged in 2a.4 (moved-lines rule). To be fixed when
  the ranges are decided (P3).
- **Models:** as listed.

### F27 — Preferences used as an array index without protection (Sync 7, from F25)

- **Where:**
  - `Logic::configStates` (`src/Logic.cpp`): `font_list[displayPrefs.clockFont]` (`font_list[numOfFonts]`,
    `Text.cpp`, 5 entries, JC6432 3), and `color_list[displayPrefs.<color>]` (`color_list[7]`, `Colors.h`)
    for `colorUp`, `colorMiddle`, `colorBottomT`, `colorBottomV` (all three), `colorYom`, `colorParasha`,
    `colorIluy` (JC6416, JC6432), `colorIvri`, `colorLoazi`, `colorParashaV` (JC6432).
  - The `showStateScreen` of `SetZrihaState`, `SetShkiaaState` (`zsMethod`), `SetTalitState` (`talitMethod`),
    `SetAlotState` (`alotMethod`), `SetSozksMgaState`, `SetSoztMgaState` (`sozMgaMethod`), `SetMinhaGState`
    (`minhaGMethod`), `SetPlagState` (`plagMethod`) in `src/States/MinhagState.cpp`: the middle line is
    `…Method[<temp>]`, and `menuAction` loads `<temp>` from the preference (`zriha`, `shkiaa`, `zmanTalit`,
    `alotHashahar`, `sozksMga`, `soztMga`, `minhaG`, `plagMinha`) without a bound. The neighbours (`minus`,
    `plus`) and the up / down actions wrap, so only the first screen is affected.
- **What:** none of these keys is checked by `PREF_OP_WRITE` (P1), so a BLE write stores any byte, and the
  value is used as an index as is. `Logic::configStates` runs in `Logic::init` at every boot (`setup`) and
  again when a menu is left.
- **Impact** (analyzed, not observed on a clock; reached only by a BLE write outside the menu domain):
  - `clockFont` ≥ `numOfFonts`: the pointer is read from the `.data` that follows `font_list` (index 5 in
    JC6416 / JC4020, 3 in JC6432 = the bytes of `Metadata::HWversion`, then `defaultCallback`, …) and used as a
    `GFXfont*` when the clock is drawn. Expected: an exception and a reboot, and because the value stays in
    NVS and is applied at every boot, a boot loop. Recovery only by a BLE write of a valid value in the
    short window after boot, if BLE is up before the first draw (not checked), or by an NVS erase.
  - A color ≥ 7: an `int` is read from the flash `.rodata` after `color_list` (at most 1 KB past it, mapped
    and readable): a wrong color, no crash. The color menu wraps (`% 7`); its first screen draws the marker
    off the circles (`ColorScreen::setColor`, a position, not an index).
  - A method value past its array: the menu's middle line reads `.rodata` past the 2D `const char` array
    (at most 255 × row width) and prints it directly (`Area::addText` → `display->print`, no copy into a
    buffer): garbage text, no crash. The zman under it comes from a `switch` (`getZriha`,
    `Shita::…Methods`), so it falls to the `default` branch.
  - `screen` (JC6432, `MainScreen::setScreen`, called from `Logic::configStates`): a value other than 1 / 2
    calls neither `Big()` nor `Small()`, so the screen areas stay null (not an array index; recorded here
    with the others, to be handled in 2b).
  - The zeet keys index `zeetMethod[numOfZeetCochavin+1]`; the BLE check keeps them at 0..28, inside the
    array (0 is P8). `shita` and `ofek` are checked in BLE.
- **Status:** open. The fix belongs to the "last protection" row of the `roadmap.md` matrix (2b): a bound at
  the index for `font_list` at least, independent of the range check in Preferences.
- **Models:** all three, with the color lists above; `MinhagState.cpp` is the same in all three.

### F30 — Changing `netzClk` does not recompute the countdown start (decisions page)

- **Where:** `startTimeToNetz` (sunrise minus `netzClk` minutes) is computed only in `MainState::setNewDay`.
  `SetTohenBottomLineNetzSet::okAction` writes and calls `configStates`, which updates only
  `showTimeToNetz` (`netzClk != 0`).
- **Effect:** changing the minutes (for example from 10 to 20) takes effect only at the next day computation.
  Turning it on or off takes effect at once.
- **Status:** open; in production `v7.10` as well. The `apply` proposed in the decisions page (the C6 line
  and D) fixes it, as an intended behavior change.
- **Models:** all three.

### F31 — Cancel in the font editor does not restore the font (decisions page)

- **Where:** `SetFontState::upAction` / `downAction` write `mainScreen.clockFont` on every press (a preview),
  and `SetFontState::showStateScreen` sets `bl.mainState.morphing` by the temp value. On leaving with the menu
  button, `SetFontState::menuAction` restores only `fontTemp`.
- **Effect:** after scrolling and going back without OK, the main screen shows the last font scrolled to,
  until the next `configStates` (boot, or OK in an editor that calls it), while the stored value is the old
  one. `morphing` also stays on if the scrolling stopped on the morphing font (4; 0 in JC6432), since
  `MainState::showStateScreen` only turns it on.
- **Status:** open; in production `v7.10` as well. The preview mechanism (P16) fixes it: the cancel runs the
  `apply` again with the original value.
- **Models:** all three.

### F32 — Turning BLE off lasts only until the next disconnect (decisions page)

- **Where:** `bleApplyState(false)` (`BLE/Bluetooth.cpp`) only stops advertising; it does not end an existing
  connection. `onDisconnect` calls `NimBLEDevice::startAdvertising()` without checking `bt`. `setup` calls
  `initBluetooth` only when `bt` = 1.
- **Effect:**
  - Turning BLE off while a client is connected (always, from BLE; from the menu, when a client is
    connected) is undone at the disconnect. BLE is really off only after the next boot.
  - Turning BLE on from the menu after a boot with `bt` = 0 calls `getAdvertising()->start()` without
    `initBluetooth`. What happens then needs a check on a clock.
  - For the decision on `bt` ("Decisions"): a BLE write of 0 does not disconnect the app, but after a power
    cut the clock comes up without BLE.
- **Status:** open; in production `v7.10` as well. **Handled separately, not as part of the current
  refactor** (owner, 30.11.2026).
- **Models:** all three.

### F33 — JC4020: `upLine` has no effect outside its editor (decisions page)

- **Where:** in JC4020 `upLine` is read only by its editor (`SetTohenUpLine`) and by the C8 line of
  `configStates`. Nothing on the main screen reads it. `SetTohenUpLine::okAction` calls `configStates`.
- **Effect:** the preference can be set, and changes nothing on the main screen.
- **Also:** `pref-table-mapping.md` §1.5 said "W בלבד; נקרא בציור" for it; corrected there.
- **Status:** open; for the owner (remove the editor, or connect it to the display).
- **Models:** JC4020 (JC6416 and JC6432 have no editor and no reader).

### F35 — JC6416: the frame of Up covers the empty Gregorian date when `dateFormat` = 8 (Sync 9)

- **Where:** `ColorUpLine::showStateScreen` / `stateLoop` (`States/ColorState.cpp`) frame `loaziDate` and
  `ivriDate`. With `dateFormat` = 8 the Gregorian date text is empty (`display-elements-mapping.md` §1.1).
- **Effect:** in the color menu the frame of Up also covers an area that shows nothing.
- **Desired** (owner, 3.12.2026): with `dateFormat` = 8 the frame covers only the Hebrew date.
- **Status:** open, not done. Found in the display mapping (§4.2); JC6432 got its frames per layout in 7.11a.
- **Models:** JC6416.

### F36 — השוואת `getBircatHashanim()` למחרוזת `""` היא השוואת מצביעים (שדרוג שרשרת הכלים)

- **איפה:** `MainState::infoSetRegularDay` (`States/MainStateInfoSets.cpp`, JC6416 ו-JC4020, פעמיים בכל אחד),
  `MainState::infoSet_1_RegularDay` (`States/MainStateInfoSets1.cpp`, JC6432) ו-`MainState::infoSet_2_RegularDay`
  (`States/MainStateInfoSets2.cpp`, JC6432, פעמיים): `if(dayInfo.getBircatHashanim() != "")`.
  `DayInfo::getBircatHashanim` מחזירה `const char*`: אחת המחרוזות של `strings`, או `""` כשאין ברכת השנים.
  נמצא באזהרת `-Waddress` של הקומפיילר החדש ("comparison with string literal results in unspecified
  behavior"); הקומפיילר הישן לא הדפיס אותה כי לא נבנה עם `-Wall`.
- **השפעה:** ההשוואה היא בין שתי כתובות: ה-`""` שב-`DayInfo.cpp` וה-`""` שבקובץ הקורא. היא נכונה רק אם
  ה-linker ממזג את שתי המחרוזות לכתובת אחת. הוא עושה זאת בדרך כלל (קטעי `.rodata.str` ניתנים למיזוג), אבל
  השפה לא מבטיחה זאת. אם לא ימוזגו, התנאי תמיד אמת, וביום בלי ברכת השנים השעון מציג את חצי השורה של "משיב
  הרוח / מוריד הטל" וחצי שורה ריק, במקום שורה מלאה (או "שבת ראש חודש"). לא נבדק בשעון באיזו בנייה זה קורה.
- **רצוי:** בדיקה של תוכן ולא של כתובת, למשל `getBircatHashanim()[0] != '\0'`.
- **סטטוס:** פתוח. החלטת הבעלים (9.12.2026): לא מתקנים בשדרוג; תיקון נקודתי בהמשך, כמו F24 ו-F25.
- **דגמים:** שלושתם; גם בפרודקשן 7.11.

### F37 — JC6432: אובייקט `Zman` מועבר ל-`%s` ב-`sprintf` (שדרוג שרשרת הכלים)

- **איפה:** `MainState::infoSet_1_Hametz` ו-`MainState::infoSet_1_Hametz1` (`States/MainStateInfoSets1.cpp`):
  `sprintf(strAll, "%s :%s", dayInfo.sofZmanTfilaMga, strings.sofZmanAchilatHametz)`, ובשני
  `dayInfo.sofZmanBeiurHamez`. הארגומנט הראשון הוא `Zman` (מחלקה: שעות, דקות, שניות ו-`totalSec`), לא
  `char*`. נמצא באזהרת `-Wformat` של הקומפיילר החדש. בפרודקשן מ-`992c346` (9.6.2026, "two lines"), כלומר אחרי
  פסח תשפ"ו: הקוד עוד לא רץ בשטח.
- **השפעה (צפויה, לא נבדקה בשעון):** התנהגות לא מוגדרת. `sprintf` קורא את ארבעת הבתים הראשונים של `Zman`
  (שעה, דקה, שנייה ובית ריפוד) ככתובת. זו כמעט תמיד כתובת לא חוקית, ולכן צפויה קריסה (`LoadProhibited`)
  ואתחול. אם בית הריפוד מקרי יוצא כתובת חוקית, יוצג זבל. הסט מוצג בערב פסח בין 1:00 ל-13:00 כש-`moadim` = 1
  (`flaginfoSet_1_Hametz` / `flaginfoSet_1_Hametz1`), כך שבחלון הזה צפויות קריסות חוזרות בכל פעם שסבב
  המידע מגיע לסט. JC6416 ו-JC4020 מציגים את שני הסטים האלה בקוד אחר, בלי הבעיה.
- **רצוי:** לעצב את הזמן כמו בשאר הסטים (`Zman::toString` למחרוזת זמנית, ואותה ל-`%s`).
- **מועד יעד** (הבעלים, 9.12.2026): גרסה מתוקנת יוצאת לשטח מספיק זמן לפני פסח תשפ"ז (אפריל 2027), כדי
  שהלקוחות יספיקו לעדכן.
- **סטטוס:** פתוח. החלטת הבעלים (9.12.2026): מתועד וממתין לטיפול; לא בשדרוג, תיקון נקודתי בהמשך. מתוקן
  בפרודקשן 7.12 (הבעלים, 10.12.2026), ונכנס ל-repo בסנכרון הבא כ-hotfix port.
- **דגמים:** JC6432; גם בפרודקשן 7.11.

### F38 — `initPlace`: הבדיקה `idx<0` תמיד שקר (שדרוג שרשרת הכלים)

- **איפה:** `initPlace` (`DB/Place.cpp`): `uint8_t idx = dataPrefs.place.ofek; if(idx<0 || idx>=numOfOfeks)`.
  נמצא באזהרת `-Wtype-limits` של הקומפיילר החדש.
- **השפעה:** אין. `idx` הוא `uint8_t` ולא יכול להיות שלילי; החלק `idx>=numOfOfeks` מכסה כל ערך לא חוקי.
  רק קוד מת.
- **רצוי:** להסיר את `idx<0`.
- **סטטוס:** פתוח. החלטת הבעלים (9.12.2026): לא מתקנים בשדרוג; תיקון נקודתי בהמשך.
- **דגמים:** שלושתם; גם בפרודקשן 7.11.

### F39 — JC6432: בימים 1–6 של העומר סבב המידע מציג מסך ריק (שדרוג שרשרת הכלים)

- **איפה:** `MainState::flaginfoSet_1_Omer1` (`States/MainStateInfoSets1.cpp`): `f && dayInfo.omer >= 7;` היא
  פקודה בלי השפעה (חסר `f =`), ולכן התנאי `omer >= 7` לא חל והסט מוצג בכל ימי העומר. נמצא באזהרת
  `-Wunused-value` של הקומפיילר החדש, בסיווג בסיס האזהרות (`docs/toolchain.md` §6), אחרי שהבעלים קבע את
  F36–F38. בפרודקשן מ-`21087bd` (9.6.2026, "618"), כלומר אחרי העומר של תשפ"ו: עוד לא נראה בשטח.
- **השפעה:** `infoSet_1_Omer1` מציג את השורה השנייה של `DayInfo::getOmer` ("שהם ... שבועות ... ימים"). בימים
  1–6 השורה הזו ריקה בכל העדות (`line2_base` / `line2_baladi`), ולכן בסבב המידע יש מסך מידע ריק בכל פעם שהסבב
  מגיע לסט.
- **רצוי:** `f = f && dayInfo.omer >= 7;`, כמו שהקוד מתכוון.
- **מועד יעד** (הבעלים, 9.12.2026): גרסה מתוקנת יוצאת לשטח מספיק זמן לפני פסח תשפ"ז (אפריל 2027; העומר מתחיל
  בפסח), כדי שהלקוחות יספיקו לעדכן.
- **סטטוס:** פתוח. החלטת הבעלים (9.12.2026): מתועד וממתין לטיפול; לא בשדרוג, תיקון נקודתי בהמשך. מתוקן
  בפרודקשן 7.12 (הבעלים, 10.12.2026), ונכנס ל-repo בסנכרון הבא כ-hotfix port.
- **דגמים:** JC6432 (ב-JC6416 וב-JC4020 אין את הסט הזה); גם בפרודקשן 7.11.

### F41 — core dump ישן נכשל בבדיקה בעלייה של 9.0.0 (שדרוג שרשרת הכלים, U4)

- **איפה:** בעלייה של 9.0.0 על שעון הבדיקה: `E (744) esp_core_dump_flash: Core dump data check failed`,
  עם checksum מחושב של SHA-256 ו-checksum בתמונה בפורמט CRC32.
- **הסבר:**
  - שתי הליבות שומרות core dump ב-flash ובודקות אותו בעלייה (`ESP_COREDUMP_ENABLE_TO_FLASH`,
    `ESP_COREDUMP_CHECK_BOOT`), במחיצה `coredump` של 64KB ב-`0xFF0000`. המחיצה זהה בשתי הליבות
    (`default_16MB.csv`).
  - 2.0.17 כותבת ELF עם CRC32. ב-IDF 6.1.1 האפשרות `ESP_COREDUMP_CHECKSUM_CRC32` לא קיימת, והבדיקה היא
    SHA-256.
  - במחיצה של השעון הזה נשאר dump שבנייה על 2.0.17 כתבה בקריסה כלשהי בעבר. ב-6.12.0 הבדיקה שלו עוברת,
    וההודעה "Found core dump" היא ברמת info, שלא מודפסת.
- **השפעה:**
  - על העלייה אין. שורת שגיאה בכל עלייה, עד שקריסה חדשה דורסת את ה-dump או עד שהמחיצה נמחקת.
  - שעונים בשטח שקרסו פעם על 7.x יראו אותה שורה אחרי העדכון.
  - קריסה על 9.0.0 כותבת dump בפורמט החדש.
- **רצוי:** לא בשדרוג. רעיון: למחוק את ה-dump הישן בעלייה הראשונה של הדור החדש
  (`esp_core_dump_image_erase`), אחרי שמשתמשים בו או מוותרים עליו. השימוש ב-core dump לאבחון קריסות אצל
  לקוחות: P21.
- **סטטוס:** פתוח; תיעוד.
- **דגמים:** שלושתם (אותה הגדרה ואותה מחיצה).

### F42 — כלי הבנייה מפיץ את ה-bootloader שנבנה, לא את זה שב-`conf` (שדרוג שרשרת הכלים)

- **איפה:** `build_tool.py`, מחוץ ל-repo (קריאה בלבד, 10.12.2026):
  - `stage_collect`, `stage_merge` ו-`stage_usbmanifest` לוקחים את `bootloader.bin` מ-`.pio` של הדגם.
  - `conf\bootloader_dio_80m.bin` משמש רק להשוואה לצורך מידע.
  - `find_boot_app0` מעדיף את תיקיית הליבה שבשמה אין `@`.
- **מה מצאנו** (SHA-256, 16 התווים הראשונים, בכל תיקיות הגרסה של `build`):
  - **A:** `9B2C7B40769A7F1B`, 17,408 בתים. ב-`conf`, וב-installers עד 7.00.
  - **B:** `0957B3CFDBD1A650`, 17,568 בתים, נבנה ב-6.12.0. ב-`common\7xx`, ב-`*_merged.bin` ב-`0x1000` וב-`temp`,
    מ-7.01 עד 7.11.
  - **C:** `063D3B00CB23891B`, 23,536 בתים, נבנה ב-9.0.0.
- **השפעה:**
  - ב-repo נכתב שהתקנה בכבל צורבת את A מ-`conf`. זה הופיע ב-`toolchain.md` §2, בבדיקה 11 וב-"Decisions",
    "שדרוג שרשרת הכלים". בפועל מ-7.01 הכלי מפיץ את B.
  - בפרויקטים על 9.0.0 הכלי היה מפיץ את C בלי שום בדיקה.
  - `find_boot_app0` לוקח היום את `boot_app0` מחבילת 9.0.0, גם בבנייה של 6.12.0. התוצאה נכונה רק כי הקובץ זהה
    בבתים בכל הליבות.
- **סטטוס:**
  - המסמכים תוקנו ב-10.12.2026.
  - הבעלים החליט על C בגרסה 8, ועל חסימה של הכלי לבנייה ב-9.0.0 עד התיקון. התיקון: `toolchain.md` §9.4.
- **דגמים:** שלושתם (קובץ משותף).

## Findings — app side (for information)

Found while testing the firmware; the app is outside this repo. No firmware change. Numbered AF#, not reused.

### AF1 — App preferences are not reset between connections (2b.1.x)

- **Where:** the app, `syncModifiedPreferences` and `AppPreferences` (as reported by the owner).
- **What:** after a reset of the clock's preferences and a reconnect in the same app session, `homa` and
  `hul` stay on in the app while the clock and its menu show them off. `syncModifiedPreferences` reads only
  the preferences that differ from the default (the indexes from `PREF_OP_SYNC`), but `AppPreferences` keeps
  the values of the previous connection. The same happens when switching between two clocks and after the demo
  mode.
- **Status:** fixed in the app by the owner: `resetToDefaults` after a successful `getModifiedIndices`.
- **Firmware:** none; SYNC behaves as documented (`ble.md`).

### AF1b — The content, zmanim and place tabs load their values only in `initState` (2b.2.x)

- **Where:** the app, the three settings tabs (as reported by the owner).
- **What:** a tab that is open during a reconnect keeps showing the old values. Saving from it writes them back
  to the clock and overwrites, for example, a reset of the preferences.
- **Fix (owner, for the app stage):** listen to `preferencesStream` and reload when there is no unsaved edit
  (and not during a save).
- **Firmware:** none.

### AF2 — A place abroad gets `nz_hul` = 1, the US DST dates (2b.2.x, observation)

- **What:** a place abroad (for example Dubai) gets `nz_hul` = 1, that is the US daylight-saving dates. In a
  place without daylight saving this moves the time by mistake.
- **Related:** the change of the meaning of `nz_hul` to a region (including a "no daylight saving" region).
  Recorded as an observation; nothing decided; see "Decisions", "The place model".
- **Firmware:** none in this stage (the city table and the custom-place editors write `nz_hul` as before).

### AF3 — App tasks from the owner's decisions after the uniform-table mapping (29.11.2026)

- **What (tasks for the app, decided by the owner):**
  - Read back the derived preferences after choosing a city.
  - Show an error when the clock rejects a write ("Decisions", "Preference feedback").
  - With the place model ("Decisions", "The place model"; done in production 7.11):
    - the version check: `const String MIN_SW_VERSION_PLACE_MODEL = '7.11';` in
      `lib/config/core_protocol.dart`, and in `ManufacturerData`
      `bool get supportsPlaceModel => isSwVersionAtLeast(MIN_SW_VERSION_PLACE_MODEL);`. The tasks below
      apply only when `supportsPlaceModel`; older firmware keeps the current behavior (`ble.md` §9);
    - when the map identifies a city, only `ofek` is sent;
    - the place group stops writing `hul`;
    - the place group stops writing `shaonKaiz`, as with `hul` (3.12.2026, "Decisions", "The place rows");
    - after a write of `ofek` ≠ 0, read back `nz_lat`, `nz_long`, `nz_height`, `timezone`, `nz_hul`, `homa`,
      `nerot`, `hul`, `textPlace`;
    - a manual edit does not send `ofek` = 0: **postponed** to the firmware with the uniform table (7.11
      still expects `ofek` = 0 from the app's manual edit, owner's decision);
    - `timeZoneId` is mapped to the region (`nz_hul`); with the region change, not in 7.11.
  - Do not show `bt` (an interface rule, "Decisions", 30.11.2026).
  - Limit the place name (`textPlace`) to 19 characters, instead of 70 (3.12.2026, "Decisions", "The place
    rows"; the firmware cuts a longer name to 19 from 2b.3).
  - To decide in the app stage: apply at once or a save button, and rate limiting on sliders ("Preference
    feedback", 30.11.2026).
- **Related:** AF1b (the tabs reload when the provider's preferences change), already recorded.
- **Firmware:** the error screen, as decided; the place model is in production 7.11 (Sync 8).
