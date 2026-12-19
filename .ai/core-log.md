## 1 COMMIT Unreleased 2026-12-18T19:11:38-07:00

#### Coming From:

Unreleased 8cdcbb2

#### Purpose:

Archive the full 100-entry active log with the required handoff, and merge upstream `af56539` (PR #30: Linux `.rar` mod import through libarchive and the 800x600 YR checks) into the fork's `main` with the affected Linux checks rerun.

#### Outcome:

The active log's 100 entries (numbers 1-100, `8cdcbb2` its last commit) were archived as `.ai/archived_logs/core-log-2026-12-18T19-11-24.tar.gz` and the active log restarted with this handoff as entry 1. Upstream `af56539` (the merge of lastowl's PR #30) was merged into `main` as a merge commit with the fork's 9 commits since `f94dd5b` as the first parent, bringing libarchive built on Linux (`platform/sdl/libarchive/linux/config.h`, `CMakeLists.txt` building libarchive for `RA2_LINUX`), `platform/sdl/mod_import.cpp` unpacking `.rar` on Linux with a fallback to glibc's `C.UTF-8` locale, the `mod-import` and `mod-import-build` ctests defined on Linux (169 tests in all), upstream's `yr-native-skirmish-smoke`, `-zoom-abort`, `-skirmish-score`, `-controls`, `-map-zoom` and `-interface-size` scripts pinning `ScreenWidth=800`/`ScreenHeight=600` in their write folder's RA2MD.INI, and upstream's rewritten `docs/linux-port-notes.md` Known issues. The two conflicts were resolved by keeping the fork's `yr/tests/yr_controls.py` (its `SETTINGS` block does the same pin) and taking upstream's Known issues text; the three auto-merged YR scripts that had gained a duplicate RA2MD.INI write (`yr_interface_size.py`, `yr_map_zoom.py`, `yr_skirmish_score.py`) dropped upstream's copy in favour of the fork's existing `SETTINGS` block. `docs/linux-port-notes.md` gained a paragraph recording the merge and the rerun, and its OS-seams line now says `mod_import.cpp` unpacks with zlib and libarchive. `build/conv` rebuilt cleanly and the 8 affected ctests passed on it, 4 in parallel: `mod-import-build` (0.86 s), `mod-import` (0.03 s), `yr-native-skirmish-smoke` (75.41 s), `yr-native-zoom-abort` (70.38 s), `yr-native-skirmish-score` (110.37 s), `yr-native-map-zoom` (121.28 s), `yr-native-interface-size` (150.94 s) and `yr-native-controls` (241.13 s) (`/tmp/ctest-merge-affected.log`). Live state: `main` carries this merge commit, `fork/main` stayed at `8cdcbb2` until this cycle was pushed, and the merged tree's full suite has not been rerun beyond those 8 tests; the full suite's last pass was 167 tests on `8cdcbb2` (archived log entry 100). Core-syntax audit passed: `.ai/core.md` is unchanged, the archive is under `.ai/archived_logs` as the capacity rule requires, entry 1 uses the canonical six sections in order in the handoff COMMIT format with `N/A` where a stage does not apply, the active log holds 1 entry against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

PR #32 (`linux-release-tarball`) sits on `f94dd5b` and wants a rebase onto this merge before review; the fork-only fixes listed in archived log entry 93 are not yet offered upstream; the owner's play-test acceptance of lane P111 (the present freeze) and the small audio and LAN open items remain open. A full-suite run of the merged tree on `build/conv` has not been done.

#### Files Modified:

- CMakeLists.txt
- THIRD_PARTY.md
- docs/linux-port-notes.md
- platform/sdl/libarchive/linux/config.h
- platform/sdl/mod_import.cpp
- yr/tests/yr_skirmish_smoke.py
- yr/tests/yr_zoom_abort.py

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 2 COMMIT Unreleased 2026-12-18T19:44:42-07:00

#### Coming From:

Unreleased 0b6bb65

#### Purpose:

Open the first of the fork-only bug fixes against upstream as its own pull request, starting with the fullscreen and resolution-change crash, and correct the backlog list where a fix was found already covered upstream.

#### Outcome:

The first upstream pull request from the fork-only backlog is open as PR #36 (`pr/host-renderer-reset`, branch from upstream `af56539`, one commit, two files): `platform/sdl/host.cpp` drops the picture and HD-overlay textures (zeroing their sizes) and redraws on SDL's `RENDER_DEVICE_RESET`/`RENDER_TARGETS_RESET` events and on fullscreen enter/leave, and adds `ra2_sdl_host_mode_changed()` to clear `deferred_pending`, drop the textures and mark the layout dirty; `port/src/user32.cpp` calls that weak hook from `display_mode_changed`. On the PR branch `build/conv` built cleanly and four tests passed in parallel: `ra2-native-resolution` (172.13 s), `ra2-native-window-resize` (71.71 s), `yr-native-window-resize` (75.43 s) and `ra2-main-hd-vehicles` (44.86 s) (`/tmp/ctest-pr-reset.log`); `main` is back on `0b6bb65` with `build/conv` rebuilt to match. While preparing the backlog the YR twins item was tested and withdrawn: building upstream `af56539` without the fork's `yr/glue/yr_twins.cpp` lines linked with no traps, because upstream resolves `NukeFlash::IsFadingIn`, `ChronoScreenEffect::Active`, `PsyDom::Active`, `OwnerDraw::WideToCharString`, `INIClass::GetTechnoType` and `HouseClass::IonSensitivesShouldBeOffline` to the vendor tree's `FUN_*` definitions by address alias (344 aliases vs 338 with the twins), so the fork's twins are redundant on the current vendor pin. Core-syntax audit passed: `.ai/core.md` is unchanged, this is entry 2 with the six canonical sections in order and the log holds 2 of 100 entries.

#### Next Steps:

Open the remaining fork-only fixes one PR at a time against upstream `main`: the empty-surface Lock (P106/P109), the `ldprgmgr` null check, the `ownrdraw` `WM_TIMER` row, the `user32` class-name casing, the click suppression outside dialogs, the list box wheel and keyboard, the `mouse_move` button flags, the present throttle, the nominal display size, the focus default with P110, the Scale movies enhancement, the software-renderer option and the two test fixes; the two fixup-json items and PR #33 append at the same tail of the fixups files, so whichever lands second will need a small conflict resolution. PR #32 still awaits the glibc, libc++ and `--launcher` review items, and the full 169-test suite has not been rerun on the merged tree.

#### Files Modified:

- platform/sdl/host.cpp
- port/src/user32.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 3 COMMIT Unreleased 2026-12-18T20:09:42-07:00

#### Coming From:

Unreleased 5ee32af

#### Purpose:

Open the second fork-only bug fix against upstream as its own pull request: the empty-surface Lock that produced a null base plus a pixel offset.

#### Outcome:

PR #37 (`pr/ddraw-empty-lock`, branch from upstream `af56539`, one commit `93ac53b`, two files) is open upstream: `port/src/ddraw_dsound.cpp` makes `Lock` refuse a surface with an empty pixel buffer with `DDERR_SURFACELOST` and a null `lpSurface` (lane P106, optional `RA2_NATIVE_LOCK_LOG` line), and `yr/fixups.json` adds the `DSurface::Lock` null-`LockPtr` guard (lane P109) that covers a stale `LockPtr` while `LockCount` is not zero; the generated `build/conv/gen-yr/units/dsurface.cpp` shows the guard at line 396, and the fixups list is at 344 rows, matching `main`. On the PR branch `build/conv` built cleanly and four tests passed in parallel: `ra2-native-menu-zoom` (164.38 s), `ra2-native-window-resize` (72.00 s), `yr-native-skirmish-smoke` (75.43 s) and `ra2-main-hd-vehicles` (44.93 s) (`/tmp/ctest-pr-lock.log`); `main` is back on `5ee32af` with `build/conv` rebuilt. The P109 row is appended at the tail of `yr/fixups.json` as on `main`, so it will conflict with lastowl's PR #33 (which appends at the same tail) if both land; the fork's nominal-size hunk in `port/src/ddraw_dsound.cpp` was left for its own PR. Core-syntax audit passed: `.ai/core.md` is unchanged, entry 3 has the six canonical sections in order and the log holds 3 of 100 entries.

#### Next Steps:

Next fork-only PR: the `ldprgmgr.cpp` null check in `yr/fixups.json` (skirmish loading crash for non-Battle game modes), then the `ownrdraw` `WM_TIMER` row, the `user32` class-name casing, the click suppression outside dialogs, the list box wheel and keyboard, the `mouse_move` button flags, the present throttle, the nominal display size, the focus default with P110, the Scale movies enhancement, the software-renderer option and the two test fixes. PRs #36 and #37 await review; PR #32 still awaits the glibc, libc++ and `--launcher` review items; the full 169-test suite has not been rerun on the merged tree.

#### Files Modified:

- port/src/ddraw_dsound.cpp
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 4 COMMIT Unreleased 2026-12-18T20:28:50-07:00

#### Coming From:

Unreleased 20308f5

#### Purpose:

Open the third fork-only bug fix against upstream as its own pull request: the null-entry dereference in YR's `LoadProgressMgr::Draw` that crashed a skirmish loading screen for any game mode other than plain Battle.

#### Outcome:

PR #38 (`pr/yr-ldprgmgr-null`, branch from upstream `af56539`, one commit `3b03154`, one file) is open upstream: `yr/fixups.json` gains one row for `src/ldprgmgr.cpp` (`entry != NULL &&` before the `Text48`/`Text44` check). The defect was confirmed on upstream's vendor tree: `vendor/ra2-decomp/src/ldprgmgr.cpp` line 559 dereferences `entry` after `FUN_0049E400` returns false without writing `*out`, and the generated `build/conv/gen-yr/units/ldprgmgr.cpp` shows the guard at line 560. On the PR branch `build/conv` built cleanly and four YR tests passed in parallel: `yr-native-skirmish-layout` (47.11 s), `yr-native-skirmish-smoke` (75.36 s), `yr-native-skirmish-score` (110.42 s) and `yr-native-skirmish-long` (640.41 s) (`/tmp/ctest-pr-ldprgmgr.log`); those runs select Battle, so the non-Battle branch itself was not exercised by an automated test, as stated in the PR body. `main` is back on `20308f5` with `build/conv` rebuilt. The row is appended at the tail of `yr/fixups.json`, so it conflicts with PRs #33 and #37 at merge time. Core-syntax audit passed: `.ai/core.md` is unchanged, entry 4 has the six canonical sections in order and the log holds 4 of 100 entries.

#### Next Steps:

Next fork-only PR: the `ownrdraw` `WM_TIMER` forwarding row (`ra2/fixups.json` and `yr/fixups.json`), then the `user32` class-name casing, the click suppression outside dialogs, the list box wheel and keyboard, the `mouse_move` button flags, the present throttle, the nominal display size, the focus default with P110, the Scale movies enhancement, the software-renderer option and the two test fixes. PRs #36, #37 and #38 await review; PR #32 still awaits the glibc, libc++ and `--launcher` review items; the full 169-test suite has not been rerun on the merged tree.

#### Files Modified:

- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 5 COMMIT Unreleased 2026-12-18T20:44:21-07:00

#### Coming From:

Unreleased 91f6c31

#### Purpose:

Open the fourth fork-only bug fix against upstream as its own pull request: the `WM_TIMER` drop in the owner-draw default handler that stopped the skirmish setup's status line from typing while a country combo's drop list was open.

#### Outcome:

PR #39 (`pr/ownrdraw-wm-timer`, branch from upstream `af56539`, one commit `1657dea`, two files) is open upstream: one row each in `ra2/fixups.json` and `yr/fixups.json` for `src/ownrdraw.cpp`, dropping `WM_TIMER` from the forced `forward = FALSE` list so the status static's 15 ms reveal timer reaches the handler when a combo drop list is open. Upstream has the code in both vendor trees (`vendor/ra2-decomp/src/ownrdraw.cpp:5650`, `vendor/ra2-rebuild/src/ownrdraw.cpp:5629`). On the PR branch `build/conv` built cleanly and the generated files show the row (`gen/units/ownrdraw.cpp:5635`, `gen-yr/units/ownrdraw.cpp:5654`); `ra2-native-skirmish` passed (75.37 s) and `yr-native-skirmish-layout` was cancelled mid-run at the owner's direction, so the PR body claims no YR test result. Neither check reproduces the defect (it needs a combo drop list open while the status line types); the fix was confirmed by eye in a played session. The owner objected to the test time spent on fixup-row PRs, so later fixup-only PRs are to be validated by the build and the generated code alone unless asked. `main` is back on `91f6c31` with `build/conv` rebuilt. Both rows sit at the tail of their fixups files, so they conflict with PRs #33, #37 and #38 at merge time. Core-syntax audit passed: `.ai/core.md` is unchanged, entry 5 has the six canonical sections in order and the log holds 5 of 100 entries.

#### Next Steps:

Next fork-only PR: the `user32` class-name casing (`canonical_class`), then the click suppression outside dialogs, the list box wheel and keyboard, the `mouse_move` button flags, the present throttle, the nominal display size, the focus default with P110, the Scale movies enhancement, the software-renderer option and the two test fixes. PRs #36, #37, #38 and #39 await review; PR #32 still awaits the glibc, libc++ and `--launcher` review items; the full 169-test suite has not been rerun on the merged tree.

#### Files Modified:

- ra2/fixups.json
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---
