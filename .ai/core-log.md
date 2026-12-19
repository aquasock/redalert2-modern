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
