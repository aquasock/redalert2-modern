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

## 6 COMMIT Unreleased 2026-12-18T21:49:14-07:00

#### Coming From:

Unreleased ab8b16d

#### Purpose:

Address Mike's three review items on PR #32 (the Linux release tarball): lower the glibc floor, link libc++ statically (or name the package), and mention `--launcher`, rebasing the branch onto upstream `af56539`.

#### Outcome:

PR #32's branch `linux-release-tarball` was rebased onto `af56539` (clean; three commits `2810d64`, `8329512`, `08d8a08` replayed) and a fourth commit `8a1ec8b` added and force-pushed to `fork`. Glibc floor: `thread_id` already used `syscall(SYS_gettid)` on current main; the remaining 2.43 symbol was `sqrtf`, so `port/src/os_linux.cpp` gained `__wrap_sqrtf` calling `sqrtf@GLIBC_2.2.5` through a `.symver` directive, `cmake/linux.cmake`'s `ra2_linux_game_link` and `yr/yr.cmake`'s `ra2_yr_linux_link` pass `LINKER:--wrap=sqrtf`, and `tools/link_closure.py`'s `linux_system_exports` now records versioned exports (`name@VERSION`) so the versioned reference is not turned into a link-closure trap. A build on this Ubuntu 26.04 host (clang 21) now needs 2.38 for all three files (the `__isoc23_strtol`/`__isoc23_sscanf` family from glibc 2.38+ headers under `_GNU_SOURCE`); the script default, README, `docs/PLAYING.md` and the release README now say 2.38, and the script comment notes an Ubuntu 22.04 container build avoids the `__isoc23` symbols and takes `RA2_LINUX_GLIBC=2.35` (no container exists on this machine, so 2.35 is untested). Static libc++: new CMake option `RA2_LINUX_STATIC_LIBCXX` (in `CMakeLists.txt`; finds `libc++.a` and `libc++abi.a` with `clang -print-file-name`, adds `-nostdlib++` and `link_libraries`), passed by `packaging/make_release_linux.sh`, which also refuses a binary whose NEEDED names the shared libc++ runtime; `THIRD_PARTY.md` notes the statically linked libc++. `--launcher` is now mentioned in `README.md`, `docs/PLAYING.md` and `packaging/release/README.txt`. Verified: `packaging/make_release_linux.sh --allow-dirty --game-exe .../game.exe --yr-exe .../gamemd.exe` built from clean in 2m12s, wrote `dist/RA2-linux-x64.tar.gz` (8,116,544 bytes), reported glibc 2.38 for `ra2yr-native`, `ra2-engine.so` and `yr-engine.so`, all three NEEDED only SDL3, zlib, libm, libgcc_s, libc (no libc++.so), both game-exe scans clean, and the tarball's extracted `ra2yr-native --run-to=menu --data-dir /home/vash/Games/.yrcombined` reached the menu milestone (exit 0); the glibc guard failed as intended with `RA2_LINUX_GLIBC=2.37` (`/tmp/rel32-build.log`, `/tmp/rel32-guard.log`, `/tmp/rel32-run.log`). PR #32's body was updated to the new state and a reply comment posted (2026-12-18). `main` is back on `ab8b16d` with `build/conv` rebuilt. Core-syntax audit passed: `.ai/core.md` is unchanged, entry 6 has the six canonical sections in order and the log holds 6 of 100 entries.

#### Next Steps:

Await Mike's re-review of PR #32 and the release container on their side. The earlier fork-only PRs #36, #37, #38 and #39 await review; the remaining fork-only backlog (the `user32` class-name casing, click suppression outside dialogs, the list box wheel and keyboard, the `mouse_move` button flags, the present throttle, the nominal display size, the focus default with P110, the Scale movies enhancement, the software-renderer option and the two test fixes) waits for the next session. The full 169-test suite has not been rerun on the merged tree.

#### Files Modified:

- CMakeLists.txt
- README.md
- THIRD_PARTY.md
- cmake/linux.cmake
- docs/PLAYING.md
- packaging/make_release_linux.sh
- packaging/release/README.txt
- port/src/os_linux.cpp
- tools/link_closure.py
- yr/yr.cmake

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 7 COMMIT Unreleased 2026-12-18T22:12:32-07:00

#### Coming From:

Unreleased ca75439

#### Purpose:

Hand the project to a fresh agent at the end of the 2026-12-18 session, with the live branch, PR, build and test state recorded.

#### Outcome:

Handoff state at the end of 2026-12-18. **Remotes:** local and `fork/main` are at `ca75439`, 15 ahead of `origin/main` (`af56539`, Mike's, with lastowl's PR #30 merged) and never behind; the fork's `main` carries the merge of `af56539` plus the fork-only fixes (present throttle, focus default, user32 fixes, P109/P110, Scale movies, software-renderer option, test fixes), the restarted core-log and the docs updates. Do not push `origin` or `wormeyman` (core.md: only aquasock's repos). **Open upstream PRs from the fork (aquasock):** #32 `linux-release-tarball` at `8a1ec8b`, rebased onto `af56539`, MERGEABLE/CLEAN, with the three review items from Mike addressed on 2026-12-18 (glibc floor lowered from 2.43 to 2.38 via `__wrap_sqrtf` in `port/src/os_linux.cpp` plus `LINKER:--wrap=sqrtf` and `link_closure.py` versioned exports; new `RA2_LINUX_STATIC_LIBCXX` option linking `libc++.a`/`libc++abi.a` statically, passed by `make_release_linux.sh` which refuses shared-libc++ binaries; `--launcher` named in the docs), awaiting Mike's re-review; #36 `pr/host-renderer-reset` (SDL renderer reset / mode-change fix, `98a80c8`), #37 `pr/ddraw-empty-lock` (empty-surface Lock / P106/P109, `93ac53b`), #38 `pr/yr-ldprgmgr-null` (`LoadProgressMgr::Draw` null guard, `3b03154`), #39 `pr/ownrdraw-wm-timer` (drop `WM_TIMER` from `forward = FALSE`, `1657dea`), all five open on `meastes/redalert2-modern`; the two fixup-json PRs (#37, #38) and lastowl's #33 append at the tail of `yr/fixups.json`/`ra2/fixups.json`, so the second to land needs a conflict resolution. **Fork-only backlog not yet filed upstream** (next session, one PR each off upstream `main`): `user32` class-name casing (`canonical_class`), click suppression outside dialogs, list-box wheel and keyboard, `mouse_move` button flags, present throttle, nominal display size, focus default with P110, Scale movies enhancement, software-renderer option, `tests/shell_paths.py` lowercase `ra2.ini`, `tests/touch_input.py` cross-pan, `tools/play_session.sh` and `docs/perf-skirmish.md`; the YR twins item was withdrawn on 2026-12-18 (upstream resolves the names to the vendor `FUN_*` definitions by address alias, verified by building `af56539` with the upstream stub: no traps). **Build state:** `build/conv` (Release, clang 21, Ninja, data `/home/vash/Games/.yrcombined`, `RA2_NATIVE_YR_WINDOWS_EXE` set to `build/windows/yr-native.exe`) is rebuilt to `ca75439` and clean; `build/release/linux-one` and `dist/RA2-linux-x64.tar.gz` (8,116,544 bytes) came from `packaging/make_release_linux.sh --allow-dirty` on the PR #32 branch at `8a1ec8b` and are not from `main`; `dist/` is gitignored. **Test state:** the full Linux-native suite last passed 167 tests on `8cdcbb2` with the game folder completed (`expandmd01.mix` symlink, 1.006-patched `ra2.mix`, `ALL01T.sav`/`ALL02S.sav` symlinks); after the `af56539` merge only the 8 affected tests ran (the six YR checks plus `mod-import-build`/`mod-import`, all passed); the full 169-test suite has not been rerun on the merged tree. On the PR #32 branch: `make_release_linux.sh` succeeded and the extracted `ra2yr-native --run-to=menu` reached the menu. Nothing is running. **Owner decisions this session:** test runs on fixup-only PRs are not wanted by default (build + generated-code check only unless asked); PR filing is paused until the next session; the current working tree needs no cleanup. The `archived_logs` tar.gz from this session's rollover is `core-log-2026-12-18T19-11-24.tar.gz` (do not read it without approval). Core-syntax audit passed: `.ai/core.md` is unchanged, entry 7 has the six canonical sections in order with `N/A` stages for a control-only handoff, and the log holds 7 of 100 entries.

#### Next Steps:

Resume the fork-only PR backlog on `main` (start with the `user32` class-name casing in `port/src/user32.cpp`), monitor the five open upstream PRs (#32, #36, #37, #38, #39) and handle their review or merge conflicts, and rerun the full 169-test suite on `build/conv` when wanted. The fork-only fixes stay on `fork/main` until their PRs merge upstream.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 8 COMMIT Unreleased 2026-12-19T19:34:30-07:00

#### Coming From:

Unreleased 2feed8f

#### Purpose:

Sync the local repository with its online upstream by merging `origin/main` (`19fbd8a`) into the fork's `main` with the affected tests rerun.

#### Outcome:

Upstream `origin/main` at `19fbd8a` (21 commits: the merges of PRs #11, #33, #36, #37, #38 and #39, plus `572bded` and `19fbd8a`) was merged into `main` with the fork's 16 commits as the first parent. Four conflicts were resolved. `platform/sdl/enhancements.cpp` keeps both the fork's `ra2_host_set_movie_scale` call and log field and upstream's touch hold, one-shot orders and bug fixes settings. `ra2/fixups.json` takes upstream's Bug fixes enhancement rows for `src/ownrdraw.cpp` (the fork's PR #39 row is superseded by the enhancement-gated form). `yr/fixups.json` takes upstream's rows including `ldprgmgr.cpp` (`PR #38`) and re-appends the fork's lane P110 `Restore_Surface` row, which upstream does not carry. `tests/touch_input.py` combines upstream's `attack-move-oneshot` frame map and cross-case frames with the fork's cross-pan frame counts (240/240/180). `build/conv` rebuilt cleanly; the generated units show the bug-fixes gate in `gen/units/ownrdraw.cpp:5637` and `gen-yr/units/ownrdraw.cpp:5655` and lane P110 in `gen-yr/units/dsurface.cpp:293`. Eleven targeted Linux-native ctests passed, 4 in parallel (`/tmp/ctest-merge19fbd8a.log`): `ra2-native-resolution` (172.13 s), `ra2-native-window-resize` (70.85 s), `yr-native-window-resize`, `ra2-main-hd-vehicles` (44.88 s), `yr-native-skirmish-smoke`, `ra2-main-controls-modern` (43.03 s), `ra2-main-touch-cross-classic` (16.03 s), `ra2-main-touch-cross-modern` (16.10 s), `ra2-main-touch-cross-mouse` (14.11 s), `ra2-main-touch-attack-move` and `ra2-main-touch-attack-move-oneshot` (38.14 s). The full 169-test suite was not rerun, by the owner's decision that a rebase does not require it; the remaining fork-only fixes (user32 class-name casing, click suppression outside dialogs, list box wheel and keyboard, mouse_move flags, present throttle, nominal display size, Scale movies, software-renderer, test fixes) are still not offered upstream. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 8 has the six canonical sections in order, and the log holds 8 of 100 entries.

#### Next Steps:

Update PR #32 (`linux-release-tarball`) off the synced `main`: add Mike's `<features.h>`/`__STDC__` fix to `platform/linux/dialect_linux.hpp` for Ubuntu 22.04 (glibc 2.35 floor), bundle `libSDL3.so.0` with its licence and `RUNPATH $ORIGIN` in the tarball, allow `$ORIGIN` as the only RUNPATH in `make_release_linux.sh`, update the docs to glibc 2.35, build and run the two-game menu smoke test, and reply to the PR. Then resume the remaining fork-only PR backlog one PR per fix.

#### Files Modified:

- platform/sdl/enhancements.cpp
- ra2/fixups.json
- tests/touch_input.py
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 9 COMMIT Unreleased 2026-12-19T19:41:05-07:00

#### Coming From:

Unreleased b96fc2a

#### Purpose:

Address Mike's and Eric's 2026-12-19 review of PR #32 (`linux-release-tarball`): build on Ubuntu 22.04 (glibc 2.35 floor), bundle SDL3 with `RUNPATH $ORIGIN`, and update the docs and notices.

#### Outcome:

PR #32's branch was rebased onto `origin/main` `19fbd8a` and a commit `e285d18` added and force-pushed to `fork` (branch now `linux-release-tarball` at `e285d18`). `platform/linux/dialect_linux.hpp` gained Mike's `<features.h>` block (define `__STDC__` for one include, then undefine it) before the final `#endif`, so glibc 2.35's `<sys/cdefs.h>` accepts clang's MS mode; `packaging/make_release_linux.sh`'s default floor and `README.md`, `docs/PLAYING.md`, `packaging/release/README.txt` and `docs/linux-port-notes.md` now say glibc 2.35. SDL3 is bundled: `packaging/make_release_linux.sh` installs `libSDL3.so.0` beside the three binaries, takes its licence from `RA2_SDL_LICENSE` or `/usr/share/doc/libsdl3-0/copyright`, asserts the glibc floor and missing libraries for it too, requires `RUNPATH` `$ORIGIN` with no `RPATH` and that `ldd` resolves the bundled copy; `yr/combined.cmake` sets `SKIP_BUILD_RPATH` and `LINKER:-rpath,$ORIGIN` on `ra2yr-native`, `ra2-engine` and `yr-engine` on Linux. `tools/host_tools.py` tries versioned LLVM names (`llvm-nm-21`, `llvm-cxxfilt-21`, `clang++-21`, down to 18). `packaging/notices.sh`'s SOURCE.txt and `THIRD_PARTY.md`, `packaging/README.md` describe the bundled SDL. Verified locally on Ubuntu 26.04 (clang 21, glibc 2.43; no container available): `build.sh linux-one` rebuilt cleanly; a trial `packaging/make_release_linux.sh --allow-dirty` with `RA2_LINUX_GLIBC=2.43`, `RA2_SDL_LIB` at an SDL 3.4.2 built from `toolchains/SDL3-3.4.2` (NEEDED only `libm`/`libc`, dlopen backends) and `RA2_SDL_LICENSE=toolchains/SDL3-3.4.2/LICENSE.txt` wrote `dist/RA2-linux-x64.tar.gz` (9.5 MB), all three binaries with `RUNPATH [$ORIGIN]`; `ldd` in the extracted tarball resolved `libSDL3.so.0` to `RA2/libSDL3.so.0`; Red Alert 2 (`--run-to=menu --run-seconds=60`) reached the menu at 13.96 s and Yuri's Revenge (`--game=yr`) at 18.16 s, both exit 0; the glibc guard failed as intended with `RA2_LINUX_GLIBC=2.40` naming `libSDL3.so.0` needing 2.43. The committed 2.35 floor itself is not verified on this machine: the host is glibc 2.43 and the trial README was temporarily set to 2.43; 2.35 depends on Mike's Ubuntu 22.04 container rebuild. The PR body was updated and a reply comment posted (`issuecomment-7879164580`); the Dockerfile was left for a follow-up. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 9 has the six canonical sections in order and the log holds 9 of 100 entries.

#### Next Steps:

Await Mike's container rebuild and merge of PR #32; then resume the remaining fork-only PR backlog on `main` one PR per fix (start with the `user32` class-name casing in `port/src/user32.cpp`), and handle review or merge conflicts on the open PR.

#### Files Modified:

- README.md
- THIRD_PARTY.md
- docs/PLAYING.md
- docs/linux-port-notes.md
- packaging/README.md
- packaging/make_release_linux.sh
- packaging/notices.sh
- packaging/release/README.txt
- platform/linux/dialect_linux.hpp
- tools/host_tools.py
- yr/combined.cmake

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 10 COMMIT Unreleased 2026-12-19T20:03:40-07:00

#### Coming From:

Unreleased 3670258

#### Purpose:

Open the next fork-only fix against upstream as its own pull request: the `GetClassNameA` spelling that left the owner-draw scrollbar unsubclassed and unpainted.

#### Outcome:

PR #41 (`pr/user32-class-casing`, branch from upstream `19fbd8a`, one commit `3c5bdea`, one file) is open upstream: `port/src/user32.cpp` adds `canonical_class()` and stores its answer in `Window::cls` in `CreateWindowExA`, mapping the predefined class names (`Button`, `ComboBox`, `Edit`, `ListBox`, `MDIClient`, `ScrollBar`, `Static`) case-insensitively to their canonical spellings and a registered class to the spelling it was registered with, as Windows' `GetClassNameA` does. The game creates its scrollbar as `CreateWindowExA(..., "Scrollbar", ...)` and its owner-draw `InitializeCtrl` compares `GetClassNameA` with `strcmp` against `"ScrollBar"`; keeping the caller's spelling meant the scrollbar was never subclassed, no owner-draw record was made, and `Scroll_Bar_Proc` was never installed. On the PR branch `build/conv` rebuilt cleanly and three ctests passed: `yr-native-movie-list` (63.59 s), `yr-native-save-dialog` (70.42 s) and `ra2-main-menu-movie` (43.93 s) (`/tmp/ctest-pr-classname.log`); a direct call against `libra2_port.a` confirmed `CreateWindowExA("Scrollbar")` then `GetClassNameA` returns `ScrollBar` (and `"listbox"` returns `ListBox`); the scrollbar's own dialogs were not replayed by hand. `main` is back on `3670258` with `build/conv` rebuilt. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 10 has the six canonical sections in order and the log holds 10 of 100 entries.

#### Next Steps:

Continue the fork-only PR backlog on `main` one PR per fix: click suppression outside modeless dialogs, list-box wheel and keyboard, `mouse_move` button flags, present throttle, nominal display size (`RB_Nominal_Size`), focus default, lane P110 `Restore_Surface`, Scale movies, software-renderer option and the test/tooling fixes; monitor PR #32 and PR #41 and handle review or merge conflicts.

#### Files Modified:

- port/src/user32.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 11 COMMIT Unreleased 2026-12-19T20:12:20-07:00

#### Coming From:

Unreleased b303bc1

#### Purpose:

Open the next fork-only fix against upstream as its own pull request: the modeless-dialog click leak that let clicks on the map around an in-game menu give orders once the menu closed.

#### Outcome:

PR #42 (`pr/user32-click-outside-dialog`, branch from upstream `19fbd8a`, one commit `7345bc1`, one file) is open upstream: `port/src/user32.cpp`'s `DispatchMessageA` mouse routing drops a button message (`WM_LBUTTONDOWN`/`UP`/`DBLCLK`, `WM_RBUTTONDOWN`/`UP`, 0x0201-0x0205) whose hit test (`ra2port_window_at`) lands on the main window while any dialog is visible, reproducing what the full-screen 640x480 menu did; clicks on the dialog or its controls and all motion are unchanged, and a `RA2_NATIVE_MSG_LOG` line names a dropped click. On the PR branch `build/conv` rebuilt cleanly and a scripted Red Alert 2 skirmish at 1920x1080 (Escape in-game menu, dialog 1024x768 at 0,0) logged `click msg 0201 at 1217,447: outside the menu, dropped` for the click on the main window while the click at 967,471 on the dialog was delivered; three ctests passed: `yr-native-movie-list` (63.66 s), `ra2-main-controls-modern` (42.95 s) and `ra2-main-menu-movie` (43.84 s) (`/tmp/ctest-pr-click.log`). `main` is back on `b303bc1` with `build/conv` rebuilt. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 11 has the six canonical sections in order and the log holds 11 of 100 entries.

#### Next Steps:

Continue the fork-only PR backlog on `main` one PR per fix: list-box wheel and keyboard, `mouse_move` button flags, present throttle, nominal display size (`RB_Nominal_Size`), focus default, lane P110 `Restore_Surface`, Scale movies, software-renderer option and the test/tooling fixes; monitor PR #32, PR #41 and PR #42 and handle review or merge conflicts.

#### Files Modified:

- port/src/user32.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 12 COMMIT Unreleased 2026-12-19T20:21:54-07:00

#### Coming From:

Unreleased 0455cae

#### Purpose:

Open the next fork-only fix against upstream as its own pull request: the list box's wheel and keyboard handling that left the owner-draw lists unscrollable by wheel and unselectable by keys.

#### Outcome:

PR #43 (`pr/listbox-wheel-keys`, branch from upstream `19fbd8a`, one commit `c2e68c8`, one file) is open upstream: `port/src/user32.cpp`'s `listbox_proc` now reads and writes the top index through `LB_GETTOPINDEX`/`LB_SETTOPINDEX` on `WM_MOUSEWHEEL` (clamped to `count - visible`, the rows that fit) instead of its private `w->top` field that `OwnerDraw::List_Proc` does not read, and handles `WM_KEYDOWN` for `VK_UP`/`DOWN`/`PRIOR`/`NEXT`/`HOME`/`END`, moving the selection with `LB_GETCURSEL`, scrolling the top index only as needed to keep it in view, and calling `LB_SETCURSEL` to repaint and notify the owner. On the PR branch a direct call against `libra2_port.a` on a 13-item ListBox (8 rows visible) showed the wheel moving `LB_GETTOPINDEX` 0 -> 1 and clamping at 5, `VK_DOWN` moving `LB_GETCURSEL` 5 -> 6 with top kept at 5, and `VK_END` selecting 12 keeping top 5; in Yuri's Revenge through the menus to Options > Sound's theme list, pressing Down logged `WM_KEYDOWN 0x28` on the list box followed by `LB_GETCURSEL` (4), `LB_GETTOPINDEX` (0) and `LB_SETCURSEL` 5, so the selection moved. `build/conv` rebuilt cleanly and three ctests passed: `yr-native-movie-list` (63.57 s), `yr-native-save-dialog` (70.42 s) and `ra2-main-menu-movie` (44.05 s) (`/tmp/ctest-pr-listbox.log`). `main` is back on `0455cae` with `build/conv` rebuilt. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 12 has the six canonical sections in order and the log holds 12 of 100 entries.

#### Next Steps:

Continue the fork-only PR backlog on `main` one PR per fix: `mouse_move` button flags, present throttle, nominal display size (`RB_Nominal_Size`), focus default, lane P110 `Restore_Surface`, Scale movies, software-renderer option and the test/tooling fixes; monitor PR #32, #41, #42 and #43 and handle review or merge conflicts.

#### Files Modified:

- port/src/user32.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 13 COMMIT Unreleased 2026-12-19T20:33:36-07:00

#### Coming From:

Unreleased c49e883

#### Purpose:

Open the next fork-only fix against upstream as its own pull request: WM_MOUSEMOVE carrying the held-button flags that the game's trackbar subclass reads to keep a drag alive.

#### Outcome:

PR #44 (`pr/mouse-move-button-flags`, branch from upstream `19fbd8a`, one commit `0868bdb`, one file) is open upstream: `platform/sdl/host.cpp`'s `mouse_move` now posts `WM_MOUSEMOVE` with `wParam` carrying `MK_LBUTTON`/`MK_RBUTTON` from `button_down[0..1]`, as Windows sends it, instead of a bare 0; `OwnerDraw::Trackbar_Proc` otherwise falls from its move case into its `WM_LBUTTONUP` case when bit 0 is clear and ends every slider drag at the first motion. On the PR branch `build/conv` rebuilt cleanly and a scripted drag on Yuri's Revenge's Options Difficulty trackbar with `RA2_NATIVE_MSG_LOG=2` showed the control receiving `WM_MOUSEMOVE` with `wParam 0` before the press, `wParam 1` (`MK_LBUTTON`) for the drag motions after `WM_LBUTTONDOWN`, then `WM_LBUTTONUP`; three ctests passed: `yr-native-movie-list` (63.62 s), `ra2-main-controls-modern` (43.23 s) and `ra2-main-menu-movie` (44.29 s) (`/tmp/ctest-pr-mousemove.log`). `main` is back on `c49e883` with `build/conv` rebuilt. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 13 has the six canonical sections in order and the log holds 13 of 100 entries.

#### Next Steps:

Continue the fork-only PR backlog on `main` one PR per fix: present throttle, nominal display size (`RB_Nominal_Size`), focus default, lane P110 `Restore_Surface`, Scale movies, software-renderer option and the test/tooling fixes; monitor PRs #32, #41, #42, #43 and #44 and handle review or merge conflicts.

#### Files Modified:

- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 14 COMMIT Unreleased 2026-12-19T20:40:58-07:00

#### Coming From:

Unreleased 40695ec

#### Purpose:

Open the next fork-only fix against upstream as its own pull request: capping new presents to one per display refresh so pointer motion no longer starves the game's own frame under vsync.

#### Outcome:

PR #45 (`pr/present-throttle`, branch from upstream `19fbd8a`, one commit `33b13e2`, one file) is open upstream: `platform/sdl/host.cpp`'s `present_now` limits a new picture (`pixels != nullptr`) to one present per display refresh, reading the period from the window's current display mode (`refresh_rate_numerator`/`denominator`, else `refresh_rate`, else 60 Hz) and keeping an early request pending through `deferred_pending` rather than dropping it; re-presents of the existing texture (`pixels == nullptr`) are not throttled, and `RA2_NATIVE_PRESENT_COUNT=1` prints presents a second. On the PR branch `build/conv` rebuilt cleanly and a scripted pointer motion over Yuri's Revenge's main menu with `RA2_NATIVE_PRESENT_COUNT=1` on the 1920x1080 60.00 Hz X11 display reported 56.3 and 59.2 presents a second, capped at the display refresh; three ctests passed: `yr-native-movie-list` (63.62 s), `ra2-main-controls-modern` (42.95 s) and `ra2-main-menu-movie` (43.85 s) (`/tmp/ctest-pr-throttle.log`). `main` is back on `40695ec` with `build/conv` rebuilt. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 14 has the six canonical sections in order and the log holds 14 of 100 entries.

#### Next Steps:

Continue the fork-only PR backlog on `main` one PR per fix: nominal display size (`RB_Nominal_Size`), focus default, lane P110 `Restore_Surface`, Scale movies, software-renderer option and the test/tooling fixes; monitor PRs #32, #41, #42, #43, #44 and #45 and handle review or merge conflicts.

#### Files Modified:

- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 15 COMMIT Unreleased 2026-12-19T20:52:23-07:00

#### Coming From:

Unreleased 465332d

#### Purpose:

Open the next fork-only fix against upstream as its own pull request: the display-mode list offering the render-scaled screen size instead of the player's nominal mode while Zoom gestures are on.

#### Outcome:

PR #46 (`pr/nominal-display-size`, branch from upstream `19fbd8a`, one commit `f0fdbed`, two files) is open upstream: `ra2/glue/zoom_native.inc`'s `RB_Render_Size` records `nominal_height` beside `nominal_width` and adds `extern "C" void RB_Nominal_Size(int *w, int *h)`, which answers the player's mode from the recorded nominal size (falling back to `(w-168)/scale+168`, `(h-32)/scale+32`) and leaves the size unchanged at scale 1; `port/src/ddraw_dsound.cpp` adds a weak identity `RB_Nominal_Size` for builds without Zoom gestures and `EnumDisplayModes` calls it on `display_width`/`display_height` before adding the current mode, so Options' Set Game Resolution lists `1024x768` rather than the `1880x1504` scaled screen. On the PR branch `build/conv` rebuilt cleanly and a Red Alert 2 run at `RA2.INI` `1024x768` with `RA2_NATIVE_ENHANCEMENTS=zoomgestures=on`, Options opened through the menus, logged `zoom: render scale 2: the game's screen 1880x1504 for 1024x768` and `ddraw: display modes: 640x480 800x600 1024x768 1280x720 ...` with no `1880x1504` entry; two ctests passed: `ra2-native-resolution` (172.13 s) and `ra2-main-menu-movie` (43.98 s) (`/tmp/ctest-pr-nominal.log`). `main` is back on `465332d` with `build/conv` rebuilt. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 15 has the six canonical sections in order and the log holds 15 of 100 entries.

#### Next Steps:

Continue the fork-only PR backlog on `main` one PR per fix: focus default, lane P110 `Restore_Surface`, Scale movies, software-renderer option and the test/tooling fixes; monitor PRs #32, #41, #42, #43, #44, #45 and #46 and handle review or merge conflicts.

#### Files Modified:

- port/src/ddraw_dsound.cpp
- ra2/glue/zoom_native.inc

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 16 COMMIT Unreleased 2026-12-19T21:05:15-07:00

#### Coming From:

Unreleased f1cd603

#### Purpose:

Open the next fork-only fix against upstream as its own pull request: the focus-report default (the game no longer pauses when its window loses focus) together with lane P110, which drops `Restore_Surface`'s `GameInFocus` gate in Yuri's Revenge.

#### Outcome:

PR #47 (`pr/focus-default-p110`, branch from upstream `19fbd8a`, one commit `8152786`, three files) is open upstream: `platform/sdl/host.cpp` defaults `ignore_system_focus` to true and derives it in `ra2_install_sdl_host` as `!pause_on_focus_loss`, so a plain launch tells the game nothing about focus and app mode (which pauses on focus loss) still does, with `RA2_NATIVE_IGNORE_FOCUS=1`/`0` overriding and a startup line `host: focus reports ignored|passed on ...` stating the rule; `yr/fixups.json` gains the lane P110 `src/dsurface.cpp` row dropping `if (!WindowedMode && !GameInFocus)` from `Restore_Surface`; `docs/PLAYING.md` no longer tells Linux readers to set `RA2_NATIVE_IGNORE_FOCUS=1`. On the PR branch `build/conv` rebuilt cleanly and the generated `gen-yr/units/dsurface.cpp` carries the P110 comment at line 293; YR startup logs read `host: focus reports ignored: the game plays on unfocused` by default, `host: focus reports passed on: the game stops while another window is in front (RA2_NATIVE_IGNORE_FOCUS)` with `RA2_NATIVE_IGNORE_FOCUS=0`, and `host: focus reports passed on ...` with `RA2_NATIVE_FOCUS_PAUSE=1`; two ctests passed: `yr-native-movie-list` (63.68 s) and `ra2-main-menu-movie` (43.92 s) (`/tmp/ctest-pr-focus.log`). `main` is back on `f1cd603` with `build/conv` rebuilt. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 16 has the six canonical sections in order and the log holds 16 of 100 entries.

#### Next Steps:

Continue the fork-only PR backlog on `main` one PR per fix: Scale movies enhancement, software-renderer option and the test/tooling fixes; monitor PRs #32, #41-#47 and handle review or merge conflicts.

#### Files Modified:

- docs/PLAYING.md
- platform/sdl/host.cpp
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 17 COMMIT Unreleased 2026-12-19T21:14:38-07:00

#### Coming From:

Unreleased 17ed210

#### Purpose:

Open the next fork-only item against upstream as its own pull request: the Scale movies enhancement that enlarges a playing Bink movie at composite time.

#### Outcome:

PR #48 (`pr/scale-movies`, branch from upstream `19fbd8a`, one commit `5f1f131`, four files) is open upstream: `platform/sdl/enhancements.cpp` adds a `moviescale` (**Scale movies**, off/on, default off) row applied through `ra2_host_set_movie_scale`; `port/src/bink.cpp` and `port/include/ra2port/win32_port.hpp` add `set_movie_scale`/`movie_scale` and `movie_rect`, with `BinkCopyToBuffer` recording the rectangle a full movie was drawn into; `platform/sdl/host.cpp` scales that rectangle at composite time in `present_now`'s `draw_picture` (keeping the aspect, centred, `RA2_NATIVE_MOVIE_SCALE=1|0` test override), keeping the enlargement out of the game's surfaces. On the PR branch `build/conv` rebuilt cleanly; `RA2_NATIVE_ENHANCEMENTS=moviescale=on` logged `... hd vehicles off, movies on`; `tests/menu_movie.py` run both ways at 896x634 (RA2 Movies & Credits -> Play Movies -> Intro Movie, `RA2_NATIVE_WINDOW_DUMP`) passed base (`base_rc=0`, 44 movie frames) and scaled (`RA2_NATIVE_MOVIE_SCALE=1`, `scale_rc=0`, 37 frames), with the movie frame covering ~629x477 window pixels unscaled and ~833x629 scaled; two ctests passed: `ra2-main-menu-movie` (43.98 s) and `yr-native-movie-list` (63.71 s) (`/tmp/ctest-pr-movies.log`). `main` is back on `17ed210` with `build/conv` rebuilt. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 17 has the six canonical sections in order and the log holds 17 of 100 entries.

#### Next Steps:

The remaining fork-only backlog is the optional software-render diagnostic build, the present-trace diagnostic, the small test fixes (`tests/shell_paths.py`, `tests/menu_movie.py`, `tests/touch_input.py`) and fork-local docs/tooling; monitor PRs #32 and #41-#48 and handle review or merge conflicts.

#### Files Modified:

- platform/sdl/enhancements.cpp
- platform/sdl/host.cpp
- port/include/ra2port/win32_port.hpp
- port/src/bink.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 18 COMMIT Unreleased 2026-12-19T21:26:56-07:00

#### Coming From:

Unreleased 19ded9b

#### Purpose:

Hand the project to a fresh agent at the end of the 2026-12-19 session, with the live branch, PR, build and test state recorded.

#### Outcome:

Handoff state at the end of 2026-12-19. **Remotes:** local and `fork/main` are at `19ded9b`, 26 ahead of `origin/main` (`19fbd8a`) and never behind; do not push `origin` or `wormeyman` (core.md: only aquasock's repos). **Today's sync:** upstream `origin/main` `19fbd8a` (PRs #36-#39 merged 2026-12-19T20:49Z, plus lastowl's #33/#11 and `572bded`'s Bug fixes enhancement and `19fbd8a`'s lane P111) was merged into `main` as `b96fc2a`; four conflicts were resolved (kept the fork's Scale movies beside upstream's touch/bug-fixes rows in `platform/sdl/enhancements.cpp`, took upstream's bug-fixes-gated WM_TIMER rows in `ra2/fixups.json`, took upstream's `yr/fixups.json` rows and re-appended the fork's P110 row, combined `tests/touch_input.py`'s `attack-move-oneshot` frames with the fork's cross-pan frame counts), and the 11 targeted ctests passed (`/tmp/ctest-merge19fbd8a.log`). **Open upstream PRs from the fork (aquasock), all MERGEABLE/CLEAN with no comments or reviews yet:** #32 `linux-release-tarball` at `e285d18`, rebased onto `19fbd8a` with the 2026-12-19 review items addressed (Mike's `<features.h>`/`__STDC__` block in `platform/linux/dialect_linux.hpp` for glibc 2.35; `libSDL3.so.0` bundled with `RUNPATH $ORIGIN` and its licence, `make_release_linux.sh` checking `$ORIGIN` and the bundled SDL; `tools/host_tools.py` versioned LLVM names; docs/notices to 2.35), awaiting Mike's Ubuntu 22.04 container rebuild (the 2.35 floor is not verified on this glibc 2.43 host, where the trial used `RA2_LINUX_GLIBC=2.43`); #41 `pr/user32-class-casing` (`3c5bdea`, `canonical_class` in `CreateWindowExA`); #42 `pr/user32-click-outside-dialog` (`7345bc1`, drop button messages hitting the main window while a dialog is shown); #43 `pr/listbox-wheel-keys` (`c2e68c8`, wheel via `LB_GETTOPINDEX`/`LB_SETTOPINDEX`, `WM_KEYDOWN` keys); #44 `pr/mouse-move-button-flags` (`0868bdb`, `WM_MOUSEMOVE` wParam `MK_LBUTTON`/`MK_RBUTTON`); #45 `pr/present-throttle` (`33b13e2`, one present per display refresh); #46 `pr/nominal-display-size` (`f0fdbed`, `RB_Nominal_Size`); #47 `pr/focus-default-p110` (`8152786`, focus reports ignored unless the host pauses, plus the lane P110 `Restore_Surface` row); #48 `pr/scale-movies` (`5f1f131`, Scale movies enhancement). Each PR branch is on `fork` and was built and checked with two or three targeted ctests on `build/conv` (`/tmp/ctest-pr-*.log`). **Remaining fork-only on `main` (not yet offered upstream):** the software-render diagnostic option (`CMakeLists.txt` `RA2_NATIVE_SOFTWARE_RENDER` and `host.cpp`), the `RA2_NATIVE_PRESENT_TRACE` block and its `#include <chrono>` in `host.cpp`, the small test fixes (`tests/shell_paths.py` lowercase `ra2.ini`, `tests/menu_movie.py` two consecutive red dumps, `tests/touch_input.py` `CROSS_PAN`), the four YR tests' cosmetic `SETTINGS` refactor, and fork-local docs/tooling (`tools/play_session.sh`, `docs/perf-skirmish.md`, the README Performance section, `docs/linux-port-notes.md` status notes); `yr/glue/yr_twins.cpp`'s extra definitions stay withdrawn (upstream resolves those names by address alias). **Build state:** `build/conv` (Release, clang 21, Ninja, data `/home/vash/Games/.yrcombined`) is rebuilt to `main` `19ded9b` and clean; `dist/RA2-linux-x64.tar.gz` (9,915,510 bytes) is a trial from the PR #32 branch at `e285d18` with the README temporarily saying glibc 2.43 (reverted), not from `main` and not a release. **Test state:** the full Linux-native suite was last passed at 167 tests on `8cdcbb2`; it has not been rerun on the merged tree, by the owner's 2026-12-19 decision that a rebase does not require the full suite: targeted tests per change, and fixup-only PRs are validated by build and generated code only. Nothing is running. The `archived_logs` tar.gz is not to be read without approval. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa5120...), entry 18 has the six canonical sections in order with `N/A` stages for a control-only handoff, and the log holds 18 of 100 entries.

#### Next Steps:

Monitor the nine open upstream PRs (#32 and #41-#48) and handle Mike's or Eric's review comments or merge conflicts (the fixup-json PRs #47 and any later fixups tail rows may conflict with each other); await Mike's Ubuntu 22.04 container rebuild on #32; decide whether to offer the remaining small items (software-render diagnostic, PRESENT_TRACE, the test fixes) or leave the diagnostic and fork-local ones on the fork; rerun the full 169-test suite on `build/conv` when wanted.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 19 COMMIT Unreleased 2026-12-20T20:13:34-07:00

#### Coming From:

Unreleased b4b5a09

#### Purpose:

Sync the fork's `main` with upstream 0.1.8 (`db926de`: lanes P113-P115, YR vendor pin `3b739e32`) and verify the merged tree builds and runs its Linux checks.

#### Outcome:

Upstream `origin/main` at `db926de` (Version 0.1.8; 10 commits: lane P113 moved the YR vendor pin `gibbo101/ra2-decomp` from `e6d7bf2b` to `3b739e32` and retired 54 fixup rows and the glue upstream now defines, lane P114 disabled the nine YR won replays pending re-recording on the new pin's `LEVEL_LEPTON_H`, lane P115 re-recorded Allied 1, 4, 5 and Soviet 2, with all03, sov01, sov03, sov06 and sov07 still disabled) was merged into `main` as `ca3ba92` with the fork's commits as first parent. Two conflicts were resolved. `yr/glue/yr_twins.cpp` takes upstream's version: the `3b739e32` tree now defines the `SystemTimerClass` operators (`stimer.cpp`, lane P113), `NukeFlash::IsFadingIn`, `ChronoScreenEffect::Active`, `PsyDom::Active` and `HouseClass::IonSensitivesShouldBeOffline` (`ion.cpp`), `WideToCharString` (`uicmnds2.cpp`) and `CCINIClass::Get_TechnoType` (`ccini.cpp`, the function the fork's `INIClass::GetTechnoType` supplied), so the fork's twins are removed and the file keeps only its header and a lane P113 comment. `yr/fixups.json` takes upstream's 320 rows and re-appends the fork's lane P110 `Restore_Surface` row at the tail (321 rows; the first 320 match upstream exactly). The merged tree's first build failed at the YR link: the `3b739e32` vendor sources `data.cpp` and `dsurface.cpp` carry `#pragma comment(lib, "dxguid.lib")`, which clang emits as an ELF `.deplibs` entry and lld refused with `unable to find library from dependent library specifier: dxguid.lib`, so `yr/yr.cmake`'s `ra2_yr_linux_link` gained `LINKER:--no-dependent-libraries` (one line plus its comment); upstream has no handling for it and its Mac/Windows links do not hit this. `build/conv` rebuilt cleanly (485 YR objects, 444 RA2 objects, link closure 54 YR undefined and 62 RA2 undefined, 281 and 270 initialiser sections deferred), the generated `gen-yr/units/dsurface.cpp` carries the P110 comment at line 310, and the fork's Scale movies, nominal display size, focus default, class-name casing, click suppression, list box keys and present throttle are intact in the merged sources. Eleven targeted Linux-native ctests passed, 4 in parallel (`/tmp/ctest-merge-db926de.log`): `yr-native-movie-list` (63.58 s), `yr-native-skirmish-smoke` (75.36 s), `yr-native-save` (90.00 s), `yr-native-skirmish-layout` (46.17 s), `yr-native-original-layouts` (41.84 s), `yr-native-controls` (241.16 s), `yr-native-campaign-won-all05` (169.88 s), `yr-native-campaign-won-all04` (76.30 s), `yr-native-campaign-won-all01` (40.08 s), `yr-native-campaign-won-sov02` (37.66 s) and `ra2-main-menu-movie` (45.77 s). The full 169-test suite was not rerun, by the owner's standing decision that a rebase does not require it. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 19 has the six canonical sections in order, and the log holds 19 of 100 entries.

#### Next Steps:

Monitor PRs #32 and #41-#48 on `meastes/redalert2-modern` for review or merge conflicts; the remaining fork-only backlog is the software-render diagnostic option, the `RA2_NATIVE_PRESENT_TRACE` block, the small test fixes (`tests/shell_paths.py`, `tests/menu_movie.py`, `tests/touch_input.py`) and the fork-local docs/tooling; the full Linux-native suite can be rerun on `build/conv` when wanted.

#### Files Modified:

- yr/yr.cmake

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 20 COMMIT Unreleased 2026-12-20T21:47:09-07:00

#### Coming From:

Unreleased 77cf79c

#### Purpose:

Investigate whether the Skirmish setup status line that stops typing while a country drop list is open is original game behaviour, and record the finding behind the Bug fixes enhancement.

#### Outcome:

The owner reported after the 0.1.8 merge that wiggling the mouse was needed again for the Skirmish setup's country description to finish typing, and asked whether the original games had the bug. The fix is present in this build but gated: upstream commit `572bded` (2026-12-19, the owner's review of PR #39) put the `src/ownrdraw.cpp` `WM_TIMER` row behind the **Bug fixes** enhancement in both games, off by default and in the Original preset and on in the Enhanced preset; `~/.config/RA2Native/settings` has no `enh_bugfixes` line, so the launch log read `enhancements: bug fixes off`. Mike's merge note on PR #39 (comment 7874478862) says the line the fix removes is the original game's own code, so the frozen status line is most likely how the original behaved. The retail `gamemd.exe` was disassembled to check that directly: `OwnerDraw::DefaultHandler` at `0x00610CA0` compares the message with `0x49b` (`OD_GETTIPTEXT`), `0x113` (`WM_TIMER`) and `0x4ad` (`OD_GETCELLTIP`) at `0x610FBB`-`0x610FD0` and clears `forward` (`xor edi, edi`), then `0x610FD2`-`0x610FE6` returns 0 when `allow` and `forward` are both zero, so the shipped binary itself drops `WM_TIMER` for the status static (id 0x695) while a combo drop list is open. The mouse-move recovery is in the original too: the drop list's `WM_MOUSEMOVE` (case `0x200`, `vendor/ra2-decomp/src/ownrdraw.cpp:5385-5403`) sends `0x4b2` to static `0x695`, `0x4b2` in `DefaultHandler` (`:6411-6424`) kills the reveal timer and sends `0x4ee` (`WM_USER + 238`) to re-arm it, and each `WM_PAINT` advances `StaticTextRevealStep` (3). The port adds no drop of its own: `port/src/user32.cpp`'s `fire_timers` posts `WM_TIMER` (`0x0113`) to the timer's window and `invalidate()` marks the dialog and its children dirty. The only fix behind the Bug fixes row today is that `WM_TIMER` row in `ra2/fixups.json` and `yr/fixups.json` (the generated `gen/units/ownrdraw.cpp:5637` and `gen-yr/units/ownrdraw.cpp:6149` call `ra2_enh_bug_fixes()`/`Yr_Bug_Fixes()`), and `platform/sdl/enhancements.cpp:479` is the gate; other bug-looking fixup rows remain unconditional. Visibility on original Windows was not confirmed: the owner could not spot the symptom in YouTube gameplay footage, and a VirtualBox Windows XP VM did not start the game (`VBoxManage startvm` returned NS_ERROR_FAILURE and a foreground launch exited without a window); the owner's recollection is that the retail game did not show it. `.ai/core-reference.md` GAME-017 and its fast-index line were revised: the disassembly confirmation, the enhancement gate, and line citations moved to the `3b739e32` vendor pin. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 20 has the six canonical sections in order, and the log holds 20 of 100 entries.

#### Next Steps:

Settle whether the symptom was visible on retail Windows (a retail-Windows check or gameplay footage showing the status line while a drop list is open) before deciding whether the Bug fixes row stays a single-item bucket or gains more; the gating itself is the accepted solution for now. No source change was made this cycle; the remaining fork-only backlog (software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes and fork-local docs/tooling) and the open upstream PRs #32 and #41-#48 are unchanged.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 21 COMMIT Unreleased 2026-12-21T00:30:34-07:00

#### Coming From:

Unreleased f354235

#### Purpose:

Hand the project to a fresh agent at the end of the 2026-12-20 session, with the live branch, PR, build, test and owner-session state recorded.

#### Outcome:

Handoff state at the end of 2026-12-20. **Remotes:** local and `fork/main` are at `f354235`, 30 ahead of `origin/main` and never behind before this session's last fetch; `origin/main` has since moved from `db926de` to `bf85882` (lane P116: the last five YR won replays re-recorded on the `3b739e32` pin, all nine run again; commit `c1b6e7b` adds the same `--no-dependent-libraries` fix to `yr/yr.cmake` that this fork's `77cf79c` added, so the next merge has a small conflict or duplicate to resolve in `yr/yr.cmake`); do not push `origin` or `wormeyman` (core.md: only aquasock's repos). **This session:** `ca3ba92` merged upstream 0.1.8 (`db926de`: lanes P113-P115) into `main`, resolving `yr/glue/yr_twins.cpp` (upstream's version) and `yr/fixups.json` (upstream's 320 rows plus the fork's P110 `Restore_Surface` row); `77cf79c` added `LINKER:--no-dependent-libraries` to `ra2_yr_linux_link` because the new pin's `data.cpp` and `dsurface.cpp` carry `#pragma comment(lib, "dxguid.lib")`; `build/conv` rebuilt cleanly and 11 targeted ctests passed; core-log entry 19 recorded it. **Owner test session:** YR was launched from `build/conv/yr-native` and played for a few campaign missions; the owner's report is that the session "worked good" but `~/.config/RA2Native/settings` has no `enh_bugfixes` line and neither the YR log nor the RA2 log contains an `enhancements: accepted` line (both read `enhancements: bug fixes off` at startup), so whether the Bug fixes row was actually toggled is unverified by the log. RA2 was launched from `build/conv/ra2-native`; the owner tried an old corrupted save and then started the first campaign mission, which ended in SIGSEGV. The log showed the P103 refusal first (`load: refused: 650 ids announced by two objects`), then `Start_Scenario` -> `Read_Scenario_INI` -> `Clear_Scenario` -> `Delete_All_Objects` -> `UnitClass::~UnitClass` -> `FootClass::Limbo` -> `TechnoClass::Limbo` -> `TechnoClass::RemoveSight` faulting at `House->Class == NULL` (`cmpb $0, 0x1de(%rax)` at `0x5f2778`): the refused load left its half-loaded objects in the game's lists, the duplicate-id House's `Class` pointer was nulled by `ra2port_original_swizzle_pointer`, and the next scenario clear dereferenced it. This is a port-side gap in lane P103 (the refusal path never clears the scenario, and the reload ctest never starts a game after a refusal); it is not fixed and no source was changed. The owner chose to delete the old saves: 19 top-level saves in `/home/vash/Games/.yrcombined/`, all 14 in `~/.local/share/RA2Native/Game/YR/`, and `SAVE0029.SAV`/`SAVE5E41.SAV` in `/home/vash/Games/RedAlert2/` were deleted; the ctest fixtures `ALL01T.sav` and `ALL02S.sav` symlinks and `corrupt-saves-quarantine/` (15 files) were kept; fresh saves are unaffected because the id table is reset every load. A VirtualBox `WindowsXP` VM was tested for a retail-original check: the Allied ISO is attached at IDE port 1 unit 0, `VBoxManage startvm` returned `NS_ERROR_FAILURE`, a foreground `VirtualBox --startvm` exited with no window, and the VM is powered off. Open aquasock PRs on `meastes/redalert2-modern` are unchanged: #32 and #41-#48, no comments or reviews since 2026-12-20T04:14Z. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 21 has the six canonical sections in order with `N/A` stages for a control-only handoff, and the log holds 21 of 100 entries.

#### Next Steps:

Merge `origin/main` `bf85882` (lane P116) into `main`, reconciling the `yr/yr.cmake` `--no-dependent-libraries` change with `c1b6e7b`; fix the P103 refused-load cleanup (clear the scenario before `Load_Game` returns false, or null-guard `TechnoClass::RemoveSight`'s `House->Class`, and extend `ra2-native-reload` to start a game after the refusal); decide on the remaining fork-only backlog (software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes, fork-local docs/tooling); monitor PRs #32 and #41-#48.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 22 COMMIT Unreleased 2026-12-21T08:35:09-07:00

#### Coming From:

Unreleased 3e55c90

#### Purpose:

Sync the fork's `main` with upstream 0.1.9 (`aac05be`: lane P116 and PRs #32, #34, #40, #41, #43, #44, #46, #49 and #52) and verify the merged tree builds and runs its Linux checks.

#### Outcome:

Upstream `origin/main` at `aac05be` (Version 0.1.9, tag `v0.1.9-preview`, 37 commits since `db926de`: lane P116, the fork's PR #32 the Linux release tarball, #34 Linux touch controls, #40 YR LAN port variable, #41, #43, #44 and #46 the fork's own class-name casing, list-box keys, `WM_MOUSEMOVE` button flags and nominal display size, #49 the spawn-manager and vector out-of-range crash fixes, #52 Menu fill on wide screens) was merged into `main` with the fork's 31 commits as the first parent. Two conflicts were resolved: `yr/yr.cmake` takes upstream's `ra2_yr_linux_link` options, keeping both `LINKER:--no-dependent-libraries` and `LINKER:--wrap=sqrtf` (the fork's `77cf79c` duplicate is dropped); `yr/fixups.json` takes upstream's rows (including `src/spawnmanager.cpp` `KillNodes`, `src/taction.cpp` ChemLauncher guard and `hdr/vector.h` `Out_Of_Range`) and re-appends the fork's lane P110 `Restore_Surface` row at the tail (325 rows). The fork's remaining changes stay in the merged sources: Scale movies enhancement, click-outside-dialog routing, present throttle, focus default with P110, the test fixes and fork-local docs. Upstream's Bug fixes enhancement is unchanged in 0.1.9 and still holds one item, the `src/ownrdraw.cpp` `WM_TIMER` row in both games (off by default and in the Original preset, on in the Enhanced preset); PR #49's crash fixes stay always on, not behind it. `build/conv` rebuilt cleanly (zero warnings; 443 RA2 units and 467 YR units, link closure 62 RA2 and 54 YR undefined, 270 and 281 initialiser sections deferred), the generated units show the bug-fix gate at `gen/units/ownrdraw.cpp:5637` and `gen-yr/units/ownrdraw.cpp:6149`, P110 at `gen-yr/units/dsurface.cpp:310`, the `KillNodes` guard at `gen-yr/units/spawnmanager.cpp:144`, `Out_Of_Range` in `gen/hdr/vector.h:84` and `gen-yr/hdr/vector.h:28`, and the chem guard at `gen-yr/units/taction.cpp:2024`. Nineteen targeted Linux-native ctests ran 4 in parallel (`/tmp/ctest-merge-aac05be.log`): 18 passed, including `ra2-native-reload`, `yr-native-lan-lobby` and `yr-native-lan-pair` with `RA2_LAN_PAIR_PORT=1744`, `ra2-main-touch-auto` and `ra2-main-touch-auto-off`, `yr-native-movie-list`, `yr-native-save-dialog`, `yr-native-save`, `yr-native-skirmish-smoke`, `yr-native-original-layouts`, `ra2-native-window-resize`, `yr-native-window-resize`, `ra2-main-hd-vehicles`, `ra2-main-menu-movie` and the YR won replays `all01`, `all04`, `all05` and `sov02`. `ra2-native-resolution` failed on its first run at `wide-resize-ref` with `no reference picture`: its log showed the window reporting `937x1046 points` for one layout right after menu settle before returning to `1280x720`, so the scripted Options click missed and the reference run never opened its second dialog; an isolated rerun of the same test passed in 172.13 s with the normal layout (`/tmp/ctest-resolution-rerun.log`), so the failure is a transient window-size event on this X11 session, not a merge regression. The full 171-test suite was not rerun, by the owner's standing decision that a rebase does not require it. Open aquasock PRs #42, #45, #47 and #48 carry Mike's review comments of 2026-12-21: #42 asks that the click routing be gated behind the Bug fixes enhancement so the original behaviour stays when it is off (defaults stay original, non-crash fixes of the original's bugs behind Bug fixes, crash fixes always on), #45 asks the present cap to apply only with vsync on and the display period to be re-read on display or mode change, #47 asks the focus-loss pause to remain the default from a terminal and the fork tracking ids removed, and #48 asks for the `moviescale` value in both presets and refreshed comments. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 22 has the six canonical sections in order, and the log holds 22 of 100 entries.

#### Next Steps:

Address Mike's review on PRs #42 (gate the click routing behind the Bug fixes setting), #45 (vsync-only present cap and a refreshed display period), #47 (keep the focus-loss pause default from a terminal, drop the fork tracking ids) and #48 (`moviescale` in the Original and Enhanced presets, refreshed comments); fix the P103 refused-load cleanup (clear the scenario before `Load_Game` returns false, or null-guard `TechnoClass::RemoveSight`'s `House->Class`, and extend `ra2-native-reload` to start a game after the refusal); decide on the remaining fork-only backlog (software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes, fork-local docs/tooling); rerun the full suite on `build/conv` when wanted.

#### Files Modified:

- yr/fixups.json
- yr/yr.cmake

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 23 COMMIT Unreleased 2026-12-21T09:33:42-07:00

#### Coming From:

Unreleased 9162050

#### Purpose:

Address Mike's 2026-12-21 review of PR #42 by gating the click routing outside shown dialogs behind the Bug fixes enhancement and rebasing the branch onto upstream 0.1.9.

#### Outcome:

PR #42 (`pr/user32-click-outside-dialog`) was rebased from `19fbd8a` onto upstream `aac05be` and its commit rewritten as `45e2902` (force-pushed to `fork`): `port/src/user32.cpp` adds a weak `ra2_enh_bug_fixes()` default returning 0 and gates the drop behind it, so a click outside every shown dialog reaches the game window when Bug fixes is off (the default and the Original preset) and is dropped when it is on (the Enhanced preset), per Mike's rule that defaults stay original and fixes of the original's own non-crash bugs go behind Bug fixes. The code comment and the PR body were updated and a reply posted to Mike's review comment (`issuecomment-7919084708`). Verified on Linux with `build/conv`: a scripted Red Alert 2 skirmish at 1366x768 with Escape's in-game menu (in-play dialog box 1024x768) and an outside click at 1150,400 logged the click delivered (`click 1150,400 -> 0x114 id 0`) with no drop under the default `bugfixes=off`, and logged `enhancements: bug fixes on` and `click msg 0201 at 1150,400: outside the menu, dropped` with `RA2_NATIVE_ENHANCEMENTS=bugfixes=on`; the same probe passed on the rebuilt `main`. `build/conv` rebuilt cleanly on both the PR branch and `main`; on the PR branch ctests `yr-native-movie-list` (63.56 s), `ra2-main-controls-modern` (42.90 s) and `ra2-main-menu-movie` (43.84 s) passed (`/tmp/ctest-pr42-gated.log`). `main` carries the gated `port/src/user32.cpp`; `.ai/core-reference.md` HOST-005 and its fast-index line were revised for the gate. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 23 has the six canonical sections in order, and the log holds 23 of 100 entries.

#### Next Steps:

Monitor PR #42 for Mike's re-review; address the remaining review items on PRs #45 (vsync-only present cap and a refreshed display period), #47 (focus-loss pause default from a terminal, fork tracking ids removed) and #48 (`moviescale` in both presets, refreshed comments); then fix the P103 refused-load cleanup and extend `ra2-native-reload` to start a game after the refusal; decide on the remaining fork-only backlog (software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes, fork-local docs/tooling).

#### Files Modified:

- port/src/user32.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 24 COMMIT Unreleased 2026-12-21T10:01:03-07:00

#### Coming From:

Unreleased a384826

#### Purpose:

Address Mike's 2026-12-21 review of PR #45 by limiting the present throttle to vsync-on runs and re-reading the display refresh period when the display or its mode changes, rebasing the branch onto upstream 0.1.9.

#### Outcome:

PR #45 (`pr/present-throttle`) was rebased from `19fbd8a` onto upstream `aac05be` and its commit rewritten as `f503c4b` (force-pushed to `fork`): `platform/sdl/host.cpp`'s `present_now` now caps a new picture to one present per display refresh only when vsync is on (`picture_vsync`), leaving presents unlimited with vsync off; the refresh period is stored in `present_period_ns`/`present_period_display` and re-read when the window's display changes (also checked by display id each present) and when `pump_events` receives `SDL_EVENT_WINDOW_DISPLAY_CHANGED` or `SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED` (`forget_present_period()`), so the cached period is not left stale. The code comment, the PR body and a reply to Mike's review comment (`issuecomment-7919823496`) were updated. Verified on Linux with `build/conv` (clang 21; X11, 1920x1080 60.00 Hz), scripted pointer motion over Yuri's Revenge's main menu with `RA2_NATIVE_PRESENT_COUNT=1`: with vsync off (default) presents ran at 106.5-117.0 a second, above the display rate; with `RA2_NATIVE_ENHANCEMENTS=vsync=on` they ran at 55.7-59.3 a second, capped at the 60 Hz refresh; the same probe on rebuilt `main` read 112.0-116.5 a second off and 56.0-59.3 a second on. The display/mode-change re-read was not separately exercised on this single-display host. On the PR branch `build/conv` rebuilt cleanly and ctests `ra2-native-window-resize` (71.30 s), `yr-native-movie-list` (63.68 s), `ra2-main-controls-modern` (42.94 s) and `ra2-main-menu-movie` (43.93 s) passed (`/tmp/ctest-pr45.log`). `main` now carries the same `host.cpp` change and rebuilt cleanly; `yr-native-movie-list` (63.70 s) and `ra2-main-menu-movie` (45.39 s) passed on it (`/tmp/ctest-main-pr45.log`); `.ai/core-reference.md` HOST-003 and its fast-index line were revised for the vsync gate and period re-read. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 24 has the six canonical sections in order, and the log holds 24 of 100 entries.

#### Next Steps:

Monitor PRs #42 and #45 for Mike's re-review; address the remaining review items on PRs #47 (focus-loss pause default from a terminal, fork tracking ids removed) and #48 (`moviescale` in both presets, refreshed comments); then fix the P103 refused-load cleanup and extend `ra2-native-reload` to start a game after the refusal; decide on the remaining fork-only backlog (software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes, fork-local docs/tooling).

#### Files Modified:

- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 25 COMMIT Unreleased 2026-12-21T10:19:01-07:00

#### Coming From:

Unreleased 20e6e52

#### Purpose:

Merge the new upstream `main` (`74c4271`: PRs #50, #27 and #31) into the fork's `main`, reconcile the host and YR fixup conflicts with the PR #45 review changes, and rebase PR #45 onto that upstream.

#### Outcome:

Upstream `origin/main` at `74c4271` (26 commits since `aac05be`: PR #50 the HD-vehicle and host upload performance work, PR #27 the Enhancements Mod row and Mod settings page with mod.ini keys, map packs and game modes, PR #31 the iOS mod restart and .rar map packs, and vendor/zlib) was merged into `main` with the fork's commits as the first parent. Two conflicts were resolved: `platform/sdl/host.cpp` keeps upstream's mod splash functions beside the fork's present-period cache and vsync-gated throttle; `yr/fixups.json` keeps upstream's 341 rows (including the voxlib shadow-lock rows) and re-appends the fork's lane P110 `Restore_Surface` row at the tail (342 rows). PR #45 (`pr/present-throttle`) was also rebased from `f503c4b` onto `74c4271` because GitHub reported it conflicting with then-current upstream: the same host.cpp conflict was resolved and the branch force-pushed as `6470208`. `build/conv` rebuilt cleanly on both the PR branch and `main`. On the PR branch, the present-count probe read 106.4-117.1 presents a second with vsync off and 55.8-59.2 with `vsync=on` (capped at the 60 Hz display), and ctests `ra2-native-window-resize` (71.18 s), `yr-native-movie-list` (63.62 s), `ra2-main-controls-modern` (42.87 s) and `ra2-main-menu-movie` (43.85 s) passed (`/tmp/ctest-pr45-rebase.log`). On merged `main`, the PR #45 probe read 107.5-116.5 a second with vsync off and 55.8-59.2 with vsync on, and the PR #42 probe still showed the outside click delivered with Bug fixes off and dropped with `bugfixes=on` (`/tmp/pr45-probe-main-merge.txt`, `/tmp/pr42-probe-main-merge.txt`); ten targeted ctests passed: `mod-import-build`, `mod-import`, `yr-native-mod-keys`, `yr-native-movie-list`, `yr-native-hd-vehicles`, `yr-native-window-resize`, `ra2-native-window-resize`, `ra2-main-hd-vehicles`, `ra2-main-controls-modern` and `ra2-main-menu-movie` (`/tmp/ctest-main-merge-74c4271.log`). `one-game-mod-restart` failed its final check because upstream's test expects the macOS `~/Library/Application Support/RA2Native` path and upstream's `gather_map_pack` is compiled under `__APPLE__` only, so on Linux the app stores the pack under `~/.config/RA2Native` and leaves the .zip unpacked; the restart steps themselves passed, and this is an upstream Linux gap, not a merge regression. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 25 has the six canonical sections in order, and the log holds 25 of 100 entries.

#### Next Steps:

Monitor PRs #42 and #45 for Mike's re-review; address the remaining review items on PRs #47 (focus-loss pause default from a terminal, fork tracking ids removed) and #48 (`moviescale` in both presets, refreshed comments); fix the P103 refused-load cleanup and extend `ra2-native-reload` to start a game after the refusal; decide on the remaining fork-only backlog (software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes, fork-local docs/tooling); report the upstream `one-game-mod-restart` Linux path and `gather_map_pack` __APPLE__-only gap.

#### Files Modified:

- platform/sdl/host.cpp
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 26 COMMIT Unreleased 2026-12-21T11:32:55-07:00

#### Coming From:

Unreleased f5ceb02

#### Purpose:

Record the owner's play-test result on the merged main (the game aborted on winning an Allied mission) and the reproduction attempts.

#### Outcome:

The owner played `build/conv/ra2-native` from `main` at `f5ceb02` (0.1.9 merge plus PR #45's vsync-gated present cap and PR #42's Bug fixes click gate) and the game closed on winning an Allied mission. The play log (`/tmp/ra2-play.log`) and the apport entry (pid 135287, signal 6 at 10:57:29) show glibc's `corrupted size vs. prev_size` abort immediately after `game-over: player wins at frame 53763`; apport ignored the executable (not from a package and core limit 0), so no backtrace or core exists. The session's settings at the crash were Zoom gestures on (render scale 2, game screen 3672x2128 for the 1920x1080 mode), HD vehicles 2x, Scale movies on, vsync on, queue five on and Bug fixes on, changed in the Enhancements page during the session; the save files show the mission was Allied 3 (`ALL03U.sav`, the mission-start autosave at 10:38:40, and the owner's `SAVE3E8D.SAV` at 10:38:57 in `/home/vash/Games/.yrcombined`), loaded after the owner aborted and enabled Zoom gestures, and played about 18 minutes before the win. An earlier mission in the same process was won at frame 20199 with Zoom gestures off and no fault. Reproduction attempts on the merged `build/conv`, all at 1920x1080 with `zoomgestures=on,hdvehicles=2,moviescale=on,vsync=on,queuefive=on,bugfixes=on`, did not crash: a forced win at frame 500 of the ALL03U save loaded with `--load-save=/home/vash/Games/.yrcombined/SAVE3E8D.SAV` (the win movie and the score dialog ran), a forced win at frame 300 of mission 1, and the recorded `all03.replay` win at tick 39041 with the same enhancements except `zoomgestures=off` (the replay's click coordinates need render scale 1). The zoom ctests `ra2-native-menu-zoom` (164.36 s), `ra2-main-zoom-menu` (34.53 s), `ra2-main-zoom-score` (24.51 s) and `ra2-main-zoom-abort` (23.50 s) passed (`/tmp/ctest-zoom-after-merge.log`). So the win sequence alone does not reproduce the heap corruption; it likely builds up during play at render scale 2 with HD vehicles on, or needs the trigger-driven win, and the cause is not yet known. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 26 has the six canonical sections in order, and the log holds 26 of 100 entries.

#### Next Steps:

Reproduce the win crash under instrumentation: an AddressSanitizer build (`-DRA2_NATIVE_ASAN=ON` in a separate build folder) or a launch under gdb with a SIGABRT backtrace, replaying from `/home/vash/Games/.yrcombined/SAVE3E8D.SAV` (Allied 3) with Zoom gestures and HD vehicles 2x on; keep `SAVE3E8D.SAV` and `ALL03U.sav` in place. Once the overwrite is located, fix it. The other pending work is unchanged: PRs #42 and #45 await Mike's re-review, PRs #47 and #48 review items, the P103 refused-load cleanup, the fork-only backlog, and the upstream `one-game-mod-restart` Linux path gap.

#### Files Modified:

None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: FAIL

---

## 27 COMMIT Unreleased 2026-12-21T21:56:59-07:00

#### Coming From:

Unreleased db4cda4

#### Purpose:

Hand the project to a fresh agent at the end of the 2026-12-21 session, with the live branch, PR, build, test and owner-session state recorded.

#### Outcome:

Handoff state at the end of 2026-12-21. **Remotes:** local `main` and `fork/main` are at `db4cda4`, 36 ahead of `origin/main` (`74c4271`) and never behind; `origin/main` has since moved to `c9ec43d` (Version 0.1.10, tag `v0.1.10-preview`; its only change after `74c4271` is the version line in `CMakeLists.txt`, so the next merge is trivial); do not push `origin` or `wormeyman` (core.md: only aquasock's repos). **This session:** `9162050` merged upstream 0.1.9 (`aac05be`), then `a384826` gated PR #42's outside-click drop behind the Bug fixes enhancement (`port/src/user32.cpp`, weak `ra2_enh_bug_fixes` default; PR branch `pr/user32-click-outside-dialog` at `45e2902`, rebased onto `aac05be`), `20e6e52` addressed PR #45's review (present cap only with `picture_vsync`, display period re-read on `SDL_EVENT_WINDOW_DISPLAY_CHANGED`/`SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED`; PR branch `pr/present-throttle` at `6470208`, rebased onto `74c4271`), `f5ceb02` merged upstream `74c4271` (PRs #50, #27, #31 and vendor/zlib; conflicts in `platform/sdl/host.cpp` and `yr/fixups.json`, which keeps upstream's 341 rows plus the fork's lane P110 `Restore_Surface` row), and `db4cda4` recorded the owner's Allied 3 win crash (`corrupted size vs. prev_size`, SIGABRT, apport pid 135287, no core; not reproduced by a forced win from `/home/vash/Games/.yrcombined/SAVE3E8D.SAV` or `all03.replay` at 1080p with zoom gestures on, HD vehicles 2x, Scale movies, vsync and Bug fixes on). **Owner play sessions:** in the evening session (`/tmp/ra2-play.log`, 441 lines, ended 21:55:55, no fault or crash lines) with HD vehicles 2x and Zoom gestures on (render scale 2, screen 3672x2128) the game was laggy (frames/s dipped to 22-29 against the campaign's 31.25 cap; the 2.5-16 readings were while an in-play dialog was open, when `Main_Loop` does not run; the 31.2 fps ceiling is the campaign's `FrameTimer = 2`), one mission was won at frame 32181 and one aborted at frame 42641; the owner turned **HD vehicles off** and **Zoom gestures off** in the Enhancements page and reloaded the save, after which the log shows `hd-vehicles: off for this game` and `zoom: render scale 2 -> 1`, two missions were won (frames 65707 and 89585), one was aborted (frame 150116), the game exited cleanly, frames/s read 31.2 throughout play, and the owner reported no issues. The settings file now has `enh_vsync=on`, `enh_hdvehicles=off`, `enh_zoomgestures=off`, `enh_moviescale=on`, `enh_bugfixes=on`, `enh_queuefive=on`, `enh_controls=classic`. The owner's view of the earlier crash is that they may have caused it somehow and will watch whether it recurs. **Open upstream PRs from the fork (aquasock):** #42 and #45, both MERGEABLE with a reply posted to Mike's 2026-12-21 review (no re-review yet); #47 (`pr/focus-default-p110`, `8152786`) and #48 (`pr/scale-movies`, `5f1f131`), still awaiting their review items (keep the focus-loss pause default from a terminal and drop the fork tracking ids; add `moviescale` to the Original and Enhanced presets and refresh the stale comments). **Build state:** `build/conv` (Release, clang 21, Ninja, data `/home/vash/Games/.yrcombined`) is rebuilt from `main` sources at `db4cda4` (last log `/tmp/main-merge-74c4271-build.log`) and clean. **Test state:** on the merged `main`, 10 of 11 targeted ctests passed (`/tmp/ctest-main-merge-74c4271.log`); `one-game-mod-restart` failed on an upstream Linux gap (its test hardcodes the macOS `~/Library/Application Support/RA2Native` path and upstream's `gather_map_pack` is `__APPLE__`-only, so the map-pack .zip stays unpacked under `~/.config/RA2Native`), not a merge regression; the zoom ctests passed (`/tmp/ctest-zoom-after-merge.log`); the full 175-test suite was not rerun, by the owner's standing decision that a rebase does not require it. `build/conv` has no AddressSanitizer build configured. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 27 has the six canonical sections in order with `N/A` stages for a control-only handoff, and the log holds 27 of 100 entries.

#### Next Steps:

Monitor PRs #42 and #45 for Mike's re-review; address the review items on PRs #47 and #48 (then rebase both onto current upstream); merge upstream 0.1.10 (`c9ec43d`, a version-line change only); fix the P103 refused-load cleanup and extend `ra2-native-reload` to start a game after the refusal; report the upstream `one-game-mod-restart` Linux path and `gather_map_pack` gap; decide on the remaining fork-only backlog (software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes, fork-local docs/tooling); if the Allied 3 win crash recurs, reproduce it under an AddressSanitizer build (`-DRA2_NATIVE_ASAN=ON` in a separate folder) or gdb from `SAVE3E8D.SAV`, keeping `SAVE3E8D.SAV` and `ALL03U.sav` in place.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 28 COMMIT Unreleased 2026-12-22T16:32:09-07:00

#### Coming From:

Unreleased 9db8e6a

#### Purpose:

Address Mike's 2026-12-22 review of PR #45 by holding back only extra presents within one game frame, and reply to the PR with the branch rebased onto upstream 0.1.10.

#### Outcome:

PR #45 (`pr/present-throttle`) was rebased from `6470208` onto upstream `c9ec43d` (0.1.10), its commit rewritten as `c11b4b7` and force-pushed to `fork`: `platform/sdl/host.cpp`'s `frame(int)` now stores the game's Main_Loop frame number in `present_loop_frame`, and `present_now` defers an early present only when `present_loop_frame == last_drawn_frame` and less than one display period has passed since `last_drawn_ns`, so a new game frame's picture goes out even when it arrives early (vsync makes it wait for the vblank) while extra presents within the same game frame (the cursor redraw) are still deferred with `deferred_pending`. A reply was posted on PR #45 (`issuecomment-7971738021`). Verified on Linux with `build/conv` (clang 21; X11, 1920x1080 at 60.00 Hz) on a RA2 skirmish (`#5`, game speed 0, 6000 frames, `RA2_NATIVE_PRESENT_COUNT=1`) with the pointer still for the first 3000 frames and moved every frame for the last 3000: with vsync on the previous commit gave 62.5 game frames a second and 31.2 presents a second with the pointer still or moving, `c11b4b7` gave 60.0 presents a second still and 59.9-60.0 moving (62.3-62.4 game frames a second still: SDL's X11/GLX present does not wait for the vblank on this host, so the loop keeps its 16 ms floor and the present rate shows the display cap); with vsync off it was unchanged at 62.5 presents a second still and about 123 moving; YR's main menu with scripted pointer motion read 55.9-59.1 presents a second with vsync on and 107.1-127.2 with it off (`/tmp/pr45probe/F1.log`, `F2.log`, `Base.log`, `M1.log`, `M2.log`). On the PR branch `build/conv` rebuilt cleanly and ctests `ra2-native-window-resize` (71.16 s), `ra2-main-controls-modern` (42.82 s), `ra2-main-menu-movie` (43.85 s) and `yr-native-movie-list` (63.64 s) passed (`/tmp/pr45probe/ctest.log`). `main` now carries the same `host.cpp` game-frame rule and rebuilt cleanly; the skirmish probe on it read 60.0 presents a second with the pointer still and moving (`/tmp/pr45probe/Main.log`), `ra2-main-menu-movie` (45.54 s) and `yr-native-movie-list` (63.56 s) passed (`/tmp/pr45probe/ctest-main.log`), and `.ai/core-reference.md` HOST-003 and its fast-index line were revised for the game-frame rule. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 28 has the six canonical sections in order, and the log holds 28 of 100 entries.

#### Next Steps:

Await Mike's merge of PR #45; the next item is the rest of the approved plan: rebase PR #47 onto upstream and fix its two review items (keep the focus-loss pause default from a terminal, drop the fork tracking ids), apply PR #48's two review items (`moviescale` in the Original and Enhanced presets, refreshed comments), then merge upstream 0.1.10 (`c9ec43d`) into `main` and continue with the P103 refused-load cleanup and the remaining fork-only backlog.

#### Files Modified:

- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 29 COMMIT Unreleased 2026-12-22T20:03:11-07:00

#### Coming From:

Unreleased c8f4bf3

#### Purpose:

Address Mike's 2026-12-21 review items on PR #47 (keep the focus-loss pause as the default from a terminal and drop the fork tracking ids) and PR #48 (add `moviescale` to both presets and refresh the stale comments), rebasing both branches onto current upstream `f16c347`.

#### Outcome:

PR #47 (`pr/focus-default-p110`) was rebased from `8152786` onto upstream `f16c347` (conflict in `yr/fixups.json` resolved as upstream's rows plus lane P110 `Restore_Surface` re-appended), its commit rewritten as `d1667d2` and force-pushed to `fork`: focus reports are passed on by default again so the game pauses on focus loss as before (`ignore_system_focus = false`, the Original preset's behaviour), and the change is opt-in through a new Enhancements row `focuspause` ("Pause when unfocused", `on`/`off`, default `on`, in the Original preset; the Enhanced preset leaves it alone) applied by `ra2_host_set_focus_pause`, which sets `ignore_system_focus = !on` and, in app mode, `pause_on_focus_loss = on` with `RA2_NATIVE_IGNORE_FOCUS`/`RA2_NATIVE_FOCUS_PAUSE` still overriding; the fork tracking ids (GAME-010, GAME-014, HOST-013) were removed from the comments, the commit message, the PR title and body and the reply (`issuecomment-7976936728`), and the P110 fixup wording no longer says the host pause is off by default; `docs/PLAYING.md` now says the game pauses on focus loss, names the row and keeps `RA2_NATIVE_IGNORE_FOCUS=1` for scripted or remote runs. PR #48 (`pr/scale-movies`) was rebased from `5f1f131` onto `f16c347` without conflicts, rewritten as `eeedae7` and force-pushed: `moviescale` is in both presets (`('moviescale', 'off')` in Original, `('moviescale', 'on')` in Enhanced), and the comments in `port/src/bink.cpp` and `platform/sdl/host.cpp` now describe the composite-time drawing (the host reads `movie_scale` and `movie_rect` in `draw_picture`; the Bink copy itself is unchanged), with the reply posted on PR #48 (`issuecomment-7977047217`); both PRs now show `MERGEABLE`/`CLEAN`. Verified on Linux with `build/conv` (clang 21): on the PR #47 branch, YR to its main menu logged default `host: focus pause on: focus reports passed on, host pause off`, `RA2_NATIVE_ENHANCEMENTS=focuspause=off` `host: focus pause off: focus reports ignored, host pause off`, `RA2_NATIVE_IGNORE_FOCUS=1` `host: focus pause on: focus reports ignored (RA2_NATIVE_IGNORE_FOCUS), host pause off` and `RA2_NATIVE_FOCUS_PAUSE=1` `host: focus pause on: focus reports passed on, host pause on`; `gen-yr/units/dsurface.cpp` carries the P110 fixup at line 310; ctests `ra2-main-menu-movie` (44.13 s), `yr-native-controls` (241.18 s) and `yr-native-movie-list` (63.61 s) passed. On the PR #48 branch, `RA2_NATIVE_ENHANCEMENTS=preset=original` logged `... hd vehicles off, movies off` and `preset=enhanced` logged `... hd vehicles 2, movies on`; `ra2-main-menu-movie` (44.15 s) and `yr-native-movie-list` (63.60 s) passed. `main` carries the same changes (focus defaults and row, presets, comments, P110 wording and the `PLAYING.md` note), rebuilt cleanly; its probe read `host: focus pause on: focus reports passed on, host pause off` by default and `host: focus pause off: focus reports ignored, host pause off` with `focuspause=off`, the preset probes read `movies off` and `movies on`, and `ra2-main-menu-movie` (45.73 s), `yr-native-controls` (241.18 s) and `yr-native-movie-list` (63.62 s) passed; `.ai/core-reference.md` HOST-013, HOST-001's index line and GAME-010's revision note were updated for the opt-in row. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 29 has the six canonical sections in order, and the log holds 29 of 100 entries.

#### Next Steps:

Await Mike's re-review of PRs #47 and #48 (and PR #45's merge); then merge current upstream into `main` (`origin/main` `f16c347`: 0.1.10, the merged PR #42 and PR #35 Android), and continue with the P103 refused-load cleanup and the remaining fork-only backlog (software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes, fork-local docs/tooling).

#### Files Modified:

- docs/PLAYING.md
- platform/sdl/enhancements.cpp
- platform/sdl/host.cpp
- port/src/bink.cpp
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 30 COMMIT Unreleased 2026-12-22T20:28:32-07:00

#### Coming From:

Unreleased dee411e

#### Purpose:

Merge current upstream main into the fork's main and verify the fork features still build and pass after the Android PR and the merged PR #42.

#### Outcome:

Upstream `origin/main` at `f16c347` (8 commits since the merge base: `c9ec43d` Version 0.1.10, PR #35 Android arm64 phones and tablets from the Linux build including its platform/android host, launcher and CMake changes, and PR #42 member-clicks outside dialogs as merged upstream `45e2902`/`e1b4391`) was merged into `main` with no conflicts. `port/src/user32.cpp` is identical to upstream after the merge (the fork's gated outside-click drop matches the merged PR #42); the fork features remain in the merged tree (focus reports passed on by default with `focuspause` row, `moviescale` in both presets, vsync-gated present cap with the per-game-frame rule, fork fixups and docs). `build/conv` rebuilt cleanly with clang 21 (RA2 443 and YR 467 generated units, link closure 63 RA2 / 55 YR undefined). Twelve targeted ctests passed (`/tmp/ctest-merge-f16c347.log`): `mod-import-build`, `mod-import`, `yr-native-mod-keys`, `yr-native-movie-list`, `yr-native-hd-vehicles`, `yr-native-window-resize`, `ra2-native-window-resize`, `ra2-main-hd-vehicles`, `ra2-main-controls-modern`, `ra2-main-menu-movie`, `one-game-launcher` and `one-game-toggle`. A post-merge YR startup probe logged `enhancements: vsync off, ... hd vehicles off, movies off`, `enhancements: bug fixes off` and `host: focus pause on: focus reports passed on, host pause off` (`/tmp/mergecheck/run.log`). The full suite was not rerun, by the owner's standing decision that a rebase or merge does not require it. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 30 has the six canonical sections in order, and the log holds 30 of 100 entries.

#### Next Steps:

Fix the P103 refused-load cleanup (clear the scenario before `Load_Game` returns false, or null-guard `TechnoClass::RemoveSight`'s `House->Class`, and extend `ra2-native-reload` to start a game after the refusal); decide on the remaining fork-only backlog (software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes, fork-local docs/tooling); monitor PRs #45, #47 and #48 for Mike's review and handle any review or merge.

#### Files Modified:

None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 31 COMMIT Unreleased 2026-12-22T23:40:49-07:00

#### Coming From:

Unreleased 292b31b

#### Purpose:

Fix the P103 refused-load cleanup so a refused save is cleared immediately and a new game can be started afterwards, and extend `ra2-native-reload` to start a skirmish after the refusal.

#### Outcome:

The P103 refusal path in `Load_Game` (both `ra2/fixups.json` and `yr/fixups.json`) now repairs the whole-map state the refused read left behind and clears the scenario before returning false: `Map.Post_Load_Radar_Fixup()` fixes the raw saved pointer id left in `Map.RadarTrackingTable` (a refused load had already run `Get_All`; starting a new game without this crashed with SIGSEGV in `RadarClass::Radar_Untrack` during `Clear_Scenario`, fault address `0x10002888`), then `Clear_Scenario()` deletes the half-loaded objects. The sight removals that the clear reaches now null-guard `House` and `House->Class` (`TechnoClass::RemoveSight` in the RA2 rebuild, `TechnoClass::vt_entry_48C` in YR), because a pointer whose id was announced by two objects is NULLed by `ra2port_original_swizzle_pointer` (the owner's earlier crash in `RemoveSight` on `House->Class == NULL`). A second bug found while testing a skirmish started after the refusal is fixed in both trees' `src/skirmish.cpp`: the Start Game node (`new NodeNameType`) set only Name, Country, ColorIdx and Time, leaving `Slot.SpectatorFlag`, `InitialCountry` and `InitialColor` as uninitialised heap memory; after the refused load reused that memory `SpectatorFlag` read -1, `Is_Observer` treated the player as an observer, and the new skirmish started with no starting units and a loss at frame 91. The node is now zeroed first, as the network lobby does. `ra2/tests/ra2_routes.py` route `reload` (`ra2-native-reload`) now gives the `RBOLD.SAV` refusal run an input script (`REFUSED_START`, 45 s) that backs out of the load dialog and Single Player menu, then starts a skirmish and checks the player's starting units at frame 1 (`harness-state 1 selected 0; AMCV...`), no immediate loss and at least 300 frames run, with the refusal still logged and no fault. Verified on Linux with `build/conv` (clang 21): the repro (RBOLD.SAV refused, scripted skirmish) crashed in `RadarClass::Radar_Untrack` before the fix and after it runs a normal skirmish with the player's starting units (`/tmp/pr103/good1.log`); `ra2-native-reload` passed in 236.81 s; targeted ctests `ra2-native-save` (110.77 s), `yr-native-save` (71.75 s), `yr-native-skirmish-smoke` (75.36 s), `yr-native-keys-load` (90.44 s), `yr-native-save-dialog` (70.41 s), `ra2-native-skirmish` (75.38 s), `yr-native-window-resize` (75.43 s) and `ra2-native-window-resize` (72.29 s) passed (`/tmp/pr103/ctest-targets.log`). YR's refused-load path was checked manually with a YR duplicate-id save (refused with no fault, then a scripted skirmish reached its start waypoints and ran 816 frames; `/tmp/pr103/yr-rs.log`). Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 31 has the six canonical sections in order, and the log holds 31 of 100 entries.

#### Next Steps:

Decide on the remaining fork-only backlog (software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes, fork-local docs/tooling); monitor PRs #45, #47 and #48 for Mike's review and handle any review or merge; if the Allied 3 win crash recurs, reproduce it under an AddressSanitizer build from `SAVE3E8D.SAV`.

#### Files Modified:

- ra2/fixups.json
- ra2/tests/ra2_routes.py
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 32 COMMIT Unreleased 2026-12-23T18:16:39-07:00

#### Coming From:

Unreleased d8407db

#### Purpose:

Sync the fork's `main` with upstream 0.1.11 (`f67b14c`), reconcile the conflicts with the fork's P103 and diagnostic changes, and verify the merged tree builds and passes the affected Linux checks.

#### Outcome:

Upstream `origin/main` at `f67b14c` (Version 0.1.11; 14 commits since `f16c347`: PR #54 the mouse-thread upload crash fix, PR #45 the fork's present throttle, PR #47 Pause when unfocused with lane P110, PR #48 Scale movies, the Android release commits with the signed APK script, notices and save-layout fix, `6d32e5e` the version line, and `f67b14c` room for a seventeenth Enhancements row that raises `kEnhRows` to 17, moves `kEnhLabel` to `0x7F28` and moves `yr/tests/yr_interface_size.py`'s clicks) was merged into `main` as `6eedc5f` with the fork's commits as the first parent. Three conflicts were resolved. `platform/sdl/enhancements.cpp` takes upstream's declaration and apply order for `ra2_host_set_movie_scale` and `ra2_host_set_focus_pause` and its preset-map line wrapping, with both the `moviescale` and `focuspause` rows and presets present. `platform/sdl/host.cpp` takes upstream's PR #54 `upload_picture` row snapshot and the `read_usable()` refactor and drops the fork's duplicate `ra2_host_set_movie_scale` definition, which PR #48 now supplies, while the fork-only `RA2_NATIVE_SOFTWARE_RENDER` build block, the `host: renderer` log line and the `RA2_NATIVE_PRESENT_TRACE` diagnostic remain. `yr/fixups.json` takes upstream's rows including the `src/dsurface.cpp` P110 row and re-appends the fork's P103 `src/techno.cpp` and `src/skirmish.cpp` rows at the tail (344 rows). `yr/tests/yr_interface_size.py` auto-merged with upstream's 17-row click positions and the fork's write-folder 800x600 `RA2MD.INI` pin. `build/conv` rebuilt cleanly with clang 21 (link closure 63 RA2 and 55 YR undefined; 270 and 282 initialiser sections deferred) and the twelve targeted ctests passed 4 in parallel (`/tmp/ctest-merge-f67b14c.log`, 901.52 s): `yr-native-save` (70.66 s), `yr-native-skirmish-smoke` (75.41 s), `yr-native-movie-list` (63.61 s), `yr-native-interface-size` (151.01 s), `yr-native-controls` (241.11 s), `ra2-native-save` (110.77 s), `ra2-native-skirmish` (75.38 s), `ra2-native-reload` (236.81 s), `yr-native-window-resize` (75.45 s), `ra2-native-window-resize` (72.75 s), `ra2-main-controls-modern` (43.34 s) and `ra2-main-menu-movie` (45.84 s). Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 32 has the six canonical sections in order, and the log holds 32 of 100 entries.

#### Next Steps:

Step 3 is held off pending the owner's decision: whether to offer the P103 refused-load cleanup (`ra2/fixups.json` and `yr/fixups.json` rows plus the `ra2-native-reload` script extension) upstream as a PR off current `origin/main`, and whether any of the remaining fork-only backlog (the software-render diagnostic option, `RA2_NATIVE_PRESENT_TRACE`, the small test fixes and the fork-local docs/tooling) goes upstream; PRs #45, #47 and #48 merged upstream in 0.1.11 and no open aquasock PRs remain. If the Allied 3 win crash recurs, reproduce it under an AddressSanitizer build from `SAVE3E8D.SAV`.

#### Files Modified:

- platform/sdl/enhancements.cpp
- platform/sdl/host.cpp
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 33 COMMIT Unreleased 2026-12-28T13:01:27-07:00

#### Coming From:

Unreleased 90a431a

#### Purpose:

Fix the diagonal cursor drift during mouse wheel or trackpad pinch zoom with "Trackpad and wheel zoom" enabled.

#### Outcome:

In the clean 0.1.14 tree (`main` at `90a431a`), the wheel and pinch zoom bug was reproduced in Yuri's Revenge: with `zoomgestures=on`, each wheel notch zoomed the view about the pointer (2.000 to 2.199 and onward) while the game-drawn cursor drifted down-right from the fixed physical pointer because the host re-laid out the picture for the new zoom without re-posting the pointer through the new window-to-game region mapping. `platform/sdl/host.cpp` now records the real mouse's window position from non-scripted motion, button, and wheel events (and the pinch path), invalidates it on mouse-leave, minimize, or a touch taking over, and in `update_layout()` compares `zoom_on` and `map_zoom` before and after the layout; when a zoom step changes them while in play, it maps the saved window point through the new region mapping, clamps it to the picture, and posts `WM_MOUSEMOVE` via `mouse_move()` so the game's `GetCursorPos()` follows the pointer instead of the stale pre-zoom pixel. Scripted `zoom` and `move` steps are unaffected. `build/upstream-0.1.14` rebuilt cleanly with clang 21 (the RA2 and YR native and engine targets), and the rebuilt combined app was launched windowed for a manual test; the user reported the cursor stayed fixed. No automated regression test was added because the user directed to drop it. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 33 has the six canonical sections in order, and the log holds 33 of 100 entries.

#### Next Steps:

The fix is complete on the local clean 0.1.14 `main` branch; no further work is required for this bug. If the project later resumes automated coverage for zoom input, a regression check around the wheel-zoom cursor position can be added, but the owner deferred it for this cycle.

#### Files Modified:

- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---

## 34 COMMIT Unreleased 2026-12-28T15:08:46-07:00

#### Coming From:

Unreleased d838593

#### Purpose:

Eliminate the one-to-few-frame flash of the map and cursor to the old zoomed position when wheel or trackpad pinch zoom changes the map geometry in Yuri's Revenge.

#### Outcome:

In the clean 0.1.14 tree with the cursor-drift fix from entry 33, a zoom step at the end of a frame changed the map geometry (`ra2_enh_map_show` / `ra2_enh_map_view` bumped `show_generation`) after that frame had already rendered, so the host adopted the new zoom layout while its texture still held the previous frame and presented the old map and cursor through the new layout for a frame or two. `platform/sdl/enhancements.cpp` now records the geometry generation that the last completed `GScreenClass::Render` drew through `ra2_enh_map_frame_rendered()` and exposes it via `ra2_enh_map_rendered_generation()`; `platform/sdl/host.cpp` skips presenting a picture whose rendered generation does not match the current geometry generation (tracking the texture's generation across deferred presents and dropping it on texture reset), so the previous valid frame stays on screen until the frame drawn for the new geometry arrives. `yr/fixups.json` and `ra2/fixups.json` add `src/gscreen.cpp` rows that declare and call `ra2_enh_map_frame_rendered()` immediately after `MouseCursor->Draw_Mouse(CompositeSurface)` and before `Blit_Display()`. `build/upstream-0.1.14` rebuilt cleanly for `yr-native`, `ra2-native`, and `ra2yr-native`; the rebuilt combined app was launched windowed, and the user reported the flash fixed. Core-syntax audit passed: `.ai/core.md` is unchanged (SHA-256 fa51201808ab3fafbc49f70878aa3e46a49eeff377e8c50cd6ef4baa62515b36), entry 34 has the six canonical sections in order, and the log holds 34 of 100 entries.

#### Next Steps:

No further work remains for this zoom flash bug. Unrelated: the settings file has `mod_yr=mental-omega`, but the launch log reports the mod was not found in the app's or game's Mods folder; verify the Mental Omega install path when mod play is next tested.

#### Files Modified:

- platform/sdl/enhancements.cpp
- platform/sdl/host.cpp
- ra2/fixups.json
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---
