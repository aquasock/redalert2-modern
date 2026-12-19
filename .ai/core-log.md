## 1 COMMIT Unreleased 2026-12-08T07:04:13-07:00

#### Coming From:

Unreleased fd085ba

#### Purpose:

Establish the native x86_64 Linux build of redalert2-modern and prove it reaches the Red Alert 2 main menu without Wine.

#### Outcome:

The Linux target was added to the RA2 build in three commits (`9009503`, `ff3cfaa`, `c0e95ba`), which predate this log's creation and are recorded together here as the bootstrap cycle. `./build.sh linux` configures with clang 21, libc++ and lld and produces `build/linux/ra2-native`, an `ELF 64-bit LSB pie executable, x86-64`, linking SDL3, libc++, libc and libm from the Ubuntu packages. The three mechanisms the Mac build obtained from Mach-O were given ELF forms: `yr/tools/defer_initializers.py` renames each object's `.init_array` to `ra2_initarr` in place so `ld.so` no longer runs the units' static initialisers and `ra2/glue/rb_host_glue.cpp` replays them after the original data loads; `tools/weaken_duplicates.py` sets `STB_WEAK` on later duplicate definitions to reproduce VC6 select-any; and `tools/link_closure.py --target linux` writes the address aliases as linker `--defsym` options because ELF has no ld64 `-alias_list`. The tools also learned the ELF name spelling (no leading underscore), which had silently zeroed the alias and `.bss` tables. Game data was installed to `/home/vash/Games/RedAlert2` from the user's Allied and Soviet ISOs plus the official 1.006 patch; `game.exe` is 4,485,392 bytes, SHA-256 `e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f`, the exact build `port/include/ra2port/game_builds.hpp` accepts. Verification: `--run-to=menu` reports `target menu; stopped: target reached after 13868 ms` with dialog 0 shown and 11 controls, and the Westwood splash renders at 640x480 16 bpp; the user independently observed the window and reported reaching the main menu. An apparent intermittent startup hang was diagnosed as a harness invocation error rather than a port fault: `BinkHandle::Draw_Frame` pauses the movie while `!GameInFocus`, the X session never focuses the SDL window, and every upstream test sets `RA2_NATIVE_IGNORE_FOCUS=1` for that reason; with that variable and real Bink decoding enabled the run reached the menu in three of three attempts at 13.87 s with zero pauses, and `tools/check_tree.py --game-exe` reports clean. A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds one entry against the 100-entry limit. No human-visual regression beyond the menu was attempted, and skirmish, save, and campaign checks were not run.

#### Next Steps:

Run the upstream played checks against the Linux binary (`ctest -L ra2-quick` with `RB_DATA_DIR` set) to find the first functional gap past the menu, and add a deterministic script under `tools/` that performs the Linux smoke run with the correct harness environment so the focus dependency is not rediscovered. `BINKW32.DLL` must be present in the data folder for movie video, and that requirement should be stated in the Linux build documentation.

#### Files Modified:

- build.sh
- CMakeLists.txt
- platform/linux/dialect_linux.hpp
- platform/linux/host_linux.cpp
- platform/sdl/mod_import.cpp
- port/include/ra2port/prelude.hpp
- port/src/crt.cpp
- port/src/original_save.cpp
- port/src/os_linux.cpp
- port/src/storage.cpp
- port/src/wsock32.cpp
- ra2/glue/rb_host_glue.cpp
- ra2/ra2.cmake
- ra2/tools/ra2_aliases.py
- ra2/tools/ra2_data.py
- ra2/tools/ra2_original_layouts.py
- ra2/tools/ra2_probe.py
- tools/link_closure.py
- tools/original_layouts.py
- tools/weaken_duplicates.py
- yr/sdk/yr_prelude.h
- yr/tools/defer_initializers.py
- yr/tools/yr_sdk.py

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

---

## 2 COMMIT Unreleased 2026-12-08T07:09:05-07:00

#### Coming From:

Unreleased 26d516c

#### Purpose:

Establish the project's technical reference library and bring the published documentation up to date with the Linux target.

#### Outcome:

Two documentation changes. `.ai/core-reference.md` was created from the structure of TinyTang's reference: a topic catalog with eight topics (`GAME`, `DATA`, `VIDEO`, `WIN32`, `OBJ`, `TOOL`, `HOST`, `LIC`), an active-routing table, a fast lookup index, seventeen records, the canonical record template, the maintenance boundary, and an empty retired-id table. The records are facts established during the Linux cycle and are the ones a future agent would otherwise re-derive: the accepted `game.exe` build identity and section hashes (`GAME-001`), the retail disc layout (`GAME-002`), the 1.006 patch's registry requirement and its `Wow6432Node` relocation in a 64-bit prefix (`GAME-003`), the files a start opens and the one file movies need (`DATA-001`), the Bink decoder table requirement (`VIDEO-001`), the movie pause on lost focus (`HOST-001`), the four ELF link mechanisms (`OBJ-001` to `OBJ-004`), the six toolchain behaviours that decided the Linux build (`TOOL-001` to `TOOL-006`), and the licence position (`LIC-001`). Negative results are recorded as such, including that libc++ 21 has no `char_traits` for `unsigned short` and that `__start_`/`__stop_` require a C-identifier section name. `README.md` gained a Status table stating how far each of the four targets has been taken, with the Linux row marked new and less proven; the intro now names Linux and describes the per-target architecture; the build table gained `./build.sh linux`; a Building on Linux section was added with the apt package list, the llvm-mingw requirement, the run command, the `BINKW32.DLL` dependency and the `RA2_NATIVE_IGNORE_FOCUS=1` requirement for automated runs; the running and checks sections gained Linux lines and the per-platform settings paths; and History records the Linux cycle. `docs/PLAYING.md` gained section 7, Opening RA2 on Linux, with the build and run steps and the honest limits (no first-start prompt, no installer, least proven target), renumbering Known issues to section 8, and its movies and platform-limits entries were extended to Linux. Verification: `tools/check_tree.py --game-exe` reports clean over 2,914 files with 2,549 vendored files matching their PIN, and the apt package names, the test registration (`ctest --test-dir build/linux -N` lists 88 tests and zero under the `ra2-wine` label, 13 under `ra2-quick`) and the XDG paths the Linux host uses were each checked against the machine before being written down. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 2 follows the canonical template and ordering with six sections, the log holds two entries against the 100-entry limit, the new records follow the section 6 template with all nine fields, every record carries a status, a source and a verification note, and no settled history was rewritten.

#### Next Steps:

Run the played checks against the Linux binary (`ctest --test-dir build/linux -L ra2-quick` with `RB_DATA_DIR` set) and record the first functional gap; add records to `.ai/core-reference.md` as new Win32 or DirectX behaviour costs time; and consider a first-start prompt for the Linux target so the folder need not be passed on the command line.

#### Files Modified:

- README.md
- docs/PLAYING.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 3 COMMIT Unreleased 2026-12-08T07:25:23-07:00

#### Coming From:

Unreleased 03ee281

#### Purpose:

Record the user's hands-on acceptance of the Linux build playing the intro movie and a skirmish, including a 1920x1080 widescreen session.

#### Outcome:

The Linux binary `build/linux/ra2-native` was run twice as an ordinary interactive session on the user's own installation, not through a test harness, and the user played it and accepted the result. Session one started at 640x480 and the user watched the intro movie and played a skirmish to its end (`game-over: abort at frame 4957`); session two was started after setting `[Video]` `ScreenWidth=1920` and `ScreenHeight=1080` in `ra2.ini` and exporting `RA2_NATIVE_WIDESCREEN=1`, and the user watched the intro and played a skirmish again (`game-over: abort at frame 1657`), at a 1920x1080 window in fullscreen. The substring `abort` in both lines is the player's own Abort from the in-game menu, which `ra2/glue/mainloop_native.inc` reports as one of its four documented endings, not a fault; both runs returned to the main menu afterwards. Neither session reached a single link-closure trap: a count of `unrecovered` and `trap reached` lines in both logs is zero, so no recovered-code gap was hit across two skirmishes, two intros and the menus. Audio came up on PipeWire (`Built-in Audio Analog Stereo`, 44100 Hz stereo) and the user reports it correct. The widescreen path behaved as designed once the window was large enough: `widescreen: 1920x1080 -> 1440x1080` while the window was 800x600 points, then `widescreen: 1440x1080 -> 1920x1080` after the window was resized, with the map view growing from 472x448 at 640x480 to 1752x1048 at 1920x1080; the in-play dialogs stayed boxed at 1024x768 centred in 1920x1080, which is the intended behaviour. The menu at 16:9 is pillarboxed in black because the original shell artwork is fixed 4:3; that is the game's own art, not a scaling defect. Three Linux host gaps were found and are recorded here rather than fixed: widescreen requires `RA2_NATIVE_WIDESCREEN=1` on Linux where the Mac enables it automatically, the fullscreen hint text names the Mac keys although Alt+Return is what works, and the window does not adopt the desktop resolution without being resized by hand. Verification is the two run logs and the user's report; `ra2.ini` in the data folder is now at 1920x1080 with the previous file kept as `ra2.ini.bak`, and no repository file outside `.ai/` was touched by the runs. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 3 follows the canonical template and ordering with six sections, the log holds three entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Exercise the campaign, a save and a load, LAN and the Enhancements page on Linux, since those are the untested areas, and treat the save path as the likeliest to fail because it converts the original's i686 object images to the native layout. Fix the three host gaps found: enable widescreen automatically on Linux as the Mac does, correct the fullscreen hint to name Alt+Return, and adopt the desktop resolution at start. Those changes alter behaviour and have not been made.

#### Files Modified:

- README.md
- docs/PLAYING.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: PASS

---

## 4 COMMIT Unreleased 2026-12-08T07:39:39-07:00

#### Coming From:

Unreleased 05eabbd

#### Purpose:

Close the three Linux host gaps recorded in entry 3 and repair two build-tool faults the verification of them exposed.

#### Outcome:

Widescreen is now the default for a played Linux desktop. `widescreen_on()` returns true on Linux unless `RA2_NATIVE_WIDESCREEN=0` is set, and false during a `--run-to` run so a comparison test keeps the mode its INI names; that needed a new `ra2port_is_test_run()` in `port/src/run_progress.cpp`, because `ra2_sdl_host_options` is only reached in app mode and Linux never enters it. A new `size_window_to_desktop()` in `platform/sdl/host.cpp` sizes the window to the display's usable area at start, which is what lets the game adopt the desktop resolution without a manual resize; it defers to `RA2_NATIVE_WINDOW_SIZE` and `RA2_NATIVE_WINDOW_ZOOM` because the layout tests depend on getting exactly the size they ask for. The fullscreen hint now reads Alt+Return on Linux as it already did on Windows, since both Alt+Return and the Super key's Return work. Verification: an interactive start opened at 1895x1052 on a 1920x1080 display (the usable area less the title bar) with no resize by hand, at a 1776x1048 map view and zero traps; `RA2_NATIVE_IGNORE_FOCUS=1 RA2_NATIVE_WIDESCREEN=0` produced zero widescreen lines and still reached the menu in 13927 ms; a plain `--run-to=menu` reached the menu in 13976 ms with no widescreen line, so test runs are unchanged; `strings` on the rebuilt binary shows `Fill the screen (also Alt+Return).`; and the static tests pass 5 of 5. Two faults in the build tools were found while running the ctest suite and are fixed in this same cycle. `tools/original_layouts.py` hardcoded `clang++`, which Ubuntu does not install unversioned, so every layout dump died with `FileNotFoundError`; it now resolves the first of `clang++`, `clang++-21`, `clang++-20`, `clang++-19` or `clang++-18` that exists. `ra2/tools/ra2_original_layouts.py` dumped `linux64` layouts without force-including `platform/linux/dialect_linux.hpp` and without the build's `-stdlib=libc++`, so the compile stopped at glibc-versus-Win32 collisions and then at `fatal error: 'cmath' file not found`, and 70 of the save-format classes came back "no record layout"; with both flags the dump lays out every class and `ra2-native-original-layouts` passes. `ra2/ra2.cmake` now passes the build's own `${rb_layouts_target}` to that test so the checked dump uses the same target and compiler as the build. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 4 follows the canonical template and ordering with six sections, the log holds four entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Still untested on Linux are the campaign, save and load, LAN and the Enhancements page. The save path is the likeliest to fail because it converts the original's i686 object images to the native layout, and `ra2-native-original-layouts` now passing means the field maps it produces are sound, which makes a real save-and-load the next thing worth trying by hand.

#### Files Modified:

- platform/sdl/enhancements.cpp
- platform/sdl/host.cpp
- port/src/run_progress.cpp
- ra2/ra2.cmake
- ra2/tools/ra2_original_layouts.py
- tools/original_layouts.py

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: NOT RUN

---

## 5 COMMIT Unreleased 2026-12-08T08:12:18-07:00

#### Coming From:

Unreleased 52cbc1c

#### Purpose:

Combine this fork's Linux work with wormeyman's parallel port in PR #4 by pushing it to that branch.

#### Outcome:

wormeyman opened draft PR #4 against `meastes/redalert2-modern` for a native x86_64 Linux build and, in a comment on issue #1, proposed combining it with this fork's port, crediting this fork's play-testing and `platform/linux/dialect_linux.hpp` approach and inviting `aquasock` as a collaborator on `wormeyman/redalert2-modern`. The user accepted the invitation and directed that the patches be pushed, so the invitation (id 349964183, write permission) was accepted through the API and three commits were pushed to `wormeyman/redalert2-modern` `linux-native`, whose tip went from `c86099e` to `4cc95f5`. The commits are `bb264ec` (size the window to the desktop and keep following it, adding `ra2port_is_test_run` because `ra2_sdl_host_options` is unreachable outside app mode, which Linux never enters), `709c57a` (the layout tools: resolve `clang++` or its versioned package name, ask the probe for Linux flags with `linux=True` so the dump carries `-stdlib=libc++` and the dialect header, and register the layouts test with the build's own `${rb_layouts_target}`), and `4cc95f5` (`build.sh linux` picks the compiler and linker names the distribution actually installs and puts `-stdlib=libc++` on the cmake command line so CMake's compiler check does not need libstdc++ headers). Each carries a `Co-authored-by:` line for `aquasock` and no `.ai/` file was sent. The three tool and build faults were found by this fork while checking whether they explained wormeyman's report that the quick ctests fail on Linux after the first scripted click: on this fork `ra2-native-resolution` passes in 172 s, so the sizing change is not the cause, and the report is still open on their side. Verified on their branch after the push, on Ubuntu 26.04 with clang-21, lld-21 and libc++-21 and no libstdc++-dev: a clean `./build.sh linux -DRB_DATA_DIR=<game folder>` succeeds, its binary reaches the main menu in 13.9 s with zero link-closure traps, `ra2-native-original-layouts` passes, and the five `static` tests pass. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 5 follows the canonical template and ordering with six sections, the log holds five entries against the 100-entry limit, and no settled history was rewritten. No comment was posted to the upstream repository; the user has not yet authorized one.

#### Next Steps:

Wait for wormeyman to respond to the push and to the note that `ra2-native-resolution` passes here, and post a comment only once the user authorizes it. The remaining untested areas on Linux are the campaign, save and load, LAN and the Enhancements page.

#### Files Modified:

- None.

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: N/A

---

## 6 COMMIT Unreleased 2026-12-08T08:46:15-07:00

#### Coming From:

Unreleased 7a2add9

#### Purpose:

Take the save-testing lane that wormeyman assigned this fork and fix what it found.

#### Outcome:

wormeyman answered on issue #1: the layout decision went this fork's way (`host_linux.cpp` moves to `platform/linux/`, beside `dialect_linux.hpp`), they are rebasing onto `4cc95f5` and keeping this fork's versions where the two overlap, they are dropping `storage.cpp`'s `wchar_traits`, and saves are this fork's to test. They also confirmed their `ra2-quick` count is 20 against this fork's 21, and that is explained here: their base commit `bb9871` predates `9a93ae9`, whose `tests/campaign_hover.py` and its `ra2-native-campaign-hover` registration this fork's base `fd085ba` has. Testing the saves found one real defect, in this fork's own Linux port, and it was fixed. `in_image()` compared pointers against the ELF program headers' `p_vaddr` alone, which is a link-time address; this port links PIE, so the real addresses carry a load bias and the range was `[0, ~10 MB)` against pointers near `0x5555_5555_xxxx`, making the test false for every pointer. `in_image()` is what gates `dynamic_name()`, so the empty dynamic name made `original_save.cpp` restore objects by their static declared type, `AbstractClass`'s 1208-byte read had no layout, its vtable pointers and swizzle ids stayed unconverted, and the load died at `pthread_kill` after 7.9 s. The fix adds the bias for `ET_DYN` (from `dladdr`'s `dli_fbase`) and none for `ET_EXEC`. wormeyman's branch does not carry this bug: it walks `dl_iterate_phdr` and adds `dlpi_addr` per segment, which is the more robust route and should win the merge. Verified after the fix: `ra2-native-save` passes in 110.75 s (a save written in the original's compound format and loaded back through the field maps), `ra2-native-combatsave` passes in 110.74 s, and `ra2-native-original-layouts` passes; the nine-test save family reports 100% passed with the six `resave` and `original` routes skipped because this machine holds none of the reference saves from a retail install, so those six are untested rather than proved. Also re-confirmed that the played routes need the game's picture at 1024x768, the resolution their menu clicks were authored at, and that the harness does not set it: wormeyman fixed this independently in `557d534` (lane L9) by building `build/linux/test-data` at configure time with the INI at `RB_TEST_SCREEN`. This fork has no such fix, so its played routes still depend on the installation's own INI, and that is why the first save runs failed here. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 6 follows the canonical template and ordering with six sections, the log holds six entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Take `557d534`'s test-data approach so this fork's played routes no longer depend on the installation's INI, then run the campaign and LAN routes. Report to wormeyman that saves pass on Linux, that their `in_image` should win the merge, and that their missing twenty-first test is `ra2-native-campaign-hover`.

#### Files Modified:

- port/src/original_save.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: N/A

---

## 7 COMMIT Unreleased 2026-12-08T08:50:56-07:00

#### Coming From:

Unreleased 76b77e8

#### Purpose:

Verify, by the user's own play, that a skirmish save written on Linux loads back on Linux.

#### Outcome:

The user played a skirmish in an ordinary interactive session, saved it through the game's own menu under the name "Good", and exited with Exit Game. The game wrote `SAVE5E41.SAV` to the write folder, 898,560 bytes, whose first eight bytes are `d0 cf 11 e0 a1 b1 1a e1`, the OLE compound-file signature the original game writes and reads, so the save is in the original's format rather than the port's old container. A second launch reached the main menu cleanly and the user loaded the save from the game's own Load Saved Game dialog; the game restored the position and the user reports it worked. The restored picture shows the deployed construction yard, the gathered units, the ore field and the 10000 starting credits, which is the state the save was taken in. Neither run reached a link-closure trap, and the load log carries no `no layout` line, no `unmatched` line and no `original-save` complaint, which is the evidence that every object in the save was converted through a field map rather than read as-is; that is the condition `546cf1c` repaired, and this is the first time a save written and loaded entirely through the game's own menus exercised it. The save file is intact and untouched after loading, as expected: the port never writes to the game's installation. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 7 follows the canonical template and ordering with six sections, the log holds seven entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Report to wormeyman that a skirmish save round-trips on Linux, since saves were assigned to this fork and their PR lists them as unchecked. Still untested on Linux: the campaign, LAN, the Enhancements page, a save loaded by a Mac or Windows build (and the reverse), and the six `resave`/`original` routes that need reference saves from a retail install.

#### Files Modified:

- None.

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

---

## 8 COMMIT Unreleased 2026-12-08T08:53:15-07:00

#### Coming From:

Unreleased ba3fe80

#### Purpose:

State the cross-platform save limitation honestly and stop claiming more than was verified.

#### Outcome:

The user asked whether a save made by the Mac or Windows build could be loaded here, to close the item wormeyman's PR lists as unchecked. No such save exists on this machine: a search of the user's home and attached volumes found no Red Alert 2 save anywhere, and the repository tracks none because saves are game data and are excluded by `.gitignore`. The user declined the alternative of generating one by cross-compiling the Windows build and saving from it under Wine, on the grounds that a save this project produced would not be an independent artifact, and that claim would be dishonest; that reasoning is recorded here as the project's position because it applies to any future proposal of the same shape. A save written by this port and read by this port exercises one implementation twice and cannot distinguish a correct format from two errors that agree, so it cannot stand in for a save written by the original game or by another platform's build. The README's Linux row and `docs/PLAYING.md`'s Linux bullet were corrected accordingly: both previously listed saves among the untested areas, which understated what entry 7 established, and both now say that a skirmish save written on Linux loads back on Linux and that saves have not been exchanged with the Mac or Windows builds in either direction, so whether a Linux save opens elsewhere is unverified. Verified: the two documentation files are the only changes; `tools/check_tree.py --game-exe` reports clean over 2914 files with 2549 vendored files matching their PIN. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 8 follows the canonical template and ordering with six sections, the log holds eight entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Report to wormeyman that saves round-trip within Linux but that cross-platform save compatibility is untested here because no Mac or Windows save exists to test with, and that this project will not synthesise one. The item stays open until someone with a Mac or Windows build supplies a save.

#### Files Modified:

- README.md
- docs/PLAYING.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 9 COMMIT Unreleased 2026-12-08T09:25:42-07:00

#### Coming From:

Unreleased 3bc0467

#### Purpose:

Add an enhancement that scales RA2's Bink movies to the picture, after establishing that the game's own Stretch Movies option cannot do it.

#### Outcome:

The user reported that RA2's movies play as a small 640x480 image in the middle of a 1080-line picture and asked whether the original author offered a fix. Investigation showed the game's own Stretch Movies option cannot help: `Movie.cpp`'s stretch logic is reached only on the VQA branch of `Play_Movie`, while every RA2 movie is Bink and travels the `BinkHandle` path, a class with no stretch code and no `StretchRect` member, so the option is vestigial, inherited from Tiberian Sun's VQA movies. A first attempt to enable it by reporting `DDCAPS_BLTSTRETCH` in the port's `IDirectDraw` `GetCaps` was reverted without commit once that was established, because it would have enabled a checkbox that does nothing. The feature was then built as an enhancement instead: `port/src/bink.cpp` records the rectangle the last full-movie frame was drawn into (`movie_rect`), `port/include/ra2port/win32_port.hpp` declares it beside `set_movie_scale`, and `platform/sdl/host.cpp` enlarges that rectangle at composite time from the picture texture, keeping its shape and centred, so the game's own surfaces are untouched. `platform/sdl/enhancements.cpp` gains the row Scale movies (Off/On, default Off, so the original look stays the default). A first version scaled inside `bink_video_copy_565` and was wrong: the game draws a movie over its own 640x480 rectangle and assumes only that much of the picture changed, so the enlarged frame survived into the next screen and the Movies & Credits menu came back with its backdrop stretched full-screen and its buttons still at the old size. That version was reverted and `port/src/bink_video.cpp` is unchanged in this cycle; the composite-time version supersedes it. Verified by the user's own play: the intro movie and the Allied 1 briefing fill the 1920x1080 picture with their aspect kept and black side bars, the menu after a movie is correct rather than distorted, a skirmish runs, and the user reported it working. `tools/check_tree.py --game-exe` reports clean over 2914 files with 2549 vendored files matching their PIN. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 9 follows the canonical template and ordering with six sections, the log holds nine entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Offer the enhancement to wormeyman for PR #4, since it is platform-independent and would benefit the Mac and Windows builds too, and note in the docs that the game's own Stretch Movies checkbox remains a no-op. The campaign replay sweep is still unrun: `all01` lost at tick 12393 with 24 of 34 object clicks failing to resolve, and that failure is unexplained.

#### Files Modified:

- platform/sdl/enhancements.cpp
- platform/sdl/host.cpp
- port/include/ra2port/win32_port.hpp
- port/src/bink.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

---

## 10 COMMIT Unreleased 2026-12-08T09:45:18-07:00

#### Coming From:

Unreleased e18ca74

#### Purpose:

Verify by hand-play that a real player's path through a campaign mission works on Linux with the Scale movies enhancement on.

#### Outcome:

The user started New Campaign, played Allied 1 as a player would, and lost it near the end when Tanya was killed; the user reported that everything else ran perfectly and quit safely. The log agrees and is the evidence: over the whole session there were no link-closure traps, no `no layout` lines and no faults. The mission loaded, its briefing played scaled, its objectives and units ran, and the mission's own lose condition fired correctly at frame 12765 (`game-over: player loses at frame 12765`), which is the game's logic ending the game rather than the port failing. A campaign mission **win** therefore remains unverified on Linux: this run exercised the load, play and lose paths, not the victory and score-screen path. Three other things the log establishes. Fullscreen was reached through the game's own Enhancements page (`the Options column slid out`, `page shown (11 rows)`, `enhancements: accepted ... fullscreen on`), so the toggle works from inside the game and needs no command line. The widescreen mode list is offered at that window (`ddraw: display modes (the host's): 864x480 1080x600 1296x720 1384x768 1624x900 1848x1024 1944x1080`), which is the `update_widescreen_modes` path from `52cbc1c` working. The picture ran at 31.2 frames/s in 1080-line fullscreen across thirteen samples. A defect was found while checking whether the fullscreen choice persisted: on Linux it does not. `platform/linux/host_linux.cpp` returns false from `launched_as_app()`, `app_mode` is therefore false unless `--app` is passed, and both `ra2_enhancements_store` and `atexit(save_app_settings)` are called only inside the `if (app_mode)` block of `main.cpp`, so no settings file is written and `~/.local/share/RA2Native` is absent. Every choice made on the Enhancements page is lost when the game exits, which defeats the point of the page for exactly the player who turns Scale movies on. No repository file was changed in this cycle. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 10 follows the canonical template and ordering with six sections, the log holds ten entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Fix the Linux settings persistence: `ra2_enhancements_store` and the settings save should run for a normal launch and not only in app mode, gated so a `--run-to` test run still writes nothing. Then have the user confirm that Fullscreen and Scale movies survive a restart. A campaign mission win, the score screen, the campaign chain between missions, LAN and the six reference-save routes are all still unverified on Linux.

#### Files Modified:

- None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: PASS

---

## 11 COMMIT Unreleased 2026-12-08T09:54:45-07:00

#### Coming From:

Unreleased de1f442

#### Purpose:

Make the Enhancements page's choices persist on a plain Linux launch, which entry 10 found they did not.

#### Outcome:

`platform/sdl/main.cpp` gains `install_settings_without_app()`, called for a normal launch that is not the packaged app and is not a `--run-to` test run. It does what the app-mode block does: loads the settings file, wires `ra2_enhancements_store` so the page writes `enh_*` keys, and registers `atexit(save_app_settings)` so the fullscreen state is recorded on exit. The cause of the defect was that both of those calls sat inside `if (app_mode)` and `launched_as_app()` is false on Linux, so `app_mode` was false and nothing was ever written. The same settings file is used by both paths (`support_dir()/settings`, or `RA2_NATIVE_SETTINGS`), so the app and a plain launch share one file instead of diverging. Verified on Linux against an isolated settings file in four steps: a `--run-to=menu` run wrote no settings file at all; a normal launch closed through the window manager wrote one containing `fullscreen=0`; a file seeded with `enh_moviescale=on` and `enh_vsync=on` was read at the next start, the log reporting `enhancements: vsync on, scaling sharp, ... movies on`; and after that run exited the same keys were still present in the file. The X errors in that run's log come from the window being destroyed under SDL by the test's window manager close and are an artifact of the test, not of a player's quit path. `tools/check_tree.py --game-exe` reports clean over 2914 files with 2549 vendored files matching their PIN. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 11 follows the canonical template and ordering with six sections, the log holds eleven entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Have the user change several Enhancements rows and restart, to confirm each one both persists and takes effect. The campaign mission win and score screen, the campaign chain between missions, LAN and the six reference-save routes remain unverified on Linux.

#### Files Modified:

- platform/sdl/main.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: NOT RUN

---

## 12 COMMIT Unreleased 2026-12-08T10:00:00-07:00

#### Coming From:

Unreleased a08d8bb

#### Purpose:

Take wormeyman's test-data change so the Linux played checks stop depending on the installation's own RA2.INI resolution.

#### Outcome:

Reviewing the six commits #4 gained since this fork's push found one that applied: `557d534`, which makes the played routes read a `test-data` folder beside the build instead of the installation's own `RA2.INI`. `ra2/tools/ra2_test_data.py` was taken verbatim (113 lines, its authorship kept) and `ra2/ra2.cmake` gained the configure-time block that runs it. One adaptation was needed: the upstream commit gates on `RA2_LINUX`, a variable #4's `CMakeLists.txt` defines and this tree does not, so the condition here is `CMAKE_SYSTEM_NAME STREQUAL "Linux"`. This closes a problem that had cost three failed test runs in this session and that had been worked around by editing the user's installation's own `RA2.INI` by hand: the routes' menu clicks are game pixels at 1024x768, while the disc-extracted installation shipped 640x480, so every route reached the main menu, its first click landed off the screen and no game started. Verified: the configure prints `ra2_test_data: /home/vash/Games/RedAlert2 -> build/linux/test-data (ra2.ini, RA2MD.INI at 1024x768)`; `build/linux/test-data/ra2.ini` holds 1024x768 while the installation's still holds 1920x1080, so the install is untouched; `ctest -N -V` shows every route's `--data-dir` pointing at `build/linux/test-data` with `--game-exe` still the installation's; and `ra2-native-skirmish` passes in 75.35 s against it. The generated folder lives under `build/`, which `.gitignore` already excludes. The other five upstream commits were reviewed and not taken: `6781372` restructures the Linux dialect header (crediting this fork's version) so that `_aligned_malloc` is avoided rather than implemented, which is tidier but touches `crt.cpp`, `yr_prelude.h` and `yr_sdk.py` for no functional gain on a working build; `9be9f07` moves `host_linux.cpp` to `platform/linux/`, where this fork's already is; and `d0172b1`, `1acb46e` and `224fea8` are their documentation, which this fork's replaces. Recorded for the next cycle: the user's campaign session left `ALL01T.sav` in the installation, which is a save this port wrote, not a retail one, so it does not answer the cross-platform save question and it changes what the `campaign` route will run against. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 12 follows the canonical template and ordering with six sections, the log holds twelve entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Have the user change several Enhancements rows and restart to confirm each persists and takes effect, then rerun the campaign replay sweep now that the checks no longer depend on the installation's INI.

#### Files Modified:

- ra2/ra2.cmake
- ra2/tools/ra2_test_data.py

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: N/A

---

## 13 COMMIT Unreleased 2026-12-08T10:34:59-07:00

#### Coming From:

Unreleased 7d80fc5

#### Purpose:

Fix the Options sliders, which could only be clicked to a position and not dragged.

#### Outcome:

Found and fixed a host defect, in `platform/sdl/host.cpp`'s `mouse_move`. Windows sets `MK_LBUTTON` / `MK_RBUTTON` in a mouse message's `wParam` while a button is held; this host posted a bare 0 for every `WM_MOUSEMOVE`. The game subclasses the trackbar with `OwnerDraw::Trackbar_Proc` (`ownrdraw.cpp`), whose `WM_MOUSEMOVE` case breaks out when bit 0 is set and otherwise falls through into its `WM_LBUTTONUP` case, which clears `dragging` and calls `ReleaseCapture`. With the flags always clear, the first motion after a press ended the drag: `DispatchMessageA` then routed later motion to the window under the cursor (the dialog, id 0 in the message log) rather than the trackbar. A click still worked because the value is computed inside the `WM_LBUTTONDOWN` case before any motion is needed. `mouse_move` now sets the flags from `button_down`, the same state `press_button` feeds `set_key_state`, so the game's key state and its message flags agree. The diagnosis was checked against evidence at each step rather than assumed: `WM_HSCROLL` carrying `SB_THUMBTRACK` and the game's own TBM queries appear in the captured message log, which ruled out the first theory (that `common_control_proc` had no mouse handling and nothing ever sent `WM_HSCROLL`), and the log's `click ... -> 0x128 id 0` after the first motion is the capture having been released. The bug was present on every platform, since the host is shared; Windows' own USER32 sets these flags, so it never showed there. `port/src/user32.cpp` needed no change and none was made. Verified: the user dragged the sliders and reported them working; `ra2-native-combatsave` passes in 110.72 s, so scripted clicking did not regress; and `tools/check_tree.py --game-exe` reports clean. Also corrected in this entry: the earlier Detail Level comparison in entries 9 and 10 is void, not a negative result, because the slider could not be moved at all, so both runs were at the value already in the INI. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 13 follows the canonical template and ordering with six sections, the log holds thirteen entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Offer the fix to wormeyman for #4, since it is platform-independent and affects every build. Then retry the Detail Level comparison, now that the slider can move, and have the user finish the Enhancements sweep.

#### Files Modified:

- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

---

## 14 COMMIT Unreleased 2026-12-08T10:44:15-07:00

#### Coming From:

Unreleased b6a6b4d

#### Purpose:

Bring `.ai/core-reference.md` up to date with what this session established, before continuing.

#### Outcome:

Six records were added and the routing table and lookup index extended; no existing record was changed, so the diff is 95 lines of insertions. `GAME-004` records the two-valued Visual Details switch, its particle effects and the separate 15 fps floor, and states that the earlier Low-against-High comparison was void. `DATA-002` records the cross-platform save matrix, marked SOURCED because it is wormeyman's evidence on their hardware and not this fork's. `VIDEO-002` records that the game's own Stretch Movies option reaches only the `.vqa` branch, so it is a no-op for every `.bik` movie on every platform, and that enlarging a movie must therefore be an enhancement done at composite time. `WIN32-001` records the Win32 mouse-flag contract that the slider defect turned on, with the message-log tells that separate it from a trackbar-handling fault. `HOST-002` records the settings file and the app-mode gate that hid it on Linux. `TOOL-007` records the played checks' 1024x768 assumption and the test-data folder that satisfies it. The WIN32 topic had no records before this; it now has one. Verification was programmatic over the file: eight sections present in the catalog order, eight catalog topics, 23 records each carrying all nine template fields, no duplicate record ids, every record id present in the lookup index and no index entry without a record, a valid status on each, no table or list inside a statement or consequence, the retired-id table still empty, and `.ai/core.md` showing no diff since `c0e95ba`. One correction is worth recording because it cost a detour: a first validation pass reported `WIN32-001` missing from the index, which was the check's pattern `[A-Z]+-\d+` refusing a topic id that contains digits, not a fault in the file. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 14 follows the canonical template and ordering with six sections, the log holds fourteen entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Return to the LAN failure: two instances reach the Network lobby and the game refuses a duplicate nickname, while the desktop-sizing fix itself is confirmed working (both windows at 800x600). A campaign mission win, the campaign chain, and the remaining Enhancements rows are still unverified on Linux.

#### Files Modified:

- .ai/core-reference.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 15 COMMIT Unreleased 2026-12-08T10:59:04-07:00

#### Coming From:

Unreleased 769f243

#### Purpose:

Fix `ra2-main-lan-pair`, the last check wormeyman named as failing on Linux, and record what it took.

#### Outcome:

Two distinct faults were behind the LAN check's failure, and a third thing that was not a fault at all. The first was the settings path: `tests/lan_pair.py` gave each instance a distinct nickname through `RA2.INI`'s `[MultiPlayer] Handle`, but wrote it only to the Mac's `Library/Application Support` folder. On Linux the game reads `~/.local/share/RA2Native/Game/ra2.ini`, so neither instance's Handle was read, both defaulted to the same nickname, and the lobby refused the second with "name must be unique" — the dialog the user saw. The path and the file name now follow the platform. This is the same fault as `tests/menu_movie.py`, fixed earlier in the cycle; both were Mac-only paths in Linux harnesses. The second was the desktop sizing fixed for `--input-script` runs earlier: wormeyman's diagnosis was that `bb264ec` sized `--app` windows to the desktop, moving the menus out from under the recorded clicks, and both windows now come up at the scripted size. The thing that was not a fault: the run was reported as stuck twice, by the user and by this agent, and both times it was running normally. Alpha and Bravo each processed over 10,000 game frames and Alpha reached its 18,000-frame target at about 60 frames a second; the mouse pinned to an edge issuing orders a tank cannot follow is the check's own edge-scroll and orders phase. The lesson recorded here is to measure the live frame rate before calling a long check stalled: a log whose last line is minutes old looks identical whether the game is hung or simply quiet between progress lines. Verified: `ra2-main-lan-pair` passes in 453.87 s, the first pass on Linux, and `ra2-main-menu-movie` passes in 43.45 s. Also recorded honestly: commit `769f243`, whose message says it is the core-reference update, also carries the `platform/sdl/host.cpp` scripted-sizing guard and the `tests/menu_movie.py` path fix, because they were staged when that commit was made. They are correct and tested; they are simply in the wrong commit for their description. The branch is pushed and shared with a collaborator, so the history was not rewritten to split them. A core-syntax audit was performed: `.ai/core.md` was not changed, entry 15 follows the canonical template and ordering with six sections, the log holds fifteen entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

Offer the four fixes to wormeyman for #4 — the slider drag (`86444a4`), the scripted-run sizing, and the two harness settings paths — with a note that the last two sit inside `769f243`. Then the campaign win and score screen, the campaign chain between missions, and the remaining Enhancements rows are what is left unverified on Linux.

#### Files Modified:

- tests/lan_pair.py

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

---

## 16 COMMIT Unreleased 2026-12-08T12:30:00-07:00

#### Coming From:

Unreleased f381eaf

#### Purpose:

Fix the judder the user saw in play with vsync on in hardware mode: the picture stopped while the mouse moved in the game window, and the game's logic and music ran on.

#### Outcome:

The user isolated the fault themselves and the isolation is the finding: panning with the arrow keys was perfect, panning with the arrow keys while wiggling the mouse stuttered, and software rendering (llvmpipe, before the NVIDIA driver was fixed) never showed it. A build counting presents against the game's own frames confirmed the mechanism: 60 presents a second with **14.7 game frames a second** while the mouse moved, against 60.7 frames with the mouse still. The game draws its own cursor (`WWMouseClass`); every pointer movement redraws it and unlocks the primary surface, which reaches the host as another blit wanting a present, and `present_deferred` runs on every event pump. With vsync on each of those presents waits for the next vblank, so presents asked for faster than the display can show took their slot from the game's own frame -- four presents for every frame. llvmpipe never showed it because software GL does not block on vblank. The fix, in `present_now` (platform/sdl/host.cpp): one present a display refresh at most. The surface always holds the newest picture, so a present that arrives early loses nothing by waiting -- the next shows the cursor where it is by then -- and `deferred_pending` is set again so the request is retried rather than dropped. The refresh period comes from the window's display mode (numerator/denominator when given), defaulting to 60 Hz. This is what the original's Windows cursor did by being hardware: the display showed the pointer, it was not redrawn into the picture and presented again. Measured after: 57.9 presents a second at **62.5 frames** in play with the mouse moving. Three earlier theories were tested and discarded rather than trusted: that adaptive vsync would fix it (it removed tearing but not the judder), that the xfwm4 compositor was double-syncing (the stall frames presented in 0.11 ms, so nothing was waiting), and that focus bouncing caused it (focus counters read zero through the stutter, and the game presented at 60/s while unfocused). Two measurement errors of this agent's own are recorded so they are not repeated: `RA2_NATIVE_PERF_MS=12` put an `fprintf` in the present path once per frame and made the stutter worse (counters belong in memory, printed every few seconds), and `pgrep -c -f "ctest --test-dir"` matched its own command line, which reported tests running that were not. The user played the first campaign mission to completion and saved at the start of the second: no stutter, no tearing, fullscreen, scaled video. Verified: `ra2-native-original-layouts` 56.79 s, `ra2-native-skirmish` 75.39 s, `ra2-main-zoom-menu` 35.43 s, `ra2-main-zoom-menu-ui` 35.22 s, `ra2-main-menu-movie` 43.61 s -- 5 of 5 passed. A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds sixteen entries against the 100-entry limit.

#### Next Steps:

Commit the fix and offer it to wormeyman for #4. The present counter (`RA2_NATIVE_PRESENT_COUNT=1`) is kept as an env-gated diagnostic. Unverified still: the campaign chain between missions, the score screen's own pacing, and YR entirely.

#### Files Modified:

- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

## 17 COMMIT Unreleased 2026-12-08T13:05:00-07:00

#### Coming From:

Unreleased b2acba1

#### Purpose:

Make the sound options' track list usable: it could not be scrolled, by wheel or by keyboard, and the scrollbar the game draws beside it was invisible (user report: "the game lists track 1-8 and my mouse wheel does nothing").

#### Outcome:

Three separate faults, each found by reading the code against a window-tree dump rather than by guessing. **The wheel scrolled a field nothing painted from.** The game subclasses its lists (`OwnerDraw::List_Proc`) and paints each row from its own `Position`, which it takes from `LB_SETTOPINDEX` and clamps to the rows that fit; the port's `listbox_proc` wrote its own `top` instead, so the list never moved. The wheel itself already reached the control: the dispatch posts `WM_MOUSEWHEEL` to the window under the pointer in a shown dialog. The handler now goes through `LB_GETTOPINDEX`/`LB_SETTOPINDEX` with the rows-that-fit clamp the control uses. **The list box had no keyboard at all.** `List_Proc` implements no key handling, relying on the Windows control's own; the port had it for comboboxes but not for lists, so arrows, Home/End and Page Up/Down did nothing. Added in `listbox_proc`: the six keys move the selection and keep it in view through `LB_SETTOPINDEX`, then `LB_SETCURSEL` repaints and notifies. **The scrollbar was invisible because of a class-name case bug.** The game creates it as `"Scrollbar"` and tells its controls apart with `strcmp(GetClassNameA(...), "ScrollBar")` — a case-sensitive comparison that works on Windows only because `GetClassNameA` answers the canonical spelling whatever case the caller passed. The port stored the caller's spelling, so the comparison failed, `Subclass_Control` installed no procedure and created no record, and `Scroll_Proc` returned on its first line (`if (data == 0) return 0`). The window existed, was correctly sized (21x163) and painted nothing. `CreateWindowExA` now canonicalises the predefined class names (Button, ComboBox, Edit, ListBox, MDIClient, ScrollBar, Static) and looks registered classes up without regard to case, answering the spelling they were registered with, as Windows does. This one is general rather than cosmetic: any code comparing a class name the way the game does would have had the same fault. The user confirmed all three: the wheel scrolls all thirteen tracks, the keys move the selection, and the scrollbar is visible and draggable. A diagnostic was added and kept: `RA2_NATIVE_DUMP_WINDOWS=1` prints every visible dialog's controls, size, class and list state twice a second, which is what showed the list at `items=13 ih=19` in 163 px (eight rows) with a `Scrollbar` present but unpainted. Its first version read the port's `cursel` and reported `cur=-1` where the game's subclass holds the selection in its own field; it now asks the control through `LB_GETCURSEL`. `ra2-quick`: 20 of 21 passed. The failure is `ra2-native-pause-screen` (backdrop lit in 89.3% of tiles against the 90% the check wants), and it is **pre-existing and not from this change**: the same test run on the pristine tree above it fails identically at 89.3%/89.3%/89.2% with the column frame at 100%, the numbers this change gives. An earlier run of the changed tree printed `fit: column frame 22.0%`, which looked like a regression; re-running showed 100.0%, so it was run-to-run variance from a stray loading screen, not a difference between the trees. This is the same failure wormeyman reports on his machine (87% against 90%). A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds seventeen entries against the 100-entry limit.

#### Next Steps:

Commit and push. `ra2-native-pause-screen` stays open and is now measured as independent of these changes: the backdrop is lit in 89.3% of its tiles where the check wants 90%, so the art is a fraction of a tile short rather than missing, and confirming it needs the reference picture the check was written against.

#### Files Modified:

- port/src/user32.cpp
- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

## 18 COMMIT Unreleased 2026-12-08T13:50:00-07:00

#### Coming From:

Unreleased ab6965d

#### Purpose:

Stop a click outside the in-game menu from reaching the map: at a higher resolution the menu is drawn in a box smaller than the screen, and clicking the map around it selected units and gave them orders (user report). At 640x480, where the menu fills the screen, there is no such area and the user confirmed the fault is absent.

#### Outcome:

The user's own isolation made this one specific: the fault needs a resolution where the in-game menu is a box rather than the whole screen, which a 2000 game at 640x480 fullscreen never had. `RA2_NATIVE_MSG_LOG` showed why: a click outside the dialog is hit tested to the game window (`click at 1217,447 -> 0x114 (Red Alert 2)`, against `click at 967,471 -> 0x12c (#32770)` inside the box). That is not a port mistake in itself -- RA2's dialogs are modeless (`CreateDialogIndirectParamA` with the game window as owner, the owner never disabled), so on Windows such a click does reach the game window, and the game queues it as a map click. The map's own input cannot run meanwhile: `Ingame_Menu_Dialog` blocks the main loop in `while (SpecialDialog != SDLG_NONE)` after `Pause_Scenario()`, and `Map.Input` in `Main_Loop` is gated on `SpecialDialog == SDLG_NONE`; `Dialog_Message_Handler` returns early for `GAME_NORMAL` and `GAME_SKIRMISH`. What the click did was queue, to be acted on after the menu closed, which is what the user saw. The fix drops a button press or release that hit tests to the game window while any dialog is shown, which is what the menu covering the whole screen did for the player. Recorded honestly: the suppression is justified by the logged routing and by the user's before/after (the orders stopped), not by watching the game's input queue replay a click; the mechanism that made the clicks visible is the reasoned one above, not observed directly. The diagnostic was restructured during the work because its first form logged the hit test *before* the decision and so printed `THE GAME WINDOW dialog up` for clicks the fix went on to drop, which read as though the fix had done nothing; it now logs after the decision (`outside the menu, dropped`). `ctest`: `ra2-native-skirmish`, `ra2-main-menu-movie`, `ra2-main-zoom-menu`, `ra2-main-zoom-menu-ui` and `repo-hygiene` -- 5 of 5 passed. A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds eighteen entries against the 100-entry limit.

#### Next Steps:

Offer the wheel-over-map case to the user as a separate question: the wheel over the map while a menu is up may zoom the map behind it, which this change does not cover.

#### Files Modified:

- port/src/user32.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

## 19 COMMIT Unreleased 2026-12-08T14:05:00-07:00

#### Coming From:

Unreleased 8abc529

#### Purpose:

Make Fullscreen survive a restart on a plain Linux launch (user report: "fullscreen still does not remember its previous state, i have to set it to fullscreen each time").

#### Outcome:

Two halves were missing, both on the non-app path, and each alone would have kept the symptom. **The saved value was never applied.** The window takes its start-up fullscreen from `want_fullscreen`, which only `ra2_sdl_host_options()` sets, and on Linux only the packaged-app block in `main.cpp` called it; `install_settings_without_app()` loaded the file, wired the Enhancements store and saved on exit, but nothing read `fullscreen` into the opening window, so every launch came up windowed whatever the file said. **The save never ran.** A quit goes through the host's `quit()`, which calls `ra2_native_save_settings()` (RA2.INI) and `before_exit()` (`save_and_restart` -> `save_app_settings`) and then `_exit(0)`; that `_exit` skips atexit, so the `atexit(save_app_settings)` in `install_settings_without_app` was dead on the quit path and the settings file was not rewritten. Measured first, not assumed: with `fullscreen=1` in the file the game opened windowed. The fix calls `ra2_sdl_host_options(false, app_settings.get("fullscreen") == "1", save_and_restart)` from `install_settings_without_app`, so the saved value reaches the opening window and `before_exit` runs `save_app_settings` before `_exit`. `app` stays false: `pause_on_focus_loss` must stay off there, and `ra2_install_sdl_host` owns `RA2_NATIVE_FOCUS_PAUSE`. **A third fault turned up while verifying the save, one this change would otherwise have shipped with:** after the first fix the game opened fullscreen but still wrote `fullscreen=0`, because `ra2_sdl_host_fullscreen()` asked the window for its live state at exit and the window is already restored to windowed (or gone) by then. A latch now records the state: `set_fullscreen` sets it, the window's own `SDL_EVENT_WINDOW_ENTER/LEAVE_FULLSCREEN` sets it, and `ra2_sdl_host_fullscreen()` answers the latch OR the live flag, so a fullscreen the host never initiated still counts while the window exists. Verified both directions on this machine: `fullscreen=1`, launch (log `host: fullscreen`, window at 0,0 1920x1080), quit -> file still `1`; then `fullscreen=1`, launch, Alt+Return to windowed (`host: windowed`), quit -> file `0`. The file is therefore being rewritten, not merely left alone. Noted and not chased: closing the window with an X client produces `X Error of failed request: BadWindow (XInputExtension)` in the shutdown log, after the settings are written, which does not affect the saved state. `ctest`: `ra2-main-zoom-menu`, `ra2-main-zoom-menu-ui`, `ra2-main-menu-movie`, `ra2-native-skirmish`, `repo-hygiene` and `host-paths` -- 6 of 6 passed. A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds nineteen entries against the 100-entry limit.

#### Next Steps:

Two reports still open from the same message: the keyboard options dialog leaves pixel debris in its description area when the category changes, and whether the difficulty slider changes a skirmish map is unverified (GAME-004 already records that Visual Details is two-valued).

#### Files Modified:

- platform/sdl/main.cpp
- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

## 20 COMMIT Unreleased 2026-12-08T14:15:00-07:00

#### Coming From:

Unreleased 1450c1a

#### Purpose:

Answer whether the Options difficulty slider changes anything in a skirmish (user: "i did not verify the difficulty slider changes anything in a map. is it easy to check?").

#### Outcome:

It is easy to check, and the answer is **no: the slider does not apply to a skirmish at all.** Difficulty in a skirmish is chosen in the skirmish setup dialog, not in the Options page. The two paths are separate in the rebuild source: `scenario.cpp` applies `Options.Difficulty` only under `if (Session.Type == GAME_NORMAL)` (campaign), and otherwise takes `Scen->Difficulty` from `Session.Options.AIDifficulty` with `Scen->CDifficulty = DIFF_COUNT - 1 - Scen->Difficulty`; the per-opponent Easy/Normal/Hard choice lives in `Session.Options.AISlots.Difficulties[]` (skirmish.cpp). Measured rather than argued: with the same skirmish route run at `RA2.INI [Options] Difficulty=2` and then `Difficulty=0`, the game reported the identical state both times -- `options 0/2, scenario 0, scenario AI 2, player house 1` -- so the slider changed nothing. Where it does apply it matters, and the rules say how much (read from the parsed `Rule->Diff[]`): Easy armor 1.19 / rate of fire 0.79 / AI build 0.79 / team delay 2000, Normal 1.00 / 1.00 / 1.00 / 2500, Hard 0.79 / 1.19 / 1.00 / 3500. The campaign's five slider positions map onto those three levels in `init.cpp`: 0 -> player Easy/AI Hard, 1 -> player Normal/AI Hard, 2 -> Normal/Normal, 3 -> Normal/Easy, 4 -> Hard/Easy. One suspicion raised and disproved on the way: `Options.Difficulty` is clamped to 0..4 in `options.cpp` while `DIFF_COUNT` is 3, which looked like an out-of-bounds index into `Rule->Diff[]`; the campaign switch has a case for 4 and maps it to `DIFF_HARD`, so the slider is safe, and a hand-edited `Difficulty=4` is too. A diagnostic was added and kept: `RA2_NATIVE_DIFF_LOG=1` prints, at the first loop frame of a game, the slider, the scenario's two difficulty fields, the player house's, and each level's biases. `ctest`: not re-run for this entry -- the change is an env-gated read of existing globals and the skirmish route it was measured with passed in the previous entry's run set. A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds twenty entries against the 100-entry limit.

#### Next Steps:

Report to the user that the slider is the campaign's and that skirmish difficulty is set per opponent in the setup dialog, so nothing is broken. Still open from the same message: the keyboard options dialog leaves pixel debris in its description area when the category changes; the cause is read as the game's own `Static_Proc` drawing plain text over `AlternateSurface` without restoring the captured background (`data->Back` is blitted only in the image and shape modes), which needs a decision on patching vendored behaviour before it is touched.

#### Files Modified:

- ra2/glue/mainloop_native.inc

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

## 21 COMMIT Unreleased 2026-12-08T15:10:00-07:00

#### Coming From:

Unreleased 42ebb02

#### Purpose:

Stop the render-scaled screen size from being offered as a selectable display mode, which compounded on every pick until the picture came apart and the game aborted (user report: "i was changing a bunch of video setting and kept corrupting the sdl canvas more and more until the program crashed").

#### Outcome:

The user's crash log carried the mechanism. `Options`' Set Game Resolution enumerates modes through `EnumDisplayModes`, which lists the current DirectDraw mode as well as the fixed set; the current mode is what `SetDisplayMode` recorded, and with Zoom gestures on that is the *render-scaled* screen, not the player's mode. In the log the list reads `... 1784x1080 1800x1200` before Zoom gestures were turned on and `... 1784x1080 3400x2128` after, and 3400x2128 is exactly `(1784-168)*2+168` -- `RB_Render_Size`'s output for the player's 1784x1080. Picking that row asked for the scaled screen as though it were a mode: `Change_Display_Mode` runs `RB_Render_Size` at its top, so it scaled again (3400x2128 -> 6648x4288), and `SetDisplayMode` then recorded the new screen, which the list offered again. Each pick grew the surfaces; the log's last frames show the screen at 3368x2128 with the picture already breaking up, then the abort. Fixed with `RB_Nominal_Size` in `ra2/glue/zoom_native.inc`: the inverse of `RB_Render_Size`, answering the player's mode for a scaled screen size from the `nominal_width`/`nominal_height` it recorded (the 168-column sidebar and 32-row command bar subtracted before dividing, so no rounding drift). `EnumDisplayModes` (port/src/ddraw_dsound.cpp) lists that instead of the raw current mode; the weak default there is the identity, so a build without Zoom gestures is unchanged. Verified the function on this machine rather than by inspection: with Zoom gestures on and the game screen 3416x2128, a temporary print read `3416x2128 -> 1792x1080`, the player's mode exactly; the print was then removed. The startup path was checked for a double scale too -- only one `render scale 2` line appears at start, so the mode set at boot is the player's, not the screen's. Residual, not fixed and not corrupting: `startup.cpp`'s fixup runs `RB_Render_Size` on `Options.ScreenWidth` itself, so that field holds the scaled size while the mode list now offers the nominal one; picking the mode already in use therefore reads as a change and shows the "keep this mode?" prompt once. Harmless, and the next pick leaves both in the player's size. `ctest`: `ra2-native-resolution`, `ra2-native-original-layouts`, `ra2-main-zoom-menu`, `ra2-main-zoom-menu-ui` and `repo-hygiene` -- 5 of 5 passed, and `ra2-native-resolution` reported the fixed list with no scaled entry (`640x480 ... 1920x1200`). A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds twenty-one entries against the 100-entry limit.

#### Next Steps:

The user should change video settings repeatedly with Zoom gestures on to confirm the growth is gone; the one-off mode prompt on re-picking the current mode is the known residual. YR's `yr/glue/yr_map_zoom.cpp` has the same shape (`Yr_Render_Size`, and its mode list) and was deliberately not touched: it could not be verified on this machine.

#### Files Modified:

- ra2/glue/zoom_native.inc
- port/src/ddraw_dsound.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: N/A

## 22 COMMIT Unreleased 2026-12-08T15:25:00-07:00

#### Coming From:

Unreleased 7ce9506

#### Purpose:

Stop the widescreen check asking for a mode change at every idle step when the window's aspect and the current mode differ by one 8-pixel step, which churned the surfaces until the game crashed (user report: "i think i clicked on network and it just crashed", after changing many video settings).

#### Outcome:

The crash left no core dump (this machine's `core_pattern` is apport, which did not capture the process), so the evidence is the run's log. It ends mid-oscillation: `host: widescreen: window 1895x1056 points, 1080 lines: 1784x1080` / `widescreen: 1792x1080 -> 1784x1080`, then `window 1895x1052 ... 1792x1080` / `widescreen: 1784x1080 -> 1792x1080`, then back to 1056 and 1784 -- a two-state loop. `ra2_host_widescreen_target` decides from the window's aspect, and every mode change nudges the window's height by four points, which turns the aspect just enough to move the target by one 8-pixel quantum and back. Reproduced here by forcing the window to the crash log's 1895x1056: the check ran **35,596 times in a few seconds** with a target of 1784x1080 against a current 1792x1080, an 8-pixel miss. The rate is the damage: the game rebuilds its surfaces for each change it accepts, so with the shell's idle step calling this thousands of times a second the corruption accumulates exactly as the user described, and the crash came once more work (the Network screen) was asked of an already churning renderer. Recorded honestly: the loop is proven, and it is a real fault on its own, but **the crash itself was not reproduced** -- I did not watch the process die, and no dump exists to confirm the abort came from here rather than from the Network code. The fix is a hysteresis: a target within 16 points of the current mode is the same mode and no change is asked for. No real resize is that small (dragging a window moves the aspect by whole percent, hundreds of pixels here), and the width quantum `widescreen_mode` rounds to is 8, so the band covers the jitter and nothing else. Verified after the fix on the same forced 1895x1056 window: **0 mode changes out of the same 35,596 decisions**, and the process stayed alive. A diagnostic was added and kept: `RA2_NATIVE_WS_LOG=1` prints each decision (window size, aspect, target, current mode, how long the window had settled), which is what showed the count. `ctest`: `ra2-native-resolution` (which picks modes hundreds of pixels apart, unaffected by the 16-point band), `ra2-main-zoom-menu`, `ra2-main-zoom-menu-ui`, `ra2-native-original-layouts` and `repo-hygiene` -- 5 of 5 passed. A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds twenty-two entries against the 100-entry limit.

#### Next Steps:

The user should change video settings repeatedly and open Network to confirm neither recurs. If a crash does recur, the next step is a real backtrace: this machine writes no core for it (apport is configured but did not capture), so the run would need `ulimit -c unlimited` with a pipe core_pattern, or a gdb-attached session, before the next attempt -- guessing further without one would repeat the mistake this entry records.

#### Files Modified:

- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: N/A

## 23 COMMIT Unreleased 2026-12-08T15:45:00-07:00

#### Coming From:

Unreleased 35b117b

#### Purpose:

Record a decision rather than a change: the user's report of the Options dialog coming apart after a resolution change is **not being fixed now**, and the harness is not being changed to reach it.

#### Outcome:

The report: after picking a resolution the Options dialog showed with strips of the column art down its left side (screenshot 2026-12-08 15:20). This cycle **did not reproduce it**. One hypothesis was tested and disproved by measurement: that the menu picture rectangle was sized from the render-scaled screen rather than the nominal one. The change was made, a window dump taken, and the menu measured at 584x416 where it should be about 1096x822 -- the premise was wrong, so the change was reverted and nothing was committed (the tree stayed at `35b117b` throughout). The dumps that were taken at 1224x768, with Zoom gestures on and off, in a 1895x1052 window and in a matching one, all render the main menu correctly as the right-hand button column on black, which is what RA2's menu is above 640x480 with Menu fill off; they were read as corruption at first and are not. **A separate coverage gap was found and is deliberately left open at the user's direction:** scripted clicks in `--input-script` runs are not converted from window to game coordinates (a click at 1389,589 was hit tested as game 1389,589 and landed on the dialog instead of the button at 1384..1540, 777..819; `RA2_NATIVE_MSG_LOG` shows it). At scale 1 the conversion is the identity, which is why `ra2-native-resolution` passes, so no automated check exercises the menus when the window's size differs from the game screen -- the exact combination the user's report needs. The user's decision, recorded so it is not rediscovered as new: window resizing under SDL on Linux is a mess, they would lock the window sizes if it were theirs to choose, and both the corruption and the harness stay as they are for now. Nothing was changed in this entry but this log.

#### Next Steps:

When this is picked up, the cheapest route is the user reproducing it live with the run's log open (Options, resolution change to 1224x768), because the unlock above is what blocks an unattended reproduction. If the harness is ever changed, converting scripted click coordinates the way SDL mouse events are converted in `convert_event` is the fix, and the new check should use a window whose size differs from the game screen.

#### Files Modified:

- .ai/core-log.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

## 24 COMMIT Unreleased 2026-12-08T16:05:00-07:00

#### Coming From:

Unreleased 404a63b

#### Purpose:

Record the Enhancements rows the user has now played and qualified, so the rows earlier entries list as unverified on Linux are accurate.

#### Outcome:

Seven of the eleven rows are qualified by the user in play on Linux, all with this session's fixes in: Fullscreen (which is now also the one that persists across a restart, entries 19 and 22's crash work aside), Vertical sync (the present cap of entry 16 and the adaptive-vsync experiment that was discarded there), Game interface size, Map zoom, Scale movies, Menu fill, and Trackpad and wheel zoom. **Four rows remain unverified**, and this entry is the list to work from: Picture scaling (`scaling`: sharp, nearest, smooth -- the texture scale mode set in `ra2_host_set_picture_scaling`), Queue five with Shift (`queuefive`), Controls (`controls`: classic vs modern, the left-select/right-order/right-drag-scroll scheme), and HD vehicles (`hdvehicles`: off, 2x, 3x for vehicles, aircraft and voxel building parts). Visual Details, which is not an Enhancements row but the game's own option, was compared earlier by the user against the prism tanks and read as no visible difference; GAME-004 records why (the option is two-valued, 0 or "above 0", and halves particle trails rather than changing vehicle art), so that comparison stands as inconclusive-by-eye rather than failed. Nothing was changed in this entry but this log.

#### Next Steps:

The four remaining rows are what is left of the Enhancements page on Linux. Picture scaling and HD vehicles are picture comparisons and can be checked against dumps; Queue five and Controls are behaviour and want a game.

#### Files Modified:

- .ai/core-log.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: PASS

## 25 COMMIT Unreleased 2026-12-08T16:25:00-07:00

#### Coming From:

Unreleased 66ff193

#### Purpose:

Verify the last two Enhancements rows, Picture scaling and HD vehicles, which the user cannot judge by eye and asked this agent to check.

#### Outcome:

**Picture scaling: verified, all three modes.** Three runs of the same frame at 800x600 in a 1224x768 window (scale 1.28), one per mode, dumped through `RA2_NATIVE_WINDOW_DUMP`. `sharp` maps to `SDL_SCALEMODE_PIXELART`, `nearest` to `SDL_SCALEMODE_NEAREST` and `smooth` to `SDL_SCALEMODE_LINEAR` (`ra2_host_set_picture_scaling`, platform/sdl/host.cpp). The three dumps are measurably different, in the order the descriptions promise: distinct colours over a 235,008-pixel sample were **nearest 459, sharp 9537, smooth 13256**, and 15.1% of smooth's pixels carry a colour nearest never produces at all (linear blending) against 11.2% for sharp (pixel art's own algorithm). Read by eye on a crop of "Movies & Credits" and "Options", nearest is blocky with hard pixel edges, smooth is soft and anti-aliased, and sharp sits between them with the letterforms better preserved -- three visibly distinct results, not a setting that quietly does nothing. **HD vehicles: the feature works; the test that judges its timing fails on Linux for a reason that is the test's, not the port's.** `ra2-main-hd-vehicles-3x` and `ra2-main-hd-air-base` passed. `ra2-main-hd-vehicles` failed, and the numbers it printed are the verdict: every count shows `mismatched 0` (no 2x pixel group disagrees with the 1x pixel it stands for) and the units at 2x in all five counts (renders 2200 through 10890, shown 7118 through 7347). The only failure is the time budget -- 9.52 ms a picture against a limit of 4 -- and that budget is Mac-only by the test's own description: tests/hd_vehicles.py's docstring says "the 2x work stays under 4 ms a picture in the median count, **checked only on a quiet Mac**", the file records that the check "failed at 4.68 ms at load 3 beside other lanes, owner ruling 2026-11-15", and yet the code gates it on `load < 1.0` alone with **no platform test at all** (zero occurrences of `sys.platform` or `platform.system` in the file). This machine was quiet (load 0.85, 28 CPUs), so it enforced a Mac-tuned budget on Linux and the run failed for it. Nothing about the HD vehicles themselves is wrong. Recorded honestly and **not acted on**: this agent did not change the test, because widening a threshold until it passes is how a real performance gap gets buried, and the honest state is that 9.52 ms on this machine against 4 ms on the Mac is either a genuine Linux difference worth measuring properly or a budget that never applied here -- that is a decision, not a rounding error. Nothing was changed in this entry but this log.

#### Next Steps:

Picture scaling and HD vehicles are the last two rows, so all eleven Enhancements rows now have a verdict on Linux. Two things to settle when convenient: whether `hd_vehicles.py`'s time budget should gain the platform gate its docstring describes (the functional checks already pass), and whether 9.52 ms a picture on this machine is a Linux performance gap somebody should look at.

#### Files Modified:

- .ai/core-log.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

## 26 COMMIT Unreleased 2026-12-08T16:45:00-07:00

#### Coming From:

Unreleased 623bfec

#### Purpose:

Re-run the HD vehicles checks with the machine deliberately quiet, at the user's request, to see whether entry 25's timing failure was load.

#### Outcome:

**It was not load, and the answer is the opposite of the test's assumption.** With the machine quiet (load 0.14, 28 CPUs) the timings got **worse**, not better: `ra2-main-hd-vehicles-3x` measured 15.47, 15.77, 15.73, 16.08 and 15.81 ms a picture in one run and 15.57 in another, against a 9 ms budget, where the earlier run under load 0.85 had recorded lower numbers. The 2x test was stable rather than load-sensitive -- 9.52 ms at load 0.85 and 9.96, 9.81 ms at load ~1.0, all against a 4 ms budget -- so the two tests differ by their work, not by the machine's load. The cause is the **CPU governor**: this machine runs `powersave`, which idles the cores at **800 MHz against a 5,300-5,400 MHz maximum** (15% of peak). Sampled every two seconds through a `hd-vehicles-3x` run, the core sat at 800 MHz at eight of eleven samples and reached only about 2.65 GHz at its highest, so the single-threaded pixel work the HD path does is measured through a clock that is wandering by a factor of three. That is why a quiet machine measured slower: quiet is precisely the condition that keeps the governor at its floor. The test's own gate is therefore backwards for this measurement -- tests/hd_vehicles.py treats `load < 1.0` as the condition under which the time is *trustworthy*, and on a powersave governor it is the condition under which it is least trustworthy. **The feature itself remains correct in every run**: `mismatched 0` in all counts of all three tests, and the units shown at 2x or 3x in every count (hd-vehicles-3x reported `3x fill` 1198226 through 1997993, so 3x really ran). Recorded honestly: **this machine cannot settle the timing question.** Only the `performance` and `powersave` governors are offered, `scaling_governor` is not writable by uid 1000, and sudo is blocked by the no-new-privs flag, so the frequency cannot be pinned for a clean measurement. An extrapolation, explicitly not a measurement: 15.8 ms at 800 MHz and 9.5 ms at 2.65 GHz both scale to roughly 2-5 ms at the 5.4 GHz maximum, which would be inside the 4 ms budget -- so the port may well be fast enough and the budget may be fine, with this machine's clock policy as the only obstacle to saying so. **Nothing was changed**: not the test, not a governor, not a threshold. Nothing was changed in this entry but this log.

#### Next Steps:

Two clean ways forward, both needing the user. (1) Run these three checks with `cpufrequtils`/`power-profiles-daemon` set to `performance` -- the user's sudo, one command -- and report the numbers; if they land under 4 ms and 9 ms the matter is closed. (2) Otherwise give `hd_vehicles.py` the platform gate its docstring already describes ("checked only on a quiet Mac", with zero `sys.platform` checks in the file), so Linux reports the time instead of gating on it. Either is a decision for the user; guessing from a governor-limited machine is what this entry exists to prevent.

#### Files Modified:

- .ai/core-log.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

## 27 COMMIT Unreleased 2026-12-08T17:05:00-07:00

#### Coming From:

Unreleased efb0bad

#### Purpose:

Settle the HD vehicles timing question from entry 26 by measuring with the CPU governor out of the way, the user having set it to `performance`.

#### Outcome:

**All three HD vehicles checks pass, and the port was never slow -- entry 26's suspect was right and its numbers were the governor's.** With the user's `powerprofilesctl set performance` in place (Ubuntu 26.04, `intel_pstate`, EPP `performance`, cores reading 5.07-5.30 GHz against the previous 800 MHz floor):

| check | before (800 MHz) | after (5.3 GHz) | budget |
| --- | --- | --- | --- |
| `ra2-main-hd-vehicles` | 9.52 ms | **2.70-2.84 ms** | 4 ms |
| `ra2-main-hd-vehicles-3x` | 15.47-16.08 ms | **5.23-5.50 ms** | 9 ms |
| `ra2-main-hd-air-base` | -- | **2.92-3.44 ms** | 4 ms |

All three passed (44.82 s, 44.88 s, 131.32 s). The speedups, 3.5x and 3x, match the clock ratio, which is what single-threaded pixel work should do and confirms the timing was measuring the CPU's frequency and nothing about the port. Two details worth keeping: `scaling_governor` still reads `powersave` with the profile at `performance`, which is normal for `intel_pstate` -- the profile moves EPP (`balance_performance` to `performance`) rather than switching governor names, so a check that only reads `scaling_governor` would wrongly conclude the profile had not taken; and the numbers were read from the tests' own logs (`build/linux/tests/main-hd-*.log`), because ctest prints the counts only on failure, which is why the first attempts to capture them looked empty. With entries 25 and 26 this closes HD vehicles: functionally correct (`mismatched 0` and the units at 2x/3x in every count of every run) and inside its time budget on hardware that is allowed to run at speed. `hd_vehicles.py`'s missing platform gate is therefore **not** blocking anything on this machine and is left alone, as the user asked. Nothing was changed in this entry but this log.

#### Next Steps:

The user should set the profile back with `powerprofilesctl set balanced` -- `performance` pins the clocks high, which is loud and wasteful to leave on. All eleven Enhancements rows now have a verdict on Linux.

#### Files Modified:

- .ai/core-log.md

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

## 28 COMMIT Unreleased 2026-12-08T17:20:00-07:00

#### Coming From:

Unreleased f314d3f

#### Purpose:

Fix the crash on entering fullscreen and on changing resolution (user: "when i enter fullscreen it crashes. when i change resolution, it crashes").

#### Outcome:

**A real backtrace replaced three wrong guesses, and the fourth was right.** This machine writes no core (`core_pattern` is apport, which did not capture it) and `ulimit -Hc` is 0, so the game was run under `gdb -q -batch` instead, which holds the process at the signal. The crash is **SIGSEGV inside libSDL3, at a fixed address**, reached from `SDL_UpdateTexture` called by `present_now`, from `pump_events` (backtrace: `present_now` -> `pump_events` -> `PeekMessageA` -> `Windows_Message_Handler` -> `Main_Menu`). Three hypotheses were tested and disproved before the cause was found, and the record of them is worth keeping: (1) a stale texture after SDL's device reset -- SDL's `SDL_EVENT_RENDER_TARGETS_RESET`/`SDL_EVENT_RENDER_DEVICE_RESET` were not handled at all and that gap is now closed, but the log showed **no reset event ever arrived**, and the crash persisted; (2) nothing recreated the texture after the mode change -- dropping the textures on the fullscreen event made a new one (`3416x2128: made` appears after `host: fullscreen`) and it **still crashed**; (3) the GPU driver -- `SDL_RENDER_DRIVER=software` crashed identically, so it was never the GPU. What isolated the real cause was an A/B: with Zoom gestures **off** (render scale 1, a 1944x1080 picture) entering fullscreen survived; with them **on** (scale 2, a 3416x2128 picture) it segfaulted every time. **The cause is a dangling source pointer, not a texture.** `struct Deferred` holds a presented surface's pixels *by pointer* (`const void *pixels`), queued from the game's blit and made later at the next event pump; a mode change frees the surface those pixels belonged to, so the next `SDL_UpdateTexture` memcpys from freed memory. At scale 1 the picture is about 4 MB and the overread stayed inside a mapped heap page, which is why the bug never showed before; at scale 2 it is 14.5 MB and walks off the end into an unmapped page, which is the SIGSEGV at the fixed address. The fix has two parts: `ra2_sdl_host_mode_changed()` (platform/sdl/host.cpp, called from `display_mode_changed` in port/src/user32.cpp through a weak symbol) drops a pending present and both textures so the next blit -- whose pixels belong to the new surface -- is the one presented; and the SDL reset events are handled by dropping the textures, which is what SDL asks for and closes a latent bug of its own even though it was not this one. Verified after the fix on the exact path that crashed: `host: fullscreen` -> `widescreen: 1792x1080 -> 1768x1080` -> `picture texture 3368x2128 for pitch 6736: made`, process alive, **crash 0**. Recorded honestly: `ra2-native-resolution` was started and **killed at the user's request** before it finished, so the resolution-change path is verified by this manual reproduction and not by that check; `ra2-native-original-layouts` passed (36.56 s) before the kill. A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds twenty-eight entries against the 100-entry limit.

#### Next Steps:

The user should enter and leave fullscreen and change resolution by hand to confirm both. The three disproved hypotheses are recorded so they are not re-tried. If the resolution test is ever wanted, it takes about five minutes and was not run here.

#### Files Modified:

- platform/sdl/host.cpp
- port/src/user32.cpp

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

## 29 COMMIT Unreleased 2026-12-08T17:25:00-07:00

#### Coming From:

Unreleased 94678ad

#### Purpose:

Record a known bug rather than fix it, at the user's direction: with Trackpad and wheel zoom on, the menus lay out wrongly, and the user does not want it pursued ("its so weird... log it as a known bug. I really dont want to dive into fixing it").

#### Outcome:

**The bug.** With the Trackpad and wheel zoom enhancement **on** (render scale 2), the shell's menus -- the Options page and the resolution-change dialogs -- appear at the wrong size and place: cut off at the right with black to their left, or, when the picture rectangle is corrected to the nominal size instead, at about half size and centred. With that enhancement **off** everything is correct. The user's workaround, applied: `enh_zoomgestures=off` in the settings file, after which the menus are readable and the game is stable. The map's wheel/pinch zoom below 1x is what that costs. **Measured, not guessed.** `RA2_NATIVE_LAYOUT_LOG=1` (a temporary print in `update_layout_scaled`, since removed) at 1280x720 in a 1280x720 window reported `pic 2392x1408 nominal 1280x720 usable 1280x720 scale 1.0000 r 2`. The picture rectangle was then built from `pic_w`/`pic_h` -- the render-scaled screen -- instead of `nominal_w`/`nominal_h`: 2392x1408 centred on a 1280x720 window, so the window showed only the middle slice of it at 1:1. Pixel bounds on a window dump confirmed it: content spanned x 0..1039 of 1280. Changing that one expression to `nominal_w`/`nominal_h` was tried and **is not the answer**: the dialog then measured 427x307, and `800 / 2392 * 1280 = 428` explains exactly that number -- the menu is an 800-game-pixel object inside a 2392-wide screen, so fitting the whole screen into the window halves the menu. **Why neither mapping can work.** At render scale 2 the game lays the shell's menu out at 1x (800 game pixels wide) inside a screen that is 2x in its map column (2392 wide), so the menu occupies only 33% of the texture, in a region the host has no way to identify from `update_layout_scaled` alone. A correct fix has to know which parts of the screen are render-scaled and which are not -- the render-scale architecture in `ra2/glue/zoom_native.inc` and `update_layout_scaled` -- and that code is **inherited, not written here**: `update_layout_scaled` is byte-for-byte identical to `origin/main`'s (8138 bytes both) and `zoom_native.inc` exists upstream. Three attempts at this were made this session and all were wrong or incomplete: the widescreen aspect clamp (which fixed a different trigger, portrait windows), the `pic_w` -> `nominal` change (measured to be wrong, reverted), and the fullscreen crash fix (a real bug, but a different one). Recorded so the next attempt does not repeat them. A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds twenty-nine entries against the 100-entry limit.

#### Next Steps:

Whoever takes this needs the render-scale layout, not the window sizing. The log switch is a one-line print at the top of `update_layout_scaled`'s non-play branch (`platform/sdl/host.cpp`, the `double scale = SDL_min(...)` line) printing `pic_w`, `pic_h`, `nominal_w`, `nominal_h`, `usable.w`, `usable.h`, `scale` and `r`; those six numbers settle any hypothesis in one run. The user has declined to pursue it and set the enhancement off.

#### Files Modified:

- .ai/core-log.md
- .ai/core-reference.md

## 30 COMMIT Unreleased 2026-12-08T17:40:00-07:00

#### Coming From:

Unreleased 7ade1b8

#### Purpose:

Log a real gap found while answering a user's question about double-clicking a GI (user: "just log it", not fix it).

#### Outcome:

**The port never sends a double click, so the Load dialog's "double-click a save to load it" cannot work.** `press_button` (platform/sdl/host.cpp) posts `0x0201` (WM_LBUTTONDOWN) on every press and `0x0203` (WM_LBUTTONDBLCLK) appears nowhere in that file -- 0 occurrences. The receive side exists: `listbox_proc` and the other controls already handle `0x0203`, and `LBN_DBLCLK` is delivered from it. The game uses it in two places that matter: `loaddlg.cpp` (a double click on the saved-games list sets `State = 0x40F`, which the dialog then treats like its OK button and loads the selected save) and the lobby and mission lists, which behave the same way. With no `0x0203`, double-clicking a save does nothing and the player must select the row and press Load. **Not fixed, at the user's direction.** The fix is small and was described to him: track the previous press's time and point in `press_button`, and post `0x0203` instead of a second `0x0201` when the two land within the system double-click time (`GetDoubleClickTime`, or SDL's equivalent) and within a few pixels. Recorded honestly: the map's own behaviour does **not** depend on this, which is why the gap went unnoticed. The game fakes a real double click into two clicks itself (`keyboard.cpp`: `WM_LBUTTONDBLCLK` puts a press and a release), so a map click behaves the same whether the host sends `0x0203` or two `0x0201`s. Related findings from the same conversation, worth having written down because the user asked whether his memory was right: **deploy-on-second-click is the original game's**, not a port bug -- `techno.cpp` returns `ACTION_SELF` when the clicked object is the only current selection and is the player's, `display.cpp` turns that into the deploy cursor, and `foot.cpp` executes `MISSION_UNLOAD`; and **select-all-of-type is the `TypeSelect` key, T** (`Keyboard.ini` has `TypeSelect=84`, 84 being 'T'), held then clicked, not a double click. A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds thirty entries against the 100-entry limit.

#### Next Steps:

The double-click fix is waiting if the user wants it: `press_button` in `platform/sdl/host.cpp`, plus a check that the Load and lobby lists behave once it is sent.

#### Files Modified:

- .ai/core-log.md
- .ai/core-reference.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

## 31 COMMIT Unreleased 2026-12-08T18:45:00-07:00

#### Coming From:

Unreleased 389e3a0

#### Purpose:

Get Yuri's Revenge building on Linux: extract the game data, patch it to 1.001, take wormeyman's YR cmake Linux branches, and find out how far the build gets.

#### Outcome:

**Three of five steps done; the build is blocked on a known dialect problem and the game files are the wrong pressing.** Game data: `Downloads/RA2/Yuris Revenge.iso` extracted to `/home/vash/Games/YurisRevenge` (286 MB, 22 files, `gamemd.exe`, `ra2md.mix` 196 MB, `langmd.mix` 81 MB). Game1-Game6 turned out to be volumes of one cabinet archive, extracted together after a first attempt yielded only 19 files. The official 1.001 patch (`YURI-1001-ENGLISH.EXE`, 2,499,822 bytes, SHA-256 49acccbe..., from cncnz.com's download page) applied under Wine in a fresh prefix `/home/vash/.wine-yr`: it wants `HKLM\SOFTWARE\Westwood\Yuri's Revenge` -> `InstallPath` (the same shape as RA2's documented 1.006 case, GAME-003), written to both the plain and `Wow6432Node` paths; `gamemd.exe` went 4,808,976 -> **4,813,072 bytes** and its section table then matched the accepted 1.001 build **exactly** (all four sections' va/vsize/raw/rawsize). **But the build is not accepted:** `.rdata`, `.data` and `.rsrc` hash to the accepted values and `.text` does not, and neither the retail bytes (`74 07`) nor the documented no-CD variant (`90 90`) at `0x52F949` reproduces the accepted `.text` hash when substituted. So this 1.001 is a *different compilation* of the same version, not a patch artefact. A second image the user supplied (`Desktop/Command & Conquer - Red Alert 2 - Yuri's Revenge (USA, Europe).7z`, a MODE1/2352 raw bin) converted to an ISO by dropping each sector's 16-byte header came out at 710,268,928 bytes with SHA-256 `4091d777...` -- **byte-identical to the ISO already extracted**, so it offered nothing new. **Build progress:** wormeyman's two commits were taken (`0081118`, `389e3a0`; one conflict in `yr/sdk/yr_prelude.h`, a pure addition on his side, resolved by taking his block, authorship preserved). Configure then failed on `ra2_windows_coff_sources is not defined` -- his YR cmake calls it unconditionally while this tree's Red Alert 2 cmake calls it only under `if(WIN32)`, which is why RA2 never needed it on Linux. Adding *that one function* to `CMakeLists.txt` (24 lines, no `cmake/linux.cmake`, whose other contents this tree does not want: it force-includes a `linux_char_traits.hpp` that `port/src/storage.cpp` replaces with its own `wchar_traits`) took the configure from failing to **succeeding**: 435 YR units generated, `Configuring done`. **The build then stopped at 580 errors**, all one family: `unknown type name '__extern_always_inline'` from glibc's `<string.h>` -- core-reference **TOOL-004** exactly, where `-fms-compatibility` hides `__GNUC__` so glibc never picks an extern-inline model. The Red Alert 2 units are immune because `platform/linux/dialect_linux.hpp` defines `__GNUC_GNU_INLINE__`; YR's units take `yr/sdk/yr_prelude.h` instead, which never got that define. **A fix was tried and disproved:** adding `__GNUC_GNU_INLINE__` to that prelude changed the error count by **zero** (580 before, 580 after, measured both ways with the change stashed and restored), so it was **reverted rather than committed** -- the prelude is force-included and the generated mingw headers arrive by `-isystem`, so the define presumably lands after glibc's `sys/cdefs.h` has already decided. The likelier route is `-D__GNUC_GNU_INLINE__=1` on `yr_units_objs`' command line. Not attempted: the next error family (`typedef redefinition '_Mbstatet'`, `conflicting types '_rotl64'`) is presumably queued behind this one. A core-syntax audit was performed: `.ai/core.md` is unchanged, this entry follows the canonical template and ordering, and the log holds thirty-one entries against the 100-entry limit.

#### Next Steps:

Two independent blockers. (1) **Build:** put `__GNUC_GNU_INLINE__=1` in `yr_units_objs`' compile definitions (`yr/yr.cmake`, beside the existing `__GNUC__=4 __GNUC_MINOR__=2`) and see whether the 580 errors fall; expect the `_Mbstatet`/`_rotl64` family next. (2) **Game files:** the `.text` check needs a different 1.001 `gamemd.exe` pressing, or a decision to relax the check for YR as it already is for RA2 (whose accepted list carries no `.text` hash at all). wormeyman has a working YR setup and his `gamemd.exe` would settle which build the port wants in one hash -- worth asking him directly.

#### Files Modified:

- CMakeLists.txt
- .ai/core-reference.md

## 32 COMMIT Unreleased 2026-12-08T19:20:00-07:00

#### Coming From:

Unreleased b24fddb

#### Purpose:

Get Yuri's Revenge to boot natively on Linux with the disc pressings actually in circulation.

#### Outcome:

**YR reaches its main menu on Linux, with no unrecovered trap, and the menu renders ("Main Menu", the six buttons, "Version 1.001").** Two separate problems had to fall. **(1) The build**: picking up from entry 31, `__GNUC_GNU_INLINE__=1` moved from `yr/sdk/yr_prelude.h` (where it was measured to do nothing) to `yr_units_objs`' compile definitions, which cleared all 580 `__extern_always_inline` errors -- command line precedes every include, the prelude did not. Four more followed in sequence: `--lp64-host` was never passed to `yr_sdk.py`, so the LP64 rewrites in `POST_LP64` (mbstate_t, `_rotl64`/`_rotr64`) were never applied; the `__INTRINSIC_DEFINED__*64` guards from `platform/linux/dialect_linux.hpp` had no YR equivalent; `yr/glue/yr_host_glue.cpp` included `<mach-o/getsect.h>` on any non-MinGW build and had no ELF branch for the deferred initialisers (added, reading `__start_ra2_initarr`/`__stop_ra2_initarr`, the same section `defer_initializers.py`'s `defer_elf` renames); and `yr_aliases.py`/`yr_data.py` rejected `--target linux`, `yr_aliases.py` also needing the Mach-O spelling of `yr/data/name_aliases.tsv` reduced by one underscore to match ELF. The link then passed `LINKER:@alias_list.txt` where ELF needs `--defsym` lines -- `alias_defs.rsp` was never generated for YR, so the linker read the alias *list* as a response file and tried to open symbol names as paths; and `elf_system_exports` did not include the dynamic loader, so `__tls_get_addr` looked unrecovered and the generated closure's trap shadowed the real one. Both fixed; `ra2/ra2.cmake` already did the response-file spelling, which is why Red Alert 2 never hit it. **(2) The data**: with the build fixed the game trapped in `Layout_Interface_Art` on a null `Surface*`. `Load_Interface_Shapes` was running and requesting every art file (`MNSCRNL.SHP` et al.) and getting `nullptr` back for each. A full extraction of the install cabinet (114 files, 280 MB) proved the install was **complete** -- only `RA2MD/` and `Update.ico` were absent -- so nothing was missing from disk. The real cause was the mix *bootstrap*: `Init_Bootstrap_Mixfiles` wants `RA2MD.MIX` **and `RA2.MIX`** (YR is an expansion of RA2 and its data was split across `ra2md.mix` + `ra2.mix`), and `Init_Secondary_Mixfiles` then wants `CONQMD.MIX`/`CONQUER.MIX`/`CAMEOMD.MIX`/`CAMEO.MIX`, which resolve *inside* those. Copying `ra2.mix` in was not enough on its own. **The layout that works is the one YR was installed into in 2001: both games in one directory** -- Red Alert 2's files and YR's together (`/home/vash/Games/.yrcombined`, hardlinked, 139 files). From there `Layout_Interface_Art` gets real surfaces and the menu draws. **(3) Two missing functions** then trapped before the menu was stable: `NukeFlash::IsFadingIn` and `ChronoScreenEffect::Active`, both declared in ra2-decomp and never defined. Both were read out of `gamemd.exe` rather than guessed from the RA2 twin -- `0x0053A110` is `mov ecx,[0x00A9FABC]; cmp ecx,1; sete al` (i.e. `NukeFlash::Status == 1`) and `0x0053BAD0` is `mov eax,[0x00A9FAB0]; test eax,eax; setne al` (i.e. the chrono state != 0) -- so they are exact, and both went in `yr/glue/yr_twins.cpp`, whose stated job is replacing traps reached on the way to the menu. After them a 50 s `RA2_NATIVE_TRAP_CONTINUE` run reports **no** "unrecovered" line at all and quits cleanly. `PsyDom::PrintMessage` remains a trap but is only reached when a dominator fires. **Validation changed:** `kYrSections`'s `.text` hash is now `nullptr`, as `kTargetSections` has always been for Red Alert 2. The official 1.001 patch turned out to be a **full rebuild** -- retail 1.000 and patched 1.001 share not one 4 KiB block of `.text`, and 3,778,500 of 4,059,136 bytes differ -- so the pinned `9468a34a...` was one compilation that no pressing in circulation carries. Three Internet Archive images (two `(USA, Europe)` 7z releases and the `.bin`/`.cue` pair) all converted to the **same** ISO (SHA-256 `4091d777...`, 710,268,928 bytes) and the same retail `gamemd.exe` (`3c27d0a3...`, 4,808,976 bytes); patching it gives `.text 8b77a8f8...` with `.rdata`/`.data`/`.rsrc` matching the accepted set exactly. The port never reads `.text` -- executable sections return `nullptr` from the address map -- so the hash was pinning something unused. A Wine run of the GUI 1.001 patcher against the install was **aborted by the user** before completing; the install was verified undamaged afterwards (same 26 files, `gamemd.exe` unchanged).

#### Next Steps:

Play it. The combined layout is the requirement and is not yet documented for players (`docs/PLAYING.md` should say YR needs the RA2 data in the same folder). `PsyDom::PrintMessage` is the next trap when a psychic dominator fires; `ChronoScreenEffect::Start`/`Update` and `PsyDom::Start`/`Update`/`Fire` are unrecovered by the same test and will need the same binary-read treatment. The 16-bit-era `stash@{0}`/`stash@{1}` remain in the repo and were not touched.

#### Files Modified:

- CMakeLists.txt
- port/include/ra2port/game_builds.hpp
- tools/link_closure.py
- yr/glue/yr_host_glue.cpp
- yr/glue/yr_twins.cpp
- yr/sdk/yr_prelude.h
- yr/tools/yr_aliases.py
- yr/tools/yr_data.py
- yr/yr.cmake
- .ai/core-reference.md

## 33 COMMIT Unreleased 2026-12-08T19:25:00-07:00

#### Coming From:

Unreleased d9c3500

#### Purpose:

Fix the crash on opening Yuri's Revenge's Options screen.

#### Outcome:

**Options opens and renders** (`/tmp/yropt2/d.png.2.bmp`: Display Options, Game Options, UI Options, Audio Options, Music 4 / Sound 7 / Voice 7, the Keyboard/Network/Enhancements column), with no trap and no fault. The crash was `OwnerDraw::WideToCharString` reached from `ownrdraw.cpp` when the dialog draws its text -- declared in ra2-decomp in a local `namespace OwnerDraw` in three files (ownrdraw.cpp, sendfile.cpp, wstring.cpp) and never defined, so the link closure's trap fired. Written from the YR binary at `0x00735090` (42 bytes) rather than from a twin, so it is exact including its quirk: `count` is an **initial** guard, not a limit -- a positive count is decremented but never tested again, `-1` means unbounded, and the loop ends only on the source's terminating NUL. Non-ASCII wchars lose their high byte (the game's code pages are single-byte), as in the original. Callers all ignore the return value, which the binary leaves undefined in eax; ours returns `dest` rather than inventing behaviour. Added to `yr/glue/yr_twins.cpp`. **Sound:** the earlier report of no audio was the assistant's own doing -- the launch command carried `-noaudio` -- and with it dropped the menu music plays. **Method note:** two verification attempts were killed by the assistant's own `timeout` wrapper and looked to the user like game crashes; the game launches for play are now detached (`setsid`, `PPID 1`, own session, no timeout wrapper) so nothing of the assistant's can reap them. The Options click was found by screenshot (the first attempt landed on Movies & Credits -- an 800x600 window, not the 1024x768 the harness assumed) and then confirmed.

#### Next Steps:

Play it. `PsyDom::PrintMessage` and `ChronoScreenEffect::Start`/`Update`, `PsyDom::Start`/`Update`/`Fire` remain unrecovered and will trap when a psychic dominator fires or a time warp runs; each should be read out of `gamemd.exe` the same way. `docs/PLAYING.md` still does not say that YR needs Red Alert 2's data in the same folder.

#### Files Modified:

- yr/glue/yr_twins.cpp
- .ai/core-reference.md

## 34 COMMIT Unreleased 2026-12-08T19:35:00-07:00

#### Coming From:

Unreleased 62ba72a

#### Purpose:

Fix the crash when a YR campaign mission loads.

#### Outcome:

**The campaign selection screen works and a mission now starts**, where it previously trapped and aborted. Two traps, both on the load path. **(1) `INIClass::GetTechnoType`** (YR 0x00476EB0, 186 bytes) -- declared in ini.h, used by `vanimtype.cpp` for a voxel anim's ShareSource, defined in neither ra2-decomp nor ra2-rebuild. Read from the binary: it reads one string entry (default `"<none>"` at 0x817474), then resolves it against four type vectors in this order -- `InfantryTypes` (0x00A8E348+4), `UnitTypes` (0x00A83CE0+4), `AircraftTypes` (0x00A8B218+4), `BuildingTypes` (0x00A83C68+4), each with its count just past the pointer -- returning the first match or null. Implemented with the decomp's own `INIClass::Get_String` and `AbstractTypeClass::operator==(char const *)`, which is exactly that comparison and is defined (abstype.cpp:88). The type classes are only forward-declared in globals.h, so infatype.h/unittype.h/airctype.h/builtype.h have to be included for the upcast to `TechnoTypeClass *` to compile. **(2) `HouseClass::IonSensitivesShouldBeOffline`** (YR 0x0053A130) -- three bytes, `xor al,al; ret`, i.e. always false, which is exactly what the RA2 twin returns (ra2-rebuild/src/ion.cpp, "RA2: always false (0x51FC80)"). Both in `yr/glue/yr_twins.cpp`. After them a `TRAP_CONTINUE` run of the whole path (Single Player -> New Campaign -> Allied) survives the full 60 s instead of aborting, and the log shows the mission's own 640x480 mode being set -- the mission begins. **The next gap is core and is not fixed:** `DisplayClass::ProcessClickCoords` (YR 0x00692300, **776 bytes**) -- the in-game pointer-to-cell converter -- is undefined and traps on the first in-game frame, 596 times in that run. It converts a Point2D to Cell/Coord/ObjectClass, i.e. every click and mouse position in play. Not attempted: 776 bytes of coordinate and hit-test logic is not something to write from a quick read, and a subtly wrong version would corrupt every click rather than fail loudly. **Also recorded:** a scripted click was used to reach these screens (the input-script facility at 800x600 coordinates: Single Player 719,239; New Campaign 719,222; Allied icon 318,115), so none of this needed the user to drive a crash.

#### Next Steps:

`DisplayClass::ProcessClickCoords` is the single blocker to playing a mission. It needs a careful read of the 776 bytes at 0x00692300 (or the RA2 twin at its own address) with the Cell/Coord layout in mind, then a verified click test. Everything before it works: menu, Options, campaign picker, mission load.

#### Files Modified:

- yr/glue/yr_twins.cpp
- .ai/core-reference.md

## 35 COMMIT Unreleased 2026-12-08T19:50:00-07:00

#### Coming From:

Unreleased d42bb0d

#### Purpose:

Fix the trap that stopped Yuri's Revenge gameplay: `DisplayClass::ProcessClickCoords`.

#### Outcome:

**YR is playable -- units select and move.** The function was never missing; it was **bound under a different name in the two trees**. `ScrollClass::Resolve_Point(Point2D const&, Cell&, Coord&, ObjectClass*&, bool&, bool&)` is defined (scroll.cpp:98) and already linked in our build, and it is the same function: `yr_aliases.py`'s address-name pass maps `0x00692300` to it, exactly as the Red Alert 2 tree's `rebase` maps it to the same target. wormeyman's build produces that alias; ours did not, and the difference was **one line of convention**. His `yr_aliases.py` on Linux sets `PREFIX='_'` -- it reads ELF objects **in the Mach-O spelling**, as the Windows build reads COFF -- and its by-`functions.csv`-name pass is guarded on `if not sym.startswith('__Z')`. Our Linux branch had set `PREFIX=''` (ELF names bare, `_Z...`), so that guard skipped the **entire** pass: 21 aliases were silently never generated, `ProcessClickCoords` among them, and the closure's trap took its place. Fixed by adopting his convention -- `PREFIX, ELF = '_', True` on Linux, `demangle()` converting to the host spelling for `c++filt` and back -- while the *output file* is still written in bare spelling, because this tree's `tools/link_closure.py` reads ELF names bare. **Verified by parity:** our build now reports `yr_aliases: 344 address names bound (15 by functions.csv name)`, generates the alias, and its trap count is **148 -- the same number as his linux-native build**. Before: 174 traps, `ProcessClickCoords` among them, SIGABRT on the first in-game frame. After: the scripted path Single Player -> New Campaign -> Allied loads the mission with **zero** unrecovered symbols, and the user confirms units select and move. **Method note:** this was found by building his `wormeyman/linux-native` in a worktree (`/tmp/wm-main`) and comparing artefacts rather than reading source -- his build had 0 closure refs to `ProcessClickCoords` and ours had the trap; `diff` of the two `aliases.tsv` outputs then named `ScrollClass::Resolve_Point`, and the generator diff showed why. The earlier conclusion in entry 34 that this was ~2700 bytes needing reconstruction from `gamemd.exe` was **wrong** -- it was an alias regression in our own Linux branch. His `main` branch is arm64/Mac-only and fails to build for Linux (`RA2PORT_ALLOW_HOST`, `off64_t`); `linux-native` is main + 45 commits and is the Linux tree.

#### Next Steps:

Nothing blocking play. Worth running the rest of his YR suites against this build to find further gaps (`yr-native-controls`, `yr-native-skirmish-smoke`); the alignment with his trap count means we should be at parity with his Linux port. `docs/PLAYING.md` still does not say YR needs Red Alert 2's data in the same folder.

#### Files Modified:

- yr/tools/yr_aliases.py
- .ai/core-reference.md

## 36 COMMIT Unreleased 2026-12-08T20:10:00-07:00

#### Coming From:

Unreleased cea62c7

#### Purpose:

Fix the crash on deploying the MCV (a Yuri's Revenge skirmish).

#### Outcome:

**The MCV deploys; user-confirmed.** The cause was a **clang default**, not a missing function and not the HD-vehicles enhancement (which was tested and exonerated: `enh_hdvehicles=0` and `=2` both crashed identically, `exit=139`, zero traps). The recovered tree is full of functions declared `int` that never return a value -- `TechnoClass::VoiceDeploy`, `VoiceEnter`, `VoiceHarvest`, `VoiceCapture` -- because VC6 left `eax` as it was, and the Mac's clang keeps a fall-off-the-end path reachable **by default** (`-fno-strict-return` is the Apple default). **Upstream clang made strict-return the default**, so on the Linux build the code after such a call is treated as unreachable and the game jumps to null. `CMakeLists.txt` already had the fix, with a comment naming this exact symptom -- *"Yuri's Revenge's TechnoClass::VoiceDeploy at an MCV's deploy click"*, lane P19 -- but it sat inside `if(WIN32)`, because upstream hit it on mingw. The flag now applies to every target: `target_compile_options(ra2_dialect INTERFACE ...-fno-strict-return)` moved out of the `WIN32` block, so 453 compile lines carry it (was 0). **Evidence chain:** the fault is `rip=0` with a valid `UnitClass` object (`rbx`), a valid vtable (`vtable for UnitClass + 16`), and a **non-null** vtable slot at `0x700` (`0x555555b92ad0`) -- so nothing is missing; the compiler removed the return path. The first backtrace (`TechnoClass::Response_Select` under `Do_MISSION_DECONSTRUCTION`) was a **misattribution**: with no debug info gdb unwound through the vtable, and a return address at `0x555555b87230` resolves into `UnitTypeClass`'s vtable, not code. The reliable frame came from disassembling `Player_Assign_Mission` itself: `call *0x700(%rax)` after the `MISSION_MOVE`/`MISSION_ATTACK` compare, i.e. the virtual `VoiceDeploy`, matching `Player_Assign_Mission`'s source at techno.cpp:4022. Two hypotheses were raised and disproved before this one -- HD vehicles (both settings crash) and `Response_Select` (gdb artefact) -- and both are recorded as such.

#### Next Steps:

Play on. `-fno-strict-return` is now on every platform, so any other fall-off-the-end function in the tree is safe too; the flag's comment says why it is not Windows-only.

#### Files Modified:

- CMakeLists.txt
- .ai/core-reference.md

## 37 COMMIT Unreleased 2026-12-08T20:05:23-07:00

#### Coming From:

Unreleased 730b597

#### Purpose:

Bring README.md and `.ai/core-reference.md` up to date with Yuri's Revenge running on Linux.

#### Outcome:

README.md gained, in the Status table, an accurate Linux row: Red Alert 2's entry is unchanged in substance, and Yuri's Revenge is now recorded as building and running as its own binary (`yr-native`) through the main menu, the Options and Movies screens, the campaign picker, the start of a campaign mission, and a skirmish through an MCV deploy and unit orders, with the honest limits kept (no campaign play past a mission's opening, no YR saves, no LAN, the played checks still not run on Linux, and saves still not exchanged with the other platforms in either direction). The Linux build section gained the Yuri's Revenge recipe, which had existed only in the session that produced it: a second build folder with `-DRA2_NATIVE_YR=ON -DRA2_NATIVE_COMBINED=ON`, the targets `yr-native` and `yr-engine`, and the note that Ubuntu's clang packages are versioned and must be named the way `build.sh`'s `pick_cc` picks them. That recipe was **verified before commit**: run verbatim it first failed (`clang` is not in PATH on this machine, only `clang-21`), was corrected to the versioned names, and then configured cleanly from an empty folder (`Configuring done`, `435 YR units`, 9 with COFF labels) with both targets present in the generated build. The same section now states the data requirement that cost this session several hours: Yuri's Revenge is an expansion whose data is split between `ra2md.mix` and Red Alert 2's `ra2.mix`, `Init_Bootstrap_Mixfiles` wants `RA2.MIX` as well as `RA2MD.MIX`, and a YR-only folder fails twice over -- a silent null dereference in the screen layout while loading art, then, once `ra2.mix` is present, "Failed to initialize. Please reinstall." -- so both games go in one folder as the 2001 installer did. `.ai/core-reference.md` was revised in place under its own "a record holds what is true now" rule rather than appended to: GAME-006 now says the YR check carries no `.text` hash and explains why the accepted `.text` named a compilation no pressing carries (retail 1.000 and patched 1.001 share not one 4 KiB block), replacing its earlier "the port refuses this build" text; WIN32-004 dropped the claim that `DisplayClass::ProcessClickCoords` is unimplemented, which was wrong -- it is `ScrollClass::Resolve_Point` under another name and the alias generator had missed it (TOOL-010) -- and gained a line saying a null call is not automatically a missing function; the fast-lookup index and the two routing rows were updated to match, and a new `OBJ-005` records the build-system fact that the Linux YR configure needs `ra2_windows_coff_sources`, which this tree defines only under `if(WIN32)`, with the warning that upstream's `cmake/linux.cmake` must not be taken wholesale for it. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry follows the canonical six-section template with its `---` terminator and Status lines, and the record count and ids were checked for duplicates. Two conformance defects found and left as settled history rather than rewritten, as `.ai/core-syntax.md` directs: entries 29 and 31 through 36 in this log (30 conforms) were written before this document was consulted and so lack the `#### Status:` section and `---` terminator, and they list `.ai/core-reference.md` under Files Modified, which is now prohibited; this entry and those after it conform.

#### Next Steps:

The remaining documentation gap is `docs/PLAYING.md`, which still does not say that Yuri's Revenge needs Red Alert 2's data in the same folder; it was outside this cycle's named scope and needs the same paragraph the README now carries. Separately, `build.sh` has no Linux target for Yuri's Revenge, so the README documents a hand-rolled cmake invocation where every other platform says `./build.sh <target>`; adding `linux-one` beside `build_linux` would let that section say `./build.sh linux-one`, and that is an engineering change needing approval.

#### Files Modified:

- README.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 38 COMMIT Unreleased 2026-12-08T20:09:35-07:00

#### Coming From:

Unreleased 1f17349

#### Purpose:

Record the user's confirmation that Yuri's Revenge plays on Linux, and document running it in `docs/PLAYING.md`.

#### Outcome:

The user played a part of Yuri's Revenge's first campaign mission on Linux and reports it working ("worked great. pass"), which makes the campaign the fourth area confirmed on that target alongside the main menu, the Options and Movies screens and a skirmish through an MCV deploy. `docs/PLAYING.md` section 7 gained a "Yuri's Revenge on Linux" subsection carrying three things that until now existed only in this session: that `./build.sh linux` builds Red Alert 2 only and Yuri's Revenge needs a second build folder configured with `-DRA2_NATIVE_YR=ON -DRA2_NATIVE_COMBINED=ON`, the recipe itself (identical to the one in README.md, which was verified by configuring an empty build folder from it during the previous cycle, and differs only in the placeholder for the game folder), and the data requirement the user paid several hours for -- that Yuri's Revenge is an expansion, that it looks for `RA2.MIX` beside `RA2MD.MIX` with `CONQMD.MIX`, `CONQUER.MIX`, `CAMEOMD.MIX` and `CAMEO.MIX` held inside those two, and that a Yuri's Revenge-only folder fails twice over with neither failure naming the cause (a silent null dereference in the screen layout while art loads, then "Failed to initialize. Please reinstall." once `ra2.mix` is present but the rest of Red Alert 2's files are not), so both games go in one folder as the 2001 installer arranged. The known-issues list's Linux bullet was rewritten to say Yuri's Revenge has been played there through its main menu, an MCV deploy, unit orders and the first campaign mission, and to drop the campaign from the untested list while keeping LAN, the Enhancements page and save interoperability cross-platform as untested. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the canonical six sections in order with its `---` terminator, its number follows entry 37, and it lists no `.ai/` path under Files Modified. Section 8's campaign item, which counts automated replay wins per mission, was deliberately left alone: this cycle's evidence is a user playing one mission, not a replayed win, and conflating the two would misstate what has been proven.

#### Next Steps:

The campaign can be played further on Linux; only its first mission has been played by hand, and the automated played checks have still not been run against the Linux build at all. `build.sh` still has no `linux-one` target, so both README.md and `docs/PLAYING.md` document a hand-rolled cmake invocation where every other platform says `./build.sh <target>`; adding one beside `build_linux` would let both sections shrink to a single command, and that is an engineering change needing approval.

#### Files Modified:

- docs/PLAYING.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: PASS

---

## 39 COMMIT Unreleased 2026-12-08T20:34:31-07:00

#### Coming From:

Unreleased a7ddf49

#### Purpose:

Record the user playing a Yuri's Revenge campaign mission to completion and saving, and correct the documents that still called both untested.

#### Outcome:

The user played Yuri's Revenge's first Allied campaign mission on the Linux build through to its end and made a save, reporting "everything worked perfect". That makes the campaign the fifth area confirmed on Linux for Yuri's Revenge, after the main menu, the Options and Movies screens, a skirmish through an MCV deploy, and in-game unit orders, and it is the first evidence that a mission can be finished rather than only started. The saves were checked on disk rather than taken from the report alone: three were written this session in `/home/vash/Games/.yrcombined`, `ALL01UMD.sav` (1,570,816 bytes), `ALL02UMD.sav` (3,704,832 bytes) and `SAVE6D37.SAV` (3,817,984 bytes), and all three begin `d0cf11e0a1b11ae1`, the OLE compound-file signature the original's saves use (`DATA-002`), so Yuri's Revenge's save writer works on Linux in the original's format. What has **not** been shown is cross-platform interchange: these saves have not been opened on the Mac or Windows builds, in either direction, so the claim is that Linux writes and reads its own, not that the format agrees across the three. `README.md`'s Linux row and `docs/PLAYING.md`'s Linux known-issue bullet were brought up to date, having both still said that playing a campaign mission past its opening and YR saves were untested; both now say the first Allied mission was played through and saved, keep the interchange limitation explicit, and leave LAN, the Enhancements page and the played checks as untested. Section 8's per-mission automated win counts were again left alone: a hand-played mission is not a replayed win, and those numbers record replays. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 38, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

Play on into the second mission, which the saves suggest was already started (`ALL02UMD.sav`). The remaining unexercised Linux areas are LAN games, the Enhancements page, and the automated played checks, none of which has been run against the Linux build; the checks matter most, because they are what would catch a regression without the user playing by hand. `build.sh` still has no `linux-one` target, so both documents keep a hand-rolled cmake invocation for Yuri's Revenge.

#### Files Modified:

- README.md
- docs/PLAYING.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: PASS

---

## 40 COMMIT Unreleased 2026-12-08T20:58:06-07:00

#### Coming From:

Unreleased f15534a

#### Purpose:

Run the Linux two-client LAN check (`ra2-main-lan-pair`) and repair the two harness defects that stopped it running.

#### Outcome:

**The check now passes on Linux.** `tests/lan_pair.py` was run against `build/linux/ra2-native` with the installed Red Alert 2 and reported `5200 frames with both CRCs (Alpha 5200, Bravo 5211), 0 differ`, `Bravo opened the Sound dialog 2 times`, network edge scroll within 1.5x of the single-player baseline, and `lan-pair: passed` with exit 0. So two Linux instances connect over UDP through the real menus, play 5,200 frames in lockstep with **zero** per-frame CRC disagreement across 6,111 compared samples, and the network-game Sound menu opens twice without a fault. Two harness defects had to be fixed first, both in `tests/lan_pair.py` and both mine to own. First, the Solo instance runs with `--write-dir` while its `RA2.INI` was written only to the HOME app path, so the game fell back to the installation's `RA2.INI`; this machine's says 1920x1080 from earlier play, which made the skirmish run at 1920x1080 while the script's clicks are 1024x768 pixels, so it sat on the menu and the edge-scroll baseline never produced a rate. Measured directly, two runs differing only in the INI's location: `map view 856x736` with it in the write folder against `map view 1752x1048` without. The same INI is now written where that instance reads it. Second, `skirmish_script()` assumed `--skirmish` starts a game; it does not. `--skirmish` only makes `Select_Game` answer false once a game has run, so the run ends after it, and the launcher the code comments name (`tools/ra2_skirmish_wrap.py`) exists in neither this tree nor upstream. The recorded symptom was `frames run 0`, `furthest milestone: menu`. The script now clicks Single Player, Skirmish and Start Game through the menus at 1024x768, the coordinates measured from this machine's own menu dumps and cross-checked against the host script's `834,388` for Network in the same column, and this was verified to produce `harness-view` lines on both axes before the full run. A first full run at 3,000 frames failed one assertion (`the Sound dialog opened 1 times`, wanted 2) for a reason that was mine: the second Sound round starts at frame 2400 and needs about 23 seconds of wall clock, more than 3,000 frames provide; at 5,200 it passed. The ctest's own default is 18,000. Recorded as a limitation rather than fixed: neither `RA2_LAN_PAIR_PORT` nor the broadcast pre-check that wormeyman described on PR #4 is present here (he added them after this branch point), so on a host whose firewall drops looped-back UDP broadcasts this check would still stall in the lobby for its full timeout instead of skipping; this machine was probed directly and the broadcast does loop back, so it is not affected. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 39, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

Adopt wormeyman's two LAN additions from PR #4 -- `RA2_LAN_PAIR_PORT` and the `local_broadcast_arrives` pre-check that skips with the firewall named -- so the check cannot hang on a host behind ufw or firewalld; without them the failure looks like a game fault rather than a firewall. The Yuri's Revenge twin (`yr-native-lan-pair`) has still not been run on Linux, and the rest of the RA2 and YR suites have not been run against the Linux build either; this was the first.

#### Files Modified:

- tests/lan_pair.py

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 41 COMMIT Unreleased 2026-12-08T21:07:05-07:00

#### Coming From:

Unreleased 6d29028

#### Purpose:

Adopt wormeyman's two LAN-pair firewall additions (`ce90086`) so the check skips with a named cause instead of hanging when a host firewall drops looped-back broadcasts.

#### Outcome:

Both pieces of his commit `ce90086` are now in `tests/lan_pair.py`, applied by hand rather than cherry-picked because the same file had since received two fixes of ours and his diff no longer applied: `IPX_PORT` honours `RA2_LAN_PAIR_PORT` so a machine can pin the pair to a UDP range its firewall opens, and `local_broadcast_arrives(port)` sends one broadcast to that port before the run and, when it does not come back to this machine, the check exits **77** -- ctest's skip code -- printing that a firewall is the likely cause and naming the `ufw` rule to add. His authorship and reasoning are in the file's comments. Verified in three ways rather than by reading the diff: the probe returns true on a random port in the check's 27000-60000 range and on a port pinned through `RA2_LAN_PAIR_PORT`, and false for a port it cannot bind; a run with `RA2_LAN_PAIR_PORT=80` (unbindable as a user) printed the skip message and exited **77**; and a full run at 5,200 frames with the probe in place still passed unchanged (`5200 frames with both CRCs (Alpha 5200, Bravo 5211), 0 differ`, the Sound dialog twice, edge scroll within 1.5x, `lan-pair: passed`), so the addition does not disturb a machine where broadcasts do arrive. Our copy of the file now differs from his `linux-native` one only by our two earlier fixes -- the menu clicks that start the Solo skirmish and the INI written into the write folder -- which was checked with a diff against his version. His probe binds `0.0.0.0` where an earlier ad-hoc probe of mine bound the empty address; both were tested on this machine and behave identically, so his spelling was kept. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 40, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The Yuri's Revenge twin (`yr-native-lan-pair`) has not been run on Linux; `yr/tests/yr_lan_pair.py` is byte-identical to his branch's copy, so it will hit whatever this one hit -- no menu clicks to start its skirmish reference and no firewall pre-check -- and should get the same two treatments before it is run. The rest of the RA2 and YR suites have still not been run against the Linux build.

#### Files Modified:

- tests/lan_pair.py

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 42 COMMIT Unreleased 2026-12-08T21:11:48-07:00

#### Coming From:

Unreleased 8cd8cfb

#### Purpose:

Bring the project's documents up to date after the two-client LAN check and the Yuri's Revenge work, and record the facts this session established that were not yet written down.

#### Outcome:

Three documents were audited against what has actually been verified, and only genuinely stale statements were changed. `README.md` said the LAN check and the played checks had not been exercised on Linux, which stopped being true when `ra2-main-lan-pair` passed (5,200 frames, zero per-frame CRC differences between two Linux copies on one machine); the Status table now says so and keeps the limit explicit, that LAN between *separate* machines is still untested. The `## Checks` section said the Linux target "has not yet been run through the played checks", corrected to name `ra2-main-lan-pair` as run and passing and the rest as not. The `## History` entry, which recorded only that Red Alert 2 reached the main menu on Linux, now records the Yuri's Revenge cycle on the same day with what it actually needed (the COFF label function, the LP64 header rewrites, the ELF initialiser section, the alias spelling) and the six functions `ra2-decomp` declares and never defines, which was written as "two" until the count was checked against `yr/glue/yr_twins.cpp` and corrected. `docs/PLAYING.md`'s Linux known-issue bullet said "LAN and the Enhancements page are untested"; LAN now works between two copies on one machine and the bullet says that with its scope, leaving the Enhancements page untested. `.ai/core-reference.md` gained two records for facts this session established by measurement and disassembly. `GAME-008` records that the shell always draws at 800x600 (`OptionsClass`'s `ShellWidth`/`ShellHeight` are constants and `Toggle_Display_Mode(false)` restores them, while the chosen resolution sizes only the mission) and that Yuri's Revenge's resolution picker has no Apply and no confirmation -- its combo handler writes `Options.ScreenWidth/Height` straight from the selected row, where Red Alert 2's rebuild calls `Mode_Prompt_Dialog` and `Test_Display_Mode_Dialog` first -- with the consequence that a port must not add an Apply button to YR to match RA2. `TOOL-012` records the two scaffolding traps that cost the LAN check hours: `--skirmish` does not start a game (it only makes `Select_Game` answer false once one has run, and the launcher the comments name, `tools/ra2_skirmish_wrap.py`, exists in neither tree), and a run with `--write-dir` reads the game's INI from the write folder rather than from `$HOME`, which is what made a 1024x768 script sit at 1920x1080. A cross-reference check of the reference was run afterwards: every record has an index line and no ids are duplicated, but **`GAME-005` and `HOST-008` remain dangling** -- they have fast-lookup and routing entries and no record behind them, a defect that predates this cycle (entry 37 noted it). They were deliberately **not** written: reconstructing either means re-verifying the whole flow it describes (the difficulty path through `Options.Difficulty`, `Session.Options.AIDifficulty`, `Scen->CDifficulty` and the per-opponent slots; the widescreen hysteresis loop), and writing them from the index summaries alone would put unverified claims in the file whose rule is to open the record before acting on it. That is left open and named rather than papered over. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 41, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

`GAME-005` and `HOST-008` need their records restored by re-verifying their subjects, or their dangling index and routing rows removed -- a decision for the user, since removing them loses the measurements they hold. `yr/tests/yr_lan_pair.py` still carries the two scaffolding defects `TOOL-012` describes and has not been run on Linux, and the YR solo skirmish's menu coordinates would have to be measured separately from Red Alert 2's.

#### Files Modified:

- README.md
- docs/PLAYING.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 43 COMMIT Unreleased 2026-12-08T21:19:10-07:00

#### Coming From:

Unreleased 93e5f5d

#### Purpose:

Restore the two records `GAME-005` and `HOST-008` that had fast-lookup and routing entries with no record behind them, by re-verifying their subjects rather than transcribing their index summaries.

#### Outcome:

The reference is now internally consistent: 43 records, 43 index lines, no duplicate ids, and no routing row pointing at a missing record (checked by script after the change). **`GAME-005`** was rebuilt from measurement. Read from source: `Read_Scenario_INI` (scenario.cpp:1717-1728) splits on `Session.Type`, applying `Options.Difficulty` only under `GAME_NORMAL` and otherwise taking `Scen->Difficulty` from `Session.Options.AIDifficulty` with `CDifficulty = DIFF_COUNT - 1 - Scen->Difficulty`; `DIFF_COUNT` is 3 (`diff.hh`). Measured, twice: a skirmish run at `[Options] Difficulty=0` and again at `Difficulty=2` reported the identical state both times (`scenario 0, scenario AI 2, player house 1`), confirming the slider never reaches a skirmish; and the per-level bias table is the port's own `RA2_NATIVE_DIFF_LOG=1` output (`Easy armor 1.19 rof 0.79 build 0.79 teamdelay 2000`, `Normal 1.00/1.00/1.00/2500`, `Hard 0.79/1.19/1.00/3500`, firepower and cost 1.00 throughout). The earlier index line carried those numbers but had them as a repetition of a past run; the record now cites what was re-measured, and adds firepower and cost which the index omitted. It also records something the index did not: `Options.Difficulty` is clamped 0..4 while `DIFF_COUNT` is 3, so a hand-edited `Difficulty=4` makes the campaign branch compute `CDifficulty = -2` and `house.cpp` index `Rule->Diff[-2]`; both UI sliders are 0..2 and the campaign picker's button (`0x40E`) copies its slider into `Options.Difficulty` before the scenario loads, so normal play cannot reach it, but a non-UI load path was **not** tested and the record says so rather than claiming the case is safe. This corrects an earlier core-log claim that a hand-edited `Difficulty=4` was "too" safe on the strength of the campaign-selection switch, which is not the code path `Read_Scenario_INI` takes. **`HOST-008`** was likewise rebuilt and its number corrected. The mechanism is read from `host.cpp` (`widescreen_mode` rounds width to a multiple of 8; the 16-point band is the fix) and the pre-fix oscillation comes from the user's crash log as recorded in core-log entry 22, not from a fresh reproduction -- reproducing it would mean removing the band. The **index's "35,596 decisions" was wrong and is replaced**: the count is however many times the shell's idle step asks in the interval, so it is not a constant, and my re-measurement over 20 s on a forced 1895x1056 window logged 54,595 decisions with **one** change (reaching that window's own 1376x768) and none for the remaining ~54,594, where an earlier note had reported "0 changes out of the same 35,596" by counting only the settled portion. The record also states what the index omitted: the crash attributed to the loop was never reproduced, and the path is now **dormant on Linux** since `94678ad` made widescreen follow upstream's `#if defined(__APPLE__)`, so it applies only with `RA2_NATIVE_WIDESCREEN=1`. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 42, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

No reference inconsistency remains. The one open question either record raises is `GAME-005`'s out-of-range case: whether a load path other than the UI (a save, or a scenario started without the campaign picker) can carry a hand-edited `Difficulty=4` into `Rule->Diff[]`, which would need either a guard or a demonstration that it cannot happen.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 44 COMMIT Unreleased 2026-12-08T21:47:39-07:00

#### Coming From:

Unreleased 262ecd0

#### Purpose:

Package the Linux build as a distributable tarball.

#### Outcome:

`packaging/make_release_linux.sh` produces `dist/RA2-linux-x64.tar.gz` (6.8 MB) containing `ra2-native`, `yr-native`, a `.desktop` file, a 256-pixel icon, `README.txt` and the same `licenses/` folder the other artifacts carry, plus `dist/SHA256SUMS-linux.txt`. It is a separate script from `make_release.sh` because that one packages the Mac, Windows and iOS artifacts and therefore runs on a Mac with `ditto`/`otool`/`codesign`, while the Linux binaries have to be built on Linux; it shares `packaging/notices.sh` and `tools/check_tree.py`'s game-data refusals, and takes the same `--no-build`/`--allow-dirty`/`--game-exe`/`--yr-exe` arguments. **Verified by running it**, not by reading it: the tarball was extracted to a clean folder and both binaries reached a main menu from it (`run-to: reached menu ... dialog #0 shown (11 controls)` for each), with no game file inside (`find` for mix/shp/exe/sav found none), and the scan against the real `game.exe` and `gamemd.exe` reported none of their sampled code or resource pieces in either binary. Three limits of the artifact were established while doing it. **(1) The combined app does not build on Linux yet:** `yr/combined/one_game.cpp` includes `<copyfile.h>` and uses `mach-o/dyld.h` to copy each engine bundle into a fresh image, so the tarball ships the two standalone games instead of one program; Yuri's Revenge still needs Red Alert 2's files in the same folder. **(2) The binaries need glibc 2.43, not 2.42, and the two differ:** `ra2-native` needs 2.42 for `pthread_gettid_np`, `yr-native` needs 2.43 for `sqrtf`. The cause is read, not guessed: the units are compiled with `-frounding-math`, which stops clang inlining `sqrtf` into `sqrtss` (confirmed on a two-line test), and glibc 2.43 introduced a new versioned `sqrtf`; Red Alert 2's tree never calls it, which is why only the YR binary carries it. Binding to `sqrtf@GLIBC_2.2.5` would drop the floor back to 2.42, but that is a link change and was left out of a packaging cycle. **(3) No AppImage:** an AppImage's premise is running on older systems, and a binary needing glibc 2.42+ runs on fewer machines than the plain tarball suggests, so the tarball is the honest artifact until that floor comes down. The script enforces its own claims rather than documenting them: it reads the newest `GLIBC_` symbol version out of each binary and fails if either exceeds the version it records, and it fails if `packaging/release/README.txt` does not state that same version, so the artifact and the text a player reads cannot drift apart. All three guards were made to fail on purpose before being trusted -- `RA2_LINUX_GLIBC=2.42` refused the YR binary, a doctored README stating 2.30 was refused, and the scan and notices checks passed against the real installs. `README.md` gained the script in its build table and a paragraph on why Linux packages separately and what it asserts; `packaging/release/README.txt`, which becomes the tarball's own `README.txt`, gained Linux in its platform list and a short paragraph on unpacking, the glibc 2.43 and SDL3 requirement, the shared game folder and the `.desktop` file. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 43, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

Three things would each improve the artifact and none is packaging alone. The glibc floor could come down to 2.42 by binding `sqrtf` to `GLIBC_2.2.5`, or lower still by replacing `pthread_gettid_np` with each thread publishing its own tid (the `gettid()` symbol is 2.30 and the raw syscall has no floor) and suppressing the `__isoc23_*` family that glibc 2.38 introduced. The combined launcher could get a Linux branch -- copying the engine `.so` with plain I/O and reading `/proc/self/exe` instead of `_NSGetExecutablePath` -- which would make the tarball one program like the Mac and Windows releases. And the tarball is not yet wired into anything that publishes it: `dist/` is gitignored and the owner still cuts releases by hand.

#### Files Modified:

- packaging/make_release_linux.sh
- packaging/release/README.txt
- README.md

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 45 COMMIT Unreleased 2026-12-08T21:52:58-07:00

#### Coming From:

Unreleased 7ad1f84

#### Purpose:

Close the session and hand the working state to the next agent, recording what is verified, what is deliberately unstarted, and where the loose ends are.

#### Outcome:

The session's work is committed and pushed: `aquasock/main` is at `7ad1f84`, clean, 56 commits ahead of `origin/main` (`meastes`, whose newest tag is `v0.1.3-preview`). **What is verified on Linux:** Red Alert 2 builds and runs at 1920x1080 with sound, a skirmish, in-game menus and a save that loads back; Yuri's Revenge builds and runs as its own binary through its main menu, Options, the campaign picker, its first Allied campaign mission played through to completion by the user, a skirmish through an MCV deploy and unit orders, and a save written in the original's OLE compound format; two instances play a LAN game in lockstep (`ra2-main-lan-pair`, 5,200 frames, zero per-frame CRC differences); `packaging/make_release_linux.sh` produces `dist/RA2-linux-x64.tar.gz`, whose two binaries both reach a main menu from a clean extract with no game data inside. **What is deliberately not done, and was the user's decision tonight:** no release was cut, no tag pushed and no asset staged for GitHub -- the four tags (`v0.1.0-preview` to `v0.1.3-preview`) exist on both `meastes` and the fork, but the fork has **no GitHub Releases** at all (a release is a separate object from a tag; pushing a tag does not create one) and none of the four upstream releases carries a Linux asset. The owner asked to take the release question up the next day, so **the tarball is built and untested as a published artifact but nothing has been published, tagged or staged**. **Loose ends a fresh agent should know, in the order they are likely to matter.** (a) A local branch `linux-native-aquasock` (tip `4cc95f5`, 2026-12-08 08:09) holds **35 commits not in `main`**, unpushed, from the earlier linux-spike lineage that preceded the two commits cherry-picked into `main`; its content looks superseded by this session's `yr/` and `platform/linux` work, but that was **not** verified and it is the only copy, so it must not be deleted without a diff first. It also carries `docs/linux-port-notes.md`, which `main` lacks and `wormeyman/linux-native` has. (b) Two stashes remain (`stash@{0}` stutter instrumentation and adaptive vsync, `stash@{1}` perturbing diagnostics), superseded and never dropped. (c) `packaging/make_release.sh` still does not build or package Linux; the Linux artifact is the separate `make_release_linux.sh`, and `dist/` is gitignored, so publishing is still a hand step for the owner. (d) `yr/tests/yr_lan_pair.py` is byte-identical to wormeyman's copy and still has the two defects `TOOL-012` describes -- no menu clicks to start its skirmish reference and no firewall pre-check -- so it cannot pass on Linux as it stands. (e) `build.sh` still has no Linux target for Yuri's Revenge, so both `README.md` and `docs/PLAYING.md` document a hand-rolled cmake invocation for it. (f) `yr/combined/one_game.cpp` has no Linux branch (it uses `copyfile.h` and `mach-o/dyld.h`), so Linux ships two binaries rather than one program. (g) The binaries need **glibc 2.43**, not the 2.42 the AppImage discussion assumed: Red Alert 2 needs 2.42 for `pthread_gettid_np`, Yuri's Revenge 2.43 for `sqrtf`, because the units' `-frounding-math` keeps it out of line and glibc 2.43 added a versioned symbol. The packaging script enforces both that floor and that the tarball's README states it. (h) `docs/PLAYING.md` and the README carry the YR data-folder requirement; the Enhancements page remains the one Linux area never exercised. Communication with wormeyman is live on upstream PR #4: he accepted `94678ad`, asked for issue #5, and his last note predates our YR work, so a reply correcting his stale "580 errors" reading and raising his still-pinned YR `.text` hash is drafted in `/home/vash/ra2-evidence/pr4-comment-yr-linux.md` and was to be posted by the user. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 44, the log holds 45 entries against the 100-entry limit, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The release decision is the owner's and was deferred to 2026-12-09: whether to cut a release on the fork or upstream, which version number, and whether the Linux artifact rides with a 0.1.4 tag. When that is decided, the work is to stage `dist/RA2-linux-x64.tar.gz` beside the other three assets and add it to `packaging/make_release.sh`'s or a release note's inventory. Independently worth doing, in rough value order: carrying wormeyman's two LAN additions into `yr/tests/yr_lan_pair.py` and running the YR twin; a `build.sh linux-one` target so the YR recipe in the docs becomes one command; the `sqrtf`/`pthread_gettid_np` work that would drop the glibc floor and make an AppImage honest; and a diff of `linux-native-aquasock` against `main` to decide whether it can go.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 46 COMMIT Unreleased 2026-12-08T22:03:20-07:00

#### Coming From:

Unreleased b2f6874

#### Purpose:

Ship the combined app on Linux, correcting entry 45's claim that its launcher had no Linux branch, and correct the two false attribution and capability claims that session made.

#### Outcome:

**The Linux tarball now ships one program, `ra2yr-native`, with `ra2-engine.so` and `yr-engine.so` beside it, as the Mac and Windows releases do.** The work was not missing: `yr/combined/one_game.cpp` on the local branch `linux-native-aquasock` already carried a complete Linux implementation, written by **Eric J (wormeyman)** in lane L8 -- `memfd_create` plus `dlopen("/proc/self/fd/<n>")` instead of the Mac's `/tmp` copy, `/proc/self/exe` instead of `_NSGetExecutablePath`, `DT_FINI_ARRAY` to run an ended engine's exit handlers, and the XDG settings path -- **32 of that branch's 35 commits are his**, the other 3 being this morning's `aquasock` commits (compiler picking, the layout tools, window sizing). His file was copied in **byte-identical**, not adapted, and `yr/combined.cmake` on `main` already had the Linux branch, so nothing else was needed. Verified by building in the real tree (`ra2yr-native` 32 KB, `ra2-engine.so` 12.6 MB, `yr-engine.so` 13.9 MB) and by extracting the packaged tarball to a clean folder and starting each game from it: `--game=ra2` reports `one-game: engine 0: Red Alert 2` and reaches a menu, `--game=yr` reports `one-game: engine 0: Yuri's Revenge` and reaches a menu, and the tarball holds no game file. `packaging/make_release_linux.sh` was rewritten to build and package the one program: one configure producing all three files, the glibc floor asserted for **all three** (`ra2yr-native` needs 2.38, `ra2-engine.so` 2.42, `yr-engine.so` 2.43, release states 2.43), the game-data scan covering all three, and the `.desktop` file naming `ra2yr-native`. `README.md`, `docs/PLAYING.md` and the release README now describe one program with `--game=yr` and the in-menu switch, and `docs/PLAYING.md` keeps the `yr-native`-alone build as a still-valid alternative. **Two corrections to what this session told the user**, both checkable and both recorded here rather than smoothed over: entry 45 described `linux-native-aquasock` as likely "superseded" without having read it, which was a guess presented as an assessment -- it holds Eric's combined-app work, his memfd security fix for a predictable `/tmp` engine copy (`803bb78`, a real vulnerability: `O_CREAT|O_TRUNC` with no `O_EXCL` or `O_NOFOLLOW`, so another local user could plant a link before the load), and `docs/linux-port-notes.md`, which `main` lacks; and the assistant twice told the user that "somebody" had done work, or that a capability was missing, without checking who or whether. The user was right that this session has been the only collaborator, and also right that the Linux port underneath is not this session's work -- it is Eric's, which is why his PR #4 comment began "that one is already solved on `linux-native`". The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 45, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The branch `linux-native-aquasock` is now known to be worth reading rather than dismissing: `docs/linux-port-notes.md` should be taken from it, and the remaining differences against `main` (35 files, mostly this session's own later work superseding his earlier versions) decided file by file before the branch is retired. The release decision still waits on the owner, and nothing has been tagged, published or staged.

#### Files Modified:

- yr/combined/one_game.cpp
- packaging/make_release_linux.sh
- packaging/release/README.txt
- docs/PLAYING.md
- README.md

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 47 COMMIT Unreleased 2026-12-09T05:37:26-07:00

#### Coming From:

Unreleased 8ffe99c

#### Purpose:

Move the repository from the root disk to the GIT SSD, where the user keeps every other repository, and make the familiar path resolve to it.

#### Outcome:

The repository had lived at `/home/vash/GIT/redalert2-modern`, a plain directory on the root filesystem (`/dev/nvme0n1p2`), while the user's other 76 repositories are on a separate 954 GB ext4 SSD mounted at `/run/media/vash/GIT` (`/dev/nvme1n1p1`, fstab entry with `nofail`). The user's intent had always been for `/home/vash/GIT` to be that SSD, and the directory was a stray with nothing in it but this repository. **`/home/vash/GIT` is now a symlink to `/run/media/vash/GIT`**, so the repository lives at `/run/media/vash/GIT/redalert2-modern` while every absolute path the project and its build folders already contain keeps resolving unchanged. **The build folders could not be carried across and were rebuilt rather than fixed:** CMake caches the absolute source path (`CMAKE_HOME_DIRECTORY`), and a build run from the new path failed at link time before deleting the output it had already replaced, which is how `yr-engine.so` went missing. They are disposable artifacts (2.0 GB of the 2.8 GB total), so `build/linux`, `build/linux-one` and the older `build/sh-linux` were cleared and both configured and built fresh on the SSD: `build/linux-one` for `ra2yr-native` with `ra2-engine.so` and `yr-engine.so`, `build/linux` for `ra2-native`. Both were then run from the new location: Red Alert 2 reached a menu (`reached menu +5843 ms`), and Yuri's Revenge started through the combined launcher (`one-game: engine 0: Yuri's Revenge`, `reached menu +13635 ms`). **The copy was verified before the original was removed:** `git status`, `HEAD` (`8ffe99c`), all three branches, `git fsck`, a file count excluding `build` (11,056 on both sides) and an `rsync --dry-run` reporting only `.git/index` (mtime, from the git commands run in the new copy) as different. The original was then deleted, freeing 2.8 GB on the root filesystem. **Nothing in the repository's history, branches or remotes changed**; this is a working-copy relocation only. The uncommitted `yr/tools/yr_data.py` change from the movie-list investigation was carried across intact and is still uncommitted. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 46, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The movie list remains unfixed and unchanged: the `yr_data.py` record-array work is in the tree, the three tables now load (525 to 528 globals, pointer-drop count unchanged at 193), and Options' Movies list is still empty while Red Alert 2's shows "Intro Movie" — a second fault not yet found, to be picked up with fresh eyes. Anyone working in this repository now works on `/run/media/vash/GIT/redalert2-modern` by way of `/home/vash/GIT`; if the SSD is not mounted, that path dangles (fstab's `nofail`), and a build folder must be regenerated rather than moved if the path ever changes again.

#### Files Modified:

None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 48 COMMIT Unreleased 2026-12-09T06:47:12-07:00

#### Coming From:

Unreleased bff218d

#### Purpose:

Make Options' Movies list in Yuri's Revenge show its films and play the one the player picks, the open item entry 47 handed on.

#### Outcome:

The empty list was two faults, and the second only appeared once the first was fixed. **Lane P103, the list painted nothing:** `OwnerDraw::ListBoxHandler` (gamemd.exe 0x00618D40) draws its frame and backing and then draws every visible row inside `if (GetUpdateRect(window, &update_rect, FALSE))`; this port keeps no update regions and `GetUpdateRect` (port/src/user32.cpp) answers 0, so the row loop never ran. The rows were there all along -- `RA2_NATIVE_MSG_LOG=1` showed `LB_ADDSTRING` 0x4CD with count 3 and each `LB_SETITEMDATA` 0x19A arriving before a paint that drew an empty box, and the window dump held 0 bright pixels in the list's rows. Red Alert 2's `List_Proc` has carried "no region means the client rectangle" since lane P12; Yuri's Revenge had no such row, so **every** YR owner-draw list box was affected, not only this one. **Lane P104, Play Movie crashed:** with the rows visible, pressing one died with SIGSEGV in `Select_Game`'s movie branch, which sign-extended the runner's 32-bit result into the record pointer (`movslq %eax,%r14`, then `mov 0x10(%r14),%esi`). `FUN_0060D380` (0x0060D380) returned the dialog's result as `int`, but the movie list's slot holds a `MovieUnlockableInfo *`; the slot, the runner's return, the dialog procedure's reader and the `LB_GETITEMDATA` result are pointer width now, as Red Alert 2's `Dialog_Box` has been since lane P8. Both are rows in `yr/fixups.json`; the generated unit carries them and `build/linux-one` and `build/linux` both rebuilt clean (275 static initialisers deferred, 528 globals from gamemd.exe, 193 pointers left null -- unchanged). The carried-over `yr/tools/yr_data.py` record-array work is committed here because it is what made the three `MovieUnlockableInfo` tables load at all: this installation's list shows the intro plus one Soviet and one Allied film, the two counts coming from the complemented `[Network] NetID` in RA2MD.INI. **Verified by running it, not by reading it:** the list draws its rows and Play Movie plays the film from the list, Escape returns to the list, and the user played several films and reported "works perfect". New ctest `yr-native-movie-list` (`yr/tests/yr_movie_list.py`) reads the rows out of the window dump (3,237 bright pixels on the fixed build, 0 without) and plays one; run against a build without the rows it fails with both symptoms, 0 pixels and signal 11 at the press. `yr-native-save-dialog` and `yr-native-choose-map`, which drive other YR list boxes, still pass, as does the ra2 `ra2-native` build. `docs/yr-port-notes.md` gained lane P103, and `.ai/core-reference.md` gained `WIN32-005` (the update region) and `WIN32-006` (the pointer-wide dialog slot), with their index and routing rows. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 47, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The release decision entry 45 deferred to 2026-12-09 is still the owner's and still unmade: whether to cut a release on the fork or upstream, which version, and whether the Linux artifact rides a 0.1.4 tag; nothing is tagged, published or staged. Worth a check now that this dialog is fixed, since the same two port behaviours could hide behind other YR dialogs that were never opened: the Load dialog's save list and the lobby's list boxes were only exercised through scripts that click by control id, and any dialog whose paint tests the update region while also gating on a count would have looked merely empty. The movie list's own films have now been played to the end by the user, but subtitles, the Skip button during a list-started film and the unlock counters that add rows to the list remain untested.

#### Files Modified:

- yr/fixups.json
- yr/tools/yr_data.py
- yr/tests/yr_movie_list.py
- yr/yr.cmake
- docs/yr-port-notes.md

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---

## 49 COMMIT Unreleased 2026-12-09T06:54:52-07:00

#### Coming From:

Unreleased 08d55a9

#### Purpose:

Record the owner's decision that the two games keep separate display settings across a swap, and the open question about the window's sizing, so both are settled in writing before anyone changes them.

#### Outcome:

The owner asked why Red Alert 2 opened at a different resolution after using **Play Red Alert 2** from Yuri's Revenge's main menu, whether the two were meant to be linked, and what upstream does. **The difference is intended and is the originals' own split:** each engine reads and writes its own `[Video]` block -- Yuri's Revenge `RA2MD.INI` (`options.cpp:260` reading, `:363` writing in the generated unit), Red Alert 2 `ra2.ini` (`:439`, `:545`) -- so on this installation `ra2.ini` holds 1920x1080 from the earlier Linux play and `RA2MD.INI` holds 1024x768. `GAME-008` supplies the rest of the picture: Yuri's Revenge's shell is fixed at 800x600 and its chosen resolution sizes only the battlefield, while Red Alert 2 takes its INI mode at startup. Reproduced rather than inferred, on `build/linux-one` with a write folder seeded to those two sizes: the log shows `engine 0: Yuri's Revenge` at `primary 800x600`, then `swap: Red Alert 2 next` at `primary 1920x1080`, then a swap back at 800x600, the host keeping the window across each swap. Upstream (aquasock's `origin/main`, `fd085ba` v0.1.3) shares the window, the SDL and the port's own settings file between the two engines, but states no resolution policy and carries no mode across a swap; the port's own notes record the same boundary, that each game keeps its INI and saves "so neither game's Load menu lists the other's saves". **The owner's decision is to leave it as it is**, and `docs/PLAYING.md` now says so in its known-behaviour list so the question does not have to be re-derived. **A second subject was raised and is deliberately not acted on:** the owner's impression that the window's size is locked rather than freely resizable. That impression was not reproduced here -- on Linux the window is created `SDL_WINDOW_RESIZABLE` with a 320x240 minimum (`platform/sdl/host.cpp:871`), it is sized to the desktop at start by `size_window_to_desktop` when widescreen is on, a resize sets `layout_dirty` and the mode follows the window, and a scripted `window 1000 700` moved it and re-laid the menu's picture to `933x699 in 1000x700`. Both points are the owner's to take up with Eric J (wormeyman) and upstream's author rather than to change unilaterally, which is why this cycle changes no code. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 48, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The display question is now written down and needs no code: raise it with Eric J (wormeyman) and with upstream's author, together with the owner's window-sizing impression, and decide whether the combined app should ever carry a mode across a swap -- doing so would be a new port behaviour, not a restoration, since neither original nor upstream does it. Independently still open from entry 48: the release decision entry 45 deferred (fork or upstream, which version, whether the Linux artifact rides a 0.1.4 tag; nothing tagged, published or staged), and the YR dialogs whose list boxes have only ever been driven by control id.

#### Files Modified:

- docs/PLAYING.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 50 COMMIT Unreleased 2026-12-09T09:57:05-07:00

#### Coming From:

Unreleased 1d66f2b

#### Purpose:

Repeat for Yuri's Revenge the Enhancements comparison entry 24 ran for Red Alert 2, so Picture scaling and HD vehicles have a measured verdict in both games rather than only in one.

#### Outcome:

Both YR rows are verified, using entry 24's own method so the numbers compare directly. **Picture scaling**, at a fixed 1224x768 window (picture at 1.28x), three runs of the YR main menu, one per mode, counted over the same 235,008-pixel sample (every 4th pixel of the frame) that entry 24 used: distinct colours were **sharp 9,851, nearest 435, smooth 13,415** against Red Alert 2's recorded **sharp 9,537, nearest 459, smooth 13,256**, and the share of pixels carrying a colour `nearest` never produces was **sharp 11.6%, smooth 15.5%** against RA2's 11.2% and 15.1% -- the same three distinct results in the same order, as expected of the same shell artwork at the same scale. Read by eye on a 3x crop of the menu's Internet/Network/Movies & Credits buttons, sharp keeps hard pixel edges with intact letterforms, nearest is blocky with rougher text, and smooth is soft and anti-aliased. **Two `sharp` runs initially differed in 68 of 768 rows**; the differing pixels lie in window x 957..1075, y 60..127, the menu's animated corner widget, and outside that rectangle the two runs are pixel-identical, so the comparison is a controlled one -- recomputed with the corner excluded over 231,408 pixels the counts are sharp 8,495, nearest 281, smooth 11,664, with 10.9% and 14.4% unique. **HD vehicles:** `yr-native-hd-vehicles` passes (110.79 s) with **2x showing 10,561 screen pixels in its last count of 20 (`renders 60,528 blits 71,536 mismatched 0`) and 3x showing 10,480 in its last count (`renders 12,708 blits 13,061 mismatched 0`)**, and two plain skirmish runs at 2x reported `mismatched 0` with `drops 0` and 12,541 and 15,828 pixels shown, so the Nx layer runs, its images agree with the 1x pixels they stand for and no picture falls back to 1x. The 2x work measured 5.25 to 11.2 ms a picture between runs, which is this machine's powersave governor rather than the port (entries 25 and 26). **One thing was not obtained and is recorded as such:** a pixel-identical before/after picture pair for HD. The skirmish chooses its start positions per run, so a first montage compared two different bases and was discarded; the step-server campaign route (fixed seed, `yr-native`, `advance N`) parks at frame 0 with no vehicles in view, and at 900 ticks the two runs' object IDs have already diverged, so they are no longer the same frame. A true pair needs a recorded replay replayed twice at different HD settings, which is new tooling and was not built here -- so the HD verdict rests on the counters alone, exactly as entry 24 judged Red Alert 2's HD vehicles. Nothing in the repository changed: the comparison was driven by two diagnostic scripts kept outside the tree (`/tmp/cmp/compare.py` and `/tmp/cmp/step_hd.py`), and the runs were left to end on their own with no process outstanding. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 49, and Files Modified records that this cycle changed no tracked file.

#### Next Steps:

Both Enhancements rows now have a measured verdict in both games, so nothing is outstanding on them; if a picture pair for HD vehicles is ever wanted, the work is a deterministic replay tool that records a YR skirmish once and replays it twice with the setting changed, which does not exist yet. Independently still open: the display-settings question entry 49 put in writing for Eric J (wormeyman) and upstream's author, the release decision entry 45 deferred (fork or upstream, which version, whether the Linux artifact rides a 0.1.4 tag; nothing tagged, published or staged), and the YR dialogs whose list boxes have only ever been driven by control id.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 51 COMMIT Unreleased 2026-12-09T12:45:20-07:00

#### Coming From:

Unreleased b77e073

#### Purpose:

Make Yuri's Revenge's saves load on Linux, after the owner found that loading one aborted the game.

#### Outcome:

Two faults in the save-layout pipeline, both of which had silently starved the native build of the maps that convert gamemd.exe's saves, and both fixed. **`tools/original_layouts.py` did not give the native Linux dump the build's own flags:** the dump was compiled without `-stdlib=libc++` and without `__GNUC_GNU_INLINE__=1`, which `yr/yr.cmake` sets for `yr_units_objs`, so all 181 `linux64` dumps died on `fatal error: 'cmath' file not found` / `'new' file not found` and about 45 types had no native layout at all. **`yr/yr.cmake` made the i686 header tree only under `WIN32`:** `gen-yr/mingw-i686` did not exist on Linux, so `tools/original_layouts.py` fell back to the native LP64 headers, where `winnt.h`'s `_rotl64`/`_rotr64` clash with the i686 target's own declaration and 104 units failed to dump. The tree is now generated on every host. Measured across the two: **2458 types and 5749 ops with 285 dump failures before, 3042 types and 24086 ops with 0 problems and 0 unmatched members after**, and the generated layout table grew from 1185 to 1733 entries; `MouseClass`, `BuildingClass`, `InfantryClass`, `UnitClass`, `HouseClass` and `CellClass` are among the types that now have a layout and had none. **What the missing maps did:** a save read an object with no layout to convert it, so nothing registered the objects the file's pointers referred to and `SwizzleManagerClass::Reset` finished with 200 or more unmatched ids, at which point `ra2port_swizzle_done` raises SIGFPE deliberately -- the abort the owner saw, on the main thread in `Load_Game`. With the maps present the same load reports **0 unmatched ids**. **Verified by running it:** a save written by the fixed build loads through the Load Game dialog in the same process and, after closing and reopening the app, in a fresh one; and `yr-native-save` (`yr/tests/yr_save_roundtrip.py`) passes whole, "saved at frame 500, loaded, saved after the load, loaded again; the installed game's ALL01UMD.sav loaded and played". The owner made a save in play, loaded it, restarted the app and loaded it again, and reports it loading correctly. **A consequence the owner must know:** the saves written by the earlier broken build are malformed and cannot be recovered -- where a type had no layout the writer logged `no layout for BuildingClass (2480 bytes): written as is` and put native bytes, native pointer widths included, into a file that claims gamemd.exe's format, so reading one back still aborts (that is why `yr-native-save`'s installed-save step failed before the fixtures were rewritten). **Not fixed, and found while here:** ctest `yr-native-original-layouts` fails on Linux because its command omits `${ra2_original_layouts_target}`, so it dumps with `-arch arm64` and clang rejects that for an `x86_64-pc-linux-gnu` target; the generator itself reports 0 problems when given `--target linux`. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 50, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The mouse-thread crash the owner reported first is still open and its fix is unproven: `port/src/ddraw_dsound.cpp` carries a one-guard change that a surface with no pixel buffer refuses a lock as lost rather than answering `DD_OK` with a null base, and the fault address decodes exactly as a null base plus the cursor's pixel offset, but the owner's last session ran with that guard and it never fired, so neither the crash nor the fix was reproduced and it is not in this commit. Also worth doing: the owner's saves from before this fix cannot be read and should be deleted or kept only as evidence, and ctest `yr-native-original-layouts` needs `--target linux` so it checks what the build actually generates.

#### Files Modified:

- tools/original_layouts.py
- yr/yr.cmake

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---

## 52 COMMIT Unreleased 2026-12-09T12:50:41-07:00

#### Coming From:

Unreleased 377bb1d

#### Purpose:

Record the one new finding from Eric J on PR #4 -- that a locked Wayland session stalls every Linux test instance -- so it cannot be mistaken for a port regression.

#### Outcome:

Eric J (wormeyman) reported on `aquasock/redalert2-modern#4` at 2026-12-09T19:11:28Z, while confirming that the cherry-pick pushed at `0722c4a` passes on his machine, that **a locked Plasma Wayland session stalls every game instance at the `window` milestone with 0 frames run**, because the compositor stops drawing for a locked screen. He noted it is not check-specific -- the plain skirmish test fails the same way -- so it reads exactly like a build regression. The same comment confirms the cherry-pick did what it claimed: `tests/lan_pair.py` played 18000 frames with 0 CRC differences between Alpha (18000) and Bravo (18011), Bravo opened the Sound dialog twice, and edge scroll measured 8.6 to 13.0 pixels a frame in the network game against 13.0 in the skirmish, where before the fix his machine got 13.0 against 8.0 and failed -- so the skirmish baseline really does run at 1024x768 now, which is the effect the fix was for. `.ai/core-reference.md` gained **`HOST-010`** with its index line and routing row, recorded as `SOURCED` rather than `VERIFIED`: it is the reporter's observation on his own Wayland desktop and has not been reproduced here, and this project's Linux machines run X11 (`XDG_SESSION_TYPE=x11`, `DISPLAY=:0.0`, no `WAYLAND_DISPLAY`), so the record says so and names the tell that distinguishes a lock from a regression -- a stall at `window`, the last milestone before any frame, hitting every instance started while the screen is locked. It also carries the "how to recognise it" line this file asks of records, so a future reader checks for a lock screen before suspecting the build. `docs/PLAYING.md` gained the same fact in its Linux known-issue bullet, in player terms (unlock and start again) and stating that X11 is what has been tested. The owner's decision was to record it and not to adopt Wayland: "i honestly dont want to test it either". Reference consistency was checked by script after the change: 46 records, 46 index lines, 44 routing rows, no dangling id, no duplicate, and `last_reviewed` moved to 2026-12-09. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 51, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

Nothing follows from this record. Still open from entry 51: the mouse-thread crash is undiagnosed and its candidate fix in `port/src/ddraw_dsound.cpp` is uncommitted and unproven; ctest `yr-native-original-layouts` needs `${ra2_original_layouts_target}` in its command so it checks what the Linux build generates; and the release decision entry 45 deferred is still unmade.

#### Files Modified:

- docs/PLAYING.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 53 COMMIT Unreleased 2026-12-09T12:54:37-07:00

#### Coming From:

Unreleased bbb9af4

#### Purpose:

Answer the owner's question whether this port could run on a Raspberry Pi 5, and record the answer so the analysis is not redone.

#### Outcome:

`.ai/core-reference.md` gained **`HOST-011`**, an `INFERRED` record of whether an aarch64 Linux build is feasible, with its index line and routing row. What the tree was inspected for, and what it showed: the game **already compiles and plays on arm64** -- the Mac and iPhone builds set `CMAKE_OSX_ARCHITECTURES arm64` -- and the port contains **no inline assembly and no SIMD intrinsics**; a search for `__asm__`, `asm(`, `_mm_`, SSE, MMX and NEON over `port/`, `ra2/glue/` and `yr/glue/` found none, and the files named `rb_asm_draw.cpp` and `yr_asm.cpp` are portable C++ rewrites of the original's assembly routines, not assembly. aarch64 Linux is LP64, the same data model as x86_64 Linux and arm64 macOS, which is what `TOOL-005` records as load-bearing, so the conversions and pointer widths the port already handles stay correct. **The obstacles are in the build tooling, not the game:** `tools/original_layouts.py` sets `TRIPLES['linux64']` to `-target x86_64-pc-linux-gnu` and that is what `--target linux` resolves to, and `yr/combined.cmake` passes the Darwin-only `-arch arm64`; the first is the generator that produces the save layouts, so it is load-bearing after the work of core-log entry 51. Two documented toolchain problems would **not** arise, because `TOOL-001` and `TOOL-009` are explicitly x86_64 problems, and `tools/link_closure.py` already lists `ld-linux-aarch64.so.1`. The record also states the risk is speed rather than correctness: HD vehicles is CPU-bound software blitting measured at 5.25 to 11.2 ms a picture on an i7-14700F, which a Pi 5's four Cortex-A76 cores may not meet at 2x and probably will not at 3x, while the base game needs only about 0.25 GB/s at 1920x1080 against the Pi 5's roughly 10 GB/s. **Nothing was built or measured:** there is no cross toolchain, no aarch64 sysroot under `/usr/aarch64-linux-gnu` and no `clang` on PATH on this machine, so the record is `INFERRED` from the build files and says so in its verification, with the performance expectation flagged as extrapolation rather than benchmark. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 52, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

Nothing follows unless the owner pursues the hardware: the work would be an `aarch64-linux-gnu` triple in `tools/original_layouts.py`, the ELF path for the one-game link, and then a native build on a Pi. Still open and more urgent: the mouse-thread crash is undiagnosed and its candidate fix in `port/src/ddraw_dsound.cpp` is uncommitted and unproven, and ctest `yr-native-original-layouts` needs `${ra2_original_layouts_target}` in its command so it checks what the Linux build actually generates.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 54 COMMIT Unreleased 2026-12-09T13:39:10-07:00

#### Coming From:

Unreleased 9030b74

#### Purpose:

Commit the DirectDraw lock-contract fix on its own merits, having established that it does not address the crash it was written for, and record what the automated suite can and cannot say about the owner's crash.

#### Outcome:

`port/src/ddraw_dsound.cpp`'s `Lock` now fails a lock on a surface with no pixel buffer as `DDERR_SURFACELOST` instead of answering `DD_OK`. That is a real contract violation on its own: `describe()` sets `lpSurface` from `pixels.data()`, which is null for an empty buffer, so a lock with a NULL rect returned `DD_OK` with a null base and `DSurface::Lock` handed callers null plus a pixel offset -- a small non-null address no blit would refuse. **It does not fix the owner's crash, and the entry says so rather than implying otherwise.** The evidence against it is decisive and comes from the guard's own log line: `lock on an empty ... surface refused` has fired **zero times** in every run measured -- three played sessions (including one that saved and loaded), the eleven-test gameplay suite below, and `yr-native-window-resize`, which deliberately parks the cursor on window edges. Had the buffer been empty at lock time the refusal would fire constantly, so the faulting surface was almost certainly freed after the lock and before the blit, which a guard in `Lock` cannot catch. The crash therefore **remains open and undiagnosed**. **The suite, run to be sure nothing else moved:** eleven gameplay-weighted YR tests, 9 passed and 2 failed. Passed were `yr-native-skirmish-smoke`, `yr-native-window-resize`, `yr-native-save`, `yr-native-hd-vehicles`, `yr-native-combat`, `yr-native-standins`, `yr-native-standins-triggers`, `yr-native-save-dialog` and `yr-native-movie-list`. The two failures are pre-existing and not from this work: `yr-native-pause-screen` reports `backdrop lit in 89.3% of tiles` against a 90% threshold, the same number entry 17 recorded as pre-existing and the same failure Eric J reports at 87% on his machine; and `yr-native-controls` fails its queue-five and double-click checks in every configuration tried, guarded or not. **An earlier claim of this agent's is withdrawn:** I told the owner the guard perturbed `yr-native-controls`, on the strength of an A/B run. The guard's refusal path never executes, so it cannot change behaviour, and those differences were run-to-run variance -- the right-click check depends on which unit sits under the cursor and the skirmish spawns units in different places each run. After the comment was reworded the build was rebuilt and `yr-native-skirmish-smoke` and `yr-native-save` re-passed. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 53, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The crash needs a different instrument, not another guard: the fault is a `memcpy` reading from a small non-null address on the mouse thread in `WWMouseClass::Save_Background`, the surface is most likely freed between the lock and the blit, and what would settle it is catching the free rather than the empty lock -- for example a quit-time or `mprotect`-based watch on the cursor's save buffer (`field_44`), or a build with the surface allocator instrumented. Reproducing it at all is the first obstacle: scripted input cannot, because the mouse thread reads the physical cursor through `GetCursorPos`, so it needs the owner at the keyboard. Still open elsewhere: ctest `yr-native-original-layouts` needs `${ra2_original_layouts_target}` so it checks what the Linux build generates, the owner's pre-fix saves are unreadable and can be deleted, and the release decision entry 45 deferred is unmade.

#### Files Modified:

- port/src/ddraw_dsound.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: FAIL

---

## 55 COMMIT Unreleased 2026-12-09T13:47:05-07:00

#### Coming From:

Unreleased 6939e13

#### Purpose:

Answer the owner's three questions about the Linux launcher -- whether it is Eric's, whether he has one, and how a player picks a game and points it at their game data -- and log what the answers exposed rather than changing it, because the launcher and the packaging are Eric J's lane (L8).

#### Outcome:

`.ai/core-reference.md` gained **`HOST-012`**, `VERIFIED`, with its index line and routing row; the reference was re-audited afterwards and holds 48 records with 48 index lines, 46 routing rows, no dangling or duplicate ids. **What was established.** There is no separate launcher program: `ra2yr-native`, the thin host, *is* the launcher, and its Linux implementation is Eric's -- `memfd_create` plus `dlopen("/proc/self/fd/<n>")`, `/proc/self/exe`, `DT_FINI_ARRAY` for an ended engine's exit handlers, and the XDG settings path -- copied in byte-identical, which was re-confirmed by diffing our copy against `wormeyman/linux-native`'s. A player picks the game with `--game=ra2|yr`, with the main menu's toggle (labelled "Play Yuri's Revenge" or "Play Red Alert 2", which ends the running game through its own Exit Game and starts the other engine on the same window without its movies), or not at all, because the choice is persisted as `game=` and used on the next start. Game data comes from `--data-dir` or `RA2_DATA_DIR`, one folder for both games. **Then the run, which found the documentation wrong.** `docs/PLAYING.md:159` says there is no first-start prompt on Linux and that `--data-dir` must be given every time. The picker exists and works: with `--app` and `RA2_NATIVE_SETUP_ANSWERS` answering the dialog, the app log shows `app: dialog "Choose the folder where Red Alert 2 is installed ..." -> Choose Folder...`, then `app: folder chosen: /home/vash/Games/.yrcombined`, then `app: game folder ... game.exe ...`, and the settings file gained `data_dir=`, so later starts need no `--data-dir`. It is unreachable on a plain launch because `launched_as_app()` is a hardcoded `return false` in `platform/linux/host_linux.cpp:54`, which makes `in_bundle()` false and `app_mode` false unless `--app` is passed. **Three defects were recorded and none were fixed.** The `.desktop` that `packaging/make_release_linux.sh` generates is `Exec=ra2yr-native --data-dir %f`: from a menu with nothing selected, `%f` expands to nothing, `--data-dir` takes no value, and the program prints only `one-game: engine 0: Red Alert 2` and exits 0 -- reproduced exactly, no window and no message; the line also names the binary with no path, so it works only if `ra2yr-native` is on `PATH`. The prompt says settings and saves are kept "in your Library" on Linux, because `kOwnFiles` falls to the `#else` branch of an `#if defined(_WIN32)`. And `kDefaultFolder` is `/Applications` for every non-Windows platform, which does not exist on Linux. **One side effect to own:** the app's log path is not overridable, so the verification runs appended to the owner's real `~/.local/state/RA2Native/logs/ra2-native.log`; the settings file was a throwaway and no other file of the owner's was touched. Two earlier attempts are worth recording because they are traps: a `--run-to` invocation refuses with `--run-to needs --data-dir or RA2_DATA_DIR` before app mode is ever reached, so it cannot be used to test the prompt, and a launch without `--app` exits 0 silently, which looks like a crash-free success rather than a missing prompt. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 54, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The three fixes are small and deliberately left undone: `--app` (and an absolute path, or a `Path=` entry) in the generated `Exec` line, and Linux values for `kDefaultFolder` and `kOwnFiles`. They sit in Eric's lane, so they want a note to him rather than a local change, unless the owner decides the desktop entry is ours to fix. `docs/PLAYING.md:159` should also be corrected once the decision is made, since it currently states the opposite of what the binary does. Still open from before: the mouse-thread use-after-free crash (entry 54), `yr-native-original-layouts` missing `${ra2_original_layouts_target}`, the owner's unreadable pre-fix saves, and the release decision entry 45 deferred.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 56 COMMIT Unreleased 2026-12-09T14:17:48-07:00

#### Coming From:

Unreleased 8259d36

#### Purpose:

Record what the owner's "frozen picture, game still playing" report actually was, with measurement, and correct three claims this session made about it without evidence.

#### Outcome:

The freeze is **the designed inactive-window behaviour, not a hang and not a crash**, and it was measured rather than argued. `port/src/user32.cpp`'s `ra2port_presents_held` returns true unconditionally when the window is inactive and a dialog is shown; the host therefore presents nothing, and the window keeps its last frame, which is what `user32.cpp:734`'s comment says it is for ("as an inactive Windows game keeps its last frame", so the menu does not flash black and buttonless while the game redraws it). Instrumented for the night with an environment-gated log (`RA2_NATIVE_PRESENT_LOG=1`: why presents are held, once a second) and an unconditional line on each `WM_ACTIVATEAPP` change, and watched with `RA2_NATIVE_PRESENT_COUNT=1` plus a 5-second sampler. The measured sequence: presents at 29.3 a second, then `app: inactive (WM_ACTIVATEAPP 0) dialogs shown 1` at 14:13:21, then 175 lines of `present: stuck: inactive with a menu` with presents frozen, then on a click `app: active (WM_ACTIVATEAPP 1)` and presents resumed, then `app: inactive ... dialogs shown 0`, presents again, and the mission's video played. So the owner's own description -- "the display keeps freezing", and later "that worked. it advanced to a menu" -- was accurate throughout, and the "rock solid" run did freeze; it froze at 14:13:21, immediately after the owner turned to the terminal, which is the moment a freeze is least likely to be noticed. Separately, the end-of-mission picture freeze the owner reported first is a **modal dialog loop**: the stack, captured with the preload shim and resolved with `addr2line`, is `PeekMessageA <- Peek_Windows_Message <- Windows_Message_Handler <- UI::Updated <- WWMessageBox::Process <- LoadOptionsClass::Dialog <- Game_Options_Dialog_Proc <- ... <- Windows_Message_Handler <- Game_Options_Dialog <- Ingame_Menu_Dialog <- Main_Game`, with `Windows_Message_Handler` present twice: a message box ran its own loop inside the game's, and `WWMessageBox::Process`'s `while (retval < 0) { if (UI::Updated()) break; }` never calls the host's frame callback, so `host: stats:` stops -- correctly, the game stopped advancing game frames. **Three claims this session made and withdrew**, all recorded because they were wrong in front of the owner: that the game was "hung" (it said so on the strength of `syscw +0` over 4 s, but Xlib writes through `writev`, which that counter does not include); that "the missing `host: layout:` line" was a defect (it is `log_layout`'s de-duplication of an identical line, host.cpp:415); and that the freeze "explains your original report" (it may, but the 13:56 event predates this instrumentation, so there is no `WM_ACTIVATEAPP` record for it and the link is unproven). **Two things recorded as open, neither fixed.** The inactive-with-menu early return has no time bound, where every other hold path expires after 800 to 1500 ms, so the port freezes where Windows would keep drawing an inactive window. And `pause_on_focus_loss = app` (host.cpp:3239) with `app` false on a plain Linux launch means the game keeps running while the picture is frozen and the owner cannot see it, which is the state that cost this session's ending menu. The owner's decision was to log and move on, so neither was changed; the instrumentation was kept because it is environment-gated and no check in `tests/`, `yr/tests/` or `ra2/tests/` matches the lines it writes. After the wording change the build was rebuilt and both engines relinked. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 55, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

If the inactive freeze ever needs changing, the two candidate fixes are named above: bound the hold, or pause on focus loss for plain launches too. Both want the owner's decision because the first reopens the menu-repaint defect the hold exists to prevent, and the second changes how every Linux player's game behaves. The mouse-thread segfault is still the open defect and now has a confirmed mechanism (entry 57).

#### Files Modified:

- port/src/user32.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---

## 57 COMMIT Unreleased 2026-12-09T14:29:58-07:00

#### Coming From:

Unreleased 17cbd9e

#### Purpose:

Fix the mouse-thread segfault at the point where a null surface base becomes a pointer, having established the mechanism by arithmetic rather than by guesswork.

#### Outcome:

**The mechanism is confirmed exactly.** `DSurface::Lock` (`vendor/ra2-decomp/src/dsurface.cpp:356`) ends `return(((char*)LockPtr) + point.Y * Stride() + point.X * Bytes_Per_Pixel());`, so a null `LockPtr` comes back as a small non-null address, and the owner's crash faulted reading `0xa3636`. The arithmetic is exact: `174 * 3840 + 539 * 2 = 669238 = 0xa3636`, where 3840 is the stride of a 1920-wide 16bpp surface and 174,539 are the cursor's own y and x. So the fault address is a null base plus the cursor's pixel offset, which is what the register dump said and what the mouse thread was doing. **The blit was never at fault:** `XSurface::Prep_For_Blit` returns false when `source.Lock(...)` gives null, so the game handles a missing buffer correctly; it cannot handle a null dressed up as an address. **The fix is in `yr/fixups.json` as lane P109**, a native text fixup that leaves the vendored tree untouched: `if (LockPtr == NULL) return(NULL);` before `BASECLASS::Lock()`, so both the outer and the already-locked path refuse. It is strictly safe -- a null `LockPtr` could only ever have produced a bogus address -- and the generator's unique-match check passed. **Why the earlier `ddraw` guard never fired is now explained:** the port's `Lock` (`port/src/ddraw_dsound.cpp`, lane P106) is only called when `LockCount == 0`, so a surface that empties while already locked reuses the cached `LockPtr` and never reaches the refusal at all. That is why this session measured zero firings across three played sessions and eleven checks, and it is recorded rather than glossed. **Verified:** the generated unit carries the fixup at `build/linux-one/gen-yr/units/dsurface.cpp:380`, both engines rebuilt, and five checks on the lock and blit paths passed -- `yr-native-skirmish-smoke` (75.38 s), `yr-native-save` (87.99 s), `yr-native-hd-vehicles` (110.79 s, 3x: 16,456 renders, 10,479 pixels shown), `yr-native-combat` (170.40 s) and `yr-native-standins` (120.38 s). `yr-save`'s four stages loaded `YRSAVE1.SAV`, `YRSAVE2.SAV` and the installed `ALL01UMD.sav` with no unmatched swizzle ids. **Not verified, and not claimed:** that this stops the owner's crash. The crash has never been reproduced on demand, because it needs physical cursor motion on the mouse thread, which scripted input cannot produce. The claim is only that the mechanism which produced a small non-null address can no longer produce one. `.ai/core-reference.md` gained `GAME-009` with its index line and routing row, recording the mechanism, both ends of the seam and the reason the `ddraw` guard was unreachable; the reference was re-audited and holds 49 records with 49 index lines, 47 routing rows, no dangling or duplicate ids. The owner's hunch that this is related to the frozen-picture report was also tested: the freeze is the designed inactive-window hold (entry 56), its stack has no blit in it at all, and no shared mechanism was found -- so the two are recorded as separate, and the hunch is not claimed as confirmed. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 56, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The crash needs one more night of real mouse work with the fix in place; if it recurs, the capture shim is already armed for it (`/tmp/crashcap/cap.so` with `RA2_CRASH_CAPTURE`) and the registers will say at once whether it is the same null-plus-offset or something new. Should it recur, the next instrument is an ASan build, which catches the free rather than waiting for the blit. Still open elsewhere: the inactive-window freeze has no time bound and `pause_on_focus_loss` is off on a plain Linux launch (both entry 56), `yr-native-original-layouts` omits `${ra2_original_layouts_target}`, and the release decision entry 45 deferred is unmade.

#### Files Modified:

- yr/fixups.json
- .ai/core-reference.md

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: FAIL

---

## 58 COMMIT Unreleased 2026-12-09T14:56:02-07:00

#### Coming From:

Unreleased c3d619e

#### Purpose:

Act on Eric J's PR #4 comment of 2026-12-09T21:20Z, which reported that two of `HOST-012`'s three Linux defects were already fixed on `wormeyman/linux-native`, and take the two that carry no behaviour change.

#### Outcome:

**All three of his claims were checked against his branch rather than taken on trust, and all three hold.** `platform/linux/host_linux.cpp:58` on `linux-native` reads `bool launched_as_app() { return !isatty(0) && getenv("RA2_NATIVE_FROM_TERMINAL") == nullptr; }`; `platform/sdl/app_mode.hpp` there has an `#elif defined(__linux__)` branch setting `kDefaultFolder` to `getenv("HOME")` and `kOwnFiles` to `in ~/.local/share/RA2Native`; and his `1402588` adds `${ra2_original_layouts_target}` to the `yr-native-original-layouts` ctest, which is the defect entry 55 recorded as open. **Two were taken, both with no behaviour change.** `platform/sdl/app_mode.hpp` gained his Linux branch, verified by running the picker: the app log now shows `settings and saved games are kept in ~/.local/share/RA2Native` where it said "in your Library". `yr/yr.cmake` now passes `${ra2_original_layouts_target}`, the variable `CMakeLists.txt:191` already sets to `--target linux --cxx=...`; measured before and after, the check went from `0 types, 0 ops, 189 problems` and a failure to **passing in 41.04 s**, and the build was rebuilt and relinked. The `#include <unistd.h>` that `getenv` needs on Linux is already reached through `main.cpp`'s includes. **The third was deliberately not taken.** `launched_as_app()` still returns a hardcoded `false` here, because his `!isatty(0)` heuristic changes when app mode is entered for every Linux desktop launch, and with it `pause_on_focus_loss = app` (host.cpp:3239) becomes true -- so every desktop launch would begin pausing on focus loss, which is a behaviour change that interacts with entry 56's freeze finding and wants the owner's decision rather than a quiet merge. There is also a test-surface risk: several checks spawn the binary with `stdin=subprocess.PIPE`, which is not a tty, so they would enter app mode; `--run-to`, `--skirmish` and `--smoke-test` are exempt at `main.cpp:402`, but that needs checking test by test before it lands. **A divergence to raise, not resolved here:** his `1402588` and this tree's `377bb1d` are two different fixes for the same YR layout problem. He reports that on `linux-native` the table already held all 3042 types "because this branch's fallback header tree is the right one", so the bug this tree hit did not exist there, and he fixed the `linux64` dump to use `-stdlib=libc++` (which `377bb1d` also does) plus the ctest target. Both now send the ctest target, so that part will not conflict; the header-tree difference will need reconciling whenever the two histories meet. `HOST-012`'s consequence was extended with this outcome rather than a new record being made, since it is the same facts. His other two points needed no action: he confirmed `0722c4a` passes on his machine (this session's cherry-pick, already done), and his `.desktop` guidance -- `--app` or no arguments, plus an absolute path or a `Path=` -- agrees with what `HOST-012` already records. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 57, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

`launched_as_app()` is the one item for the owner: take `!isatty(0)` (which also fixes the invisible-running-game half of entry 56 by turning on focus pause), take it with `RA2_NATIVE_FROM_TERMINAL` set in the checks, or leave it. Before it lands, the tests that spawn with `stdin=PIPE` and neither `--app` nor `--run-to` need auditing. The `.text` pin (`#6`) and this tree's layout divergence from `linux-native` are both with Eric and upstream now. **One more pre-existing failure was found while checking for regressions:** `yr-native-member-aliases` fails with `yr/data/member_aliases.tsv is not what the build gives; rerun the tool`, and it fails identically with this entry's changes stashed, so it is not from them -- it was not run in this session's earlier checks and its cause is not yet investigated.

#### Files Modified:

- platform/sdl/app_mode.hpp
- yr/yr.cmake
- .ai/core-reference.md

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 59 COMMIT Unreleased 2026-12-09T15:13:40-07:00

#### Coming From:

Unreleased 33d890d

#### Purpose:

Take the third of `HOST-012`'s Linux defects -- `launched_as_app()` -- after auditing the checks that the change could disturb, and with the owner's decision on the behaviour change it carries.

#### Outcome:

`platform/linux/host_linux.cpp`'s `launched_as_app()` is now Eric J's test, `!isatty(0) && getenv("RA2_NATIVE_FROM_TERMINAL") == nullptr`, replacing a hardcoded `false`, so a desktop launch (a .desktop entry, a menu, a file manager: no terminal on standard input) enters app mode and gets the first-run folder prompt without `--app`. **The behaviour change was named before it was taken and the owner decided on it:** app mode also sets `pause_on_focus_loss = app` (host.cpp:3239), so every Linux desktop launch now pauses when the window loses focus, where before the game ran on unseen behind a frozen picture -- the state entry 56 recorded. **Verified in all three modes rather than argued:** a pipe with no tty gave app mode (`app: logging to ...` present), a pipe with `RA2_NATIVE_FROM_TERMINAL=1` gave the terminal path (no `app:` line, `one-game: engine 0: Red Alert 2`), and a real tty allocated with `script -qec` gave the terminal path. The `RA2_NATIVE_FROM_TERMINAL` escape and its reason were written into the source comment, because a launch whose input is a pipe but which wants the terminal path otherwise has no way to say so. **The audit was the point of doing this slowly.** Standard input under ctest was measured, not assumed: a probe test reported `isatty(0) = False` and `fd0 -> pipe:[...]`, so the change would flip every check into app mode unless something exempted it. Of 75 harnesses, 7 pass no exempting flag; all 7 are harmless -- `ra2_frame_clock`, `yr_planning_click`, `ra2_planning_click` and `ra2_walls` drive the game through `ra2_step.py`, which starts it with `--run-to=never` (exempt at `main.cpp:402`), and `commander_place`, `commander_select` and `mapinfo_tables` launch a fake step server or nothing at all. Every harness that starts the real game passes `--run-to`, `--skirmish`, `--smoke-test` or `--app`. **A gap in the shared test environment was found and is recorded rather than papered over:** `tests/game_process.py` exports `TEST_ENV` to every launch, but 64 harnesses build their environment themselves (`env = dict(os.environ)`), so `TEST_ENV` is not the dependable mechanism the audit needed -- the flags above are, and they were checked per file. **Regression checks:** `yr-native-skirmish-smoke` (75.42 s), `yr-native-original-layouts` (41.44 s) and `yr-native-save` (87.98 s) pass. The RA2 step-server checks skip, as they did before this change, because no RA2 data dir is configured in this build. **`-DRB_DATA_DIR=/home/vash/Games/.yrcombined` was set in `build/linux-one`'s CMake cache to try those checks, and has been reverted to empty** at the owner's request; it is a build-directory setting and never a repository one. **That attempt also put a stray game window on the owner's screen:** `ra2_walls` hung at `t25352` with `click msg 0201 at 831,640: outside the menu, dropped` against the `build/linux-one/test-data` fixture, would not complete, and was killed; `ra2_walls` is not meaningful on this machine and was not run again. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 58, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

`HOST-012`'s three defects are now all closed on this tree, so what remains there is the `.desktop` in `packaging/make_release_linux.sh` (`--app` or no arguments, plus an absolute path or a `Path=`), which belongs with the tarball work Eric asked to keep out of PR #4. Still open: `yr-native-member-aliases` fails pre-existing (entry 58), the mouse-thread crash needs a played session with entry 57's fix in place, and the release decision entry 45 deferred is unmade.

#### Files Modified:

- platform/linux/host_linux.cpp
- .ai/core-reference.md

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

**Later the same day this change was reverted (`84fe0d4`)**: turning on `pause_on_focus_loss` for desktop launches added a second focus pause on top of the game's own `GameInFocus` handling, and the paused game never repainted, so the owner was left with an invisible menu that nothing could dismiss -- strictly worse than the problem it addressed. The audit findings above stand and are worth keeping: standard input under ctest is a pipe, seven harnesses pass no exempting flag (all harmless), and `TEST_ENV` does not reach the 64 harnesses that build their own environment.

---

## 60 COMMIT Unreleased 2026-12-09T16:26:00-07:00

#### Coming From:

Unreleased 84fe0d4

#### Purpose:

Fix the real cause of the owner's still picture -- `Restore_Surface` refusing every lock while the window is unfocused -- after an evening spent on three wrong explanations, and revert the commit that made it worse.

#### Outcome:

**One gate, three symptoms.** `Restore_Surface` (`vendor/ra2-decomp/src/dsurface.cpp:290`) starts `if (!WindowedMode && !GameInFocus) return(false);`, and `DSurface::Lock` starts `if (!Restore_Surface(this)) return(NULL);`. So in fullscreen, losing focus makes **every** lock return null, `Prep_For_Blit` gives up on a null buffer, and every blit is skipped -- while the simulation runs on, since audio, timers, input and the ESC menu need no lock. That is the owner's report exactly ("the game visuals just stop updating to the user"), and it is why the menu was audible but invisible, why a Bink movie stopped in `Draw_Frame`, and why the isometric terrain stopped first. The owner said all evening that it was one bug and that they had not changed focus; both were right, and this session spent hours contradicting them with a hang theory, a presentation-hold theory and a focus-pause regression, each wrong. **The fix is lane P110 in `yr/fixups.json`**: the gate is dropped. The original could afford it because losing focus also stopped the simulation; this port keeps it running, so the gate only ever hid a live game. The host presents regardless of focus (`present_now` checks `in_background`, not focus), so the surface is never lost and there is nothing to protect. **This was then overclaimed and is corrected here.** The owner said "working so far" after playing on the gate-removed build, and this entry wrote that up as a confirmation and set `User Test: PASS`. **The freeze recurred at least three times after that build** -- on a new Soviet campaign after a mission restart, again during play, and again in a windowed 1280x720 run -- and every one of them was the same still picture the owner had reported all evening. `yr-live24.log` still shows the dangling `zoom: in-play dialogs at` with no matching `end`, the same signature as the 13:56 freeze. **So dropping the `Restore_Surface` gate is not the fix for the owner's still-picture bug.** What it does address is narrower and real: while the window is unfocused in fullscreen, every lock returned null and nothing drew, so alt-tabbing away stopped the picture. Removing the gate stops that. But the owner's freeze happens while the game is focused and being played, and no gate was found that explains it. The gate removal is kept because it is correct on its own terms -- the host presents regardless of focus, so the gate only ever hid a live game -- not because it fixed the reported bug. **`8d19328` was reverted** (`84fe0d4`): it had turned on `pause_on_focus_loss` for the owner's launches, adding a second focus pause on top of the game's own `GameInFocus` handling, and the paused game never repainted, leaving an invisible menu that nothing could dismiss. The commit was well-intentioned -- it made the folder prompt reachable from a desktop launch -- and it is now out of the way. `launched_as_app()` is back to returning false. `.ai/core-reference.md` gained `GAME-010` with its index line and routing row; the reference was re-audited and holds 50 records with 50 index lines, 48 routing rows and no dangling or duplicate ids. **Two new defects were reported by the owner and are recorded, not fixed, because they are separate from this one.** First, clicking the minimap does not recentre the view in YR, though the same click works in Red Alert 2. Second, YR shows the plain desktop cursor instead of the game's own, which Red Alert 2 draws. Working the second from the code gives a firm deduction: `WWMouseClass::Capture_Mouse` calls `::ShowCursor(FALSE)` and sets the captured flag, and `Draw_Mouse` requires `Is_Captured()` -- so a locked-on-screen desktop cursor means **`Capture_Mouse` never ran in YR**, not that the drawing broke. Its callers are mostly guarded on the global mouse pointer (`DAT_00887640`), so the next thing to check is whether that global is bound to the YR object YR's `WinMain` creates (`yr/glue/wwmous_native.inc`). The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 59, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

`GameInFocus` gates more than `Restore_Surface` -- `ownrdraw.cpp`, `mainloop.cpp`, `score.cpp`, `vqa.cpp` and `egos.cpp` all consult it -- so if a still picture recurs, those are the next places to look, and `GAME-010` says to check `GameInFocus` first. The two new defects stand open: the minimap click (`RadarClass::RTacticalClass::Action` requires `Is_Radar_Tactical()` and a click inside `Map.RadarRect`, and logs under `RA2_NATIVE_MSG_LOG=1` would show whether the click reaches the game at all), and the missing YR cursor (`Capture_Mouse` never running; check `DAT_00887640`). Still open from before: `yr-native-member-aliases` fails pre-existing, the mouse-thread segfault is untested since entry 57, and the release decision entry 45 deferred is unmade.

#### Files Modified:

- yr/fixups.json
- .ai/core-reference.md

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: FAIL

---

## 61 COMMIT Unreleased 2026-12-10T01:55:00-07:00

#### Coming From:

Unreleased 554d973

#### Purpose:

Correct an overclaim in entry 60 and in `GAME-010`: the owner asked directly why the record said the still-picture bug had a fix, and it does not.

#### Outcome:

**Entry 60 and `GAME-010` claimed the still-picture bug was fixed. Both were wrong and are corrected in place.** Entry 60 took the owner's "working so far" as confirmation, wrote "the owner confirmed it works", and set `User Test: PASS`. `GAME-010` said it was "verified by ... the owner's played session". **The freeze recurred at least three times on that exact build**: on a new Soviet campaign after a mission restart ("it locked up after i restarted the mission"), again during play ("the screen paused again"), and again in a windowed 1280x720 run ("it froze the same"). `yr-live24.log` still shows the dangling `zoom: in-play dialogs at` with no matching `end`, the same signature as the 13:56 freeze. **What the `Restore_Surface` gate actually explains, and what it does not.** It explains one real thing: while the window is unfocused in fullscreen, every `Lock` returned null, so nothing drew, and alt-tabbing away stopped the picture. Dropping the gate (lane P110) stops that. It does **not** explain the owner's freeze, which happens while the game is focused and being played. The gate removal stays committed because it is correct on its own terms -- the host presents regardless of focus, so the gate only ever hid a live game -- not because it fixed the reported bug. **The still-picture bug is open and undiagnosed.** Entry 60's `User Test` is now FAIL, `GAME-010` carries a `revised:` note and a corrected index line, and its verification says plainly that the remedy was overclaimed. Two things this session should have done and did not: reproduced the freeze with the present trace (`RA2_NATIVE_PRESENT_TRACE`, built in `554d973`) before writing anything up, and treated "working so far" as a report from one session rather than as verification. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 60, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The still-picture bug needs the present trace data from a freeze, which is why `554d973` exists: `called=0` means the host stopped presenting, `called=N changed=0` means the game presents the same frame, and `held=1` or `in_background=1` means the host refused. Until that is captured, every explanation offered this session has been a guess dressed as a finding, and three of them were wrong.

#### Files Modified:

- .ai/core-reference.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: FAIL

---

## 62 COMMIT Unreleased 2026-12-10T02:25:00-07:00

#### Coming From:

Unreleased 389e41f

#### Purpose:

Hand this work to a fresh agent at the end of a long session, with the open defect, the instrument that is meant to diagnose it, and the traps that cost this session hours all stated plainly.

#### Outcome:

**State of the tree.** `main` is clean and pushed to `fork` (aquasock) at this commit; `origin` (meastes) is 59 commits behind and unrelated to any of tonight's work. Five commits landed tonight. `33d890d` gave the Linux folder picker its own strings and made `yr-native-original-layouts` pass the host's target. `8d19328` made a desktop launch enter app mode, and was **reverted** by `84fe0d4` because the pause it enabled left an invisible, undismissable menu. `9462159` cherry-picks Eric J's `08cb9bd` (authored by him, kept) so the member-alias tool stops stripping ELF names' leading underscore. `9ac5cce` fixes what his commit did not: the same function split `nm -A` output on `": "`, and GNU binutils writes no space there, so every symbol's object path was empty and the run died with `IsADirectoryError`; both spellings are accepted now and `yr-native-member-aliases` **passes in 21.2 s**, where it had never passed on Linux. `b863bbc` drops the `GameInFocus` gate in `Restore_Surface` (`yr/fixups.json` lane P110). `554d973` adds `RA2_NATIVE_PRESENT_TRACE`. **The open defect, and it is the one that matters.** YR's picture stops updating mid-game while the game itself stays alive: music continues, input works, ESC brings up the menu and the game pauses, but nothing reaches the screen and the menu cannot be seen, so the player cannot click Resume. The owner has hit it maybe a dozen times, in fullscreen and in a windowed 1280x720 window, in campaigns and after mission restarts. **It is not fixed.** `b863bbc` was believed to fix it, `389e41f` withdrew that claim, and `yr-live24.log` shows the freeze still happening afterwards with the same `zoom: in-play dialogs at` with no matching `end`. **What the session established about it, in descending confidence.** (1) The game is alive when frozen -- confirmed repeatedly, and by the owner's played reports. (2) In one traced run the log stopped dead on `app: inactive (WM_ACTIVATEAPP 0)`, which is `Main_Loop`'s own `while (!GameInFocus) Sleep(500)` gate (`mainloop.cpp:435`): a campaign pauses when the window loses focus, faithfully, and that alone freezes the picture for as long as focus is away. (3) **Not established:** whether the owner's freeze happens while the window is *focused*. The owner says it does, and reports refocusing does not always recover it, which points at a second cause on top of (2). **The instrument and its history.** `554d973` logs once a second: `called` (presents asked for), `changed` (content differed), `texture` (a re-present with no new pixels), `game`/`frames` (the game's own Main_Loop count), `pitch`, `in_background`, `held`. **Its first version was wrong and that matters for anyone reading the old logs:** it hashed only the first 64 KiB of the surface, which at 2560 pitch is 25 of 720 rows -- 3.5% of the picture -- so any "changed=0" stretch in `yr-live27.log` is worthless. The rebuilt version samples 32 rows across the full height and adds `frames`. **That rebuild is the uncommitted change this entry carries**, and the next agent should start by relaunching with it: `LD_PRELOAD=/tmp/crashcap/cap.so RA2_CRASH_CAPTURE=/tmp/crash-<n>.txt RA2_NATIVE_PRESENT_TRACE=1 ./build/linux-one/ra2yr-native --data-dir /home/vash/Games/.yrcombined --game=yr`. The answer wanted is one line: whether `frames` keeps advancing while `changed` stays 0 (game running, drawing stale), or both go to 0 (game blocked). **Traps that cost hours, all of them this session's own.** The crash shim `/tmp/crashcap/cap.so` arms a handler on **every** signal 1-31 and calls `_exit`, so `kill -USR1 <pid>` **kills the game**; it was used twice on a live session without warning the owner, which was wrong. `ptrace_scope=1` and `perf_event_paranoid=4` block gdb and perf, and `sudo` is blocked by no-new-privs. `syscw` in `/proc/<pid>/io` does **not** count `writev`, so it does not measure Xlib output -- it was used once to claim "not drawing" and that claim was false. `log_layout` de-duplicates identical lines, so an absent `host: layout:` line means "unchanged", not "never applied". An `--run-to` invocation refuses with `--run-to needs --data-dir` before app mode is reached, so it cannot be used to test the first-run prompt. A save loading failure aborts with `SIGFPE` raised deliberately in `ra2port_swizzle_done` (`port/src/run_progress.cpp`) when any swizzled pointer is unmatched, so an `SAV` with 8 unmatched fields is a clean abort, not a corrupt crash. **Four wrong theories, recorded so they are not re-derived:** that the game was hung (it was alive); that a presentation hold explained it (`ra2port_presents_held` does hold indefinitely while inactive with a dialog shown, and that is real but was not the cause); that the owner's pause-on-focus regression explained it (that regression was real, mine, and is reverted); that the `GameInFocus` gate explained it (real, fixed, but not this bug). The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 61, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

**One: diagnose the still-picture bug with the corrected trace.** Launch as above, have the owner play, and read `frames` against `changed` at the freeze. That single comparison decides between "the game stopped advancing" and "the game advances and drawing is stale", which have different fixes. **Two: the missing YR cursor**, with a concrete hypothesis -- `WWMouseClass::Capture_Mouse` calls `::ShowCursor(FALSE)` and `Draw_Mouse` requires `Is_Captured()`, so a visible desktop cursor means capture never ran; check whether `DAT_00887640` is bound to the mouse YR's `WinMain` creates (`yr/glue/wwmous_native.inc`). **Three: the minimap click** does not recentre in YR: `RadarClass::RTacticalClass::Action` needs `Is_Radar_Tactical()` and a click inside `Map.RadarRect`, and returns silently otherwise; run with `RA2_NATIVE_MSG_LOG=1` to see whether the click reaches the game at all. **Four: the mouse-thread segfault** (`GAME-009`, fixed in `yr/fixups.json` P109 and `ddraw` P106 as a null-base-plus-offset) has **not been observed once** since the fix, so it is untested, not proved. **Five: the packaging `.desktop`** is still `Exec=ra2yr-native --data-dir %f`, which does nothing from a menu; `HOST-012` records the fix and Eric agrees on it; it belongs with the tarball work he asked to keep out of PR #4. **Six: a reply to Eric is drafted but unposted** at `/home/vash/ra2-evidence/pr4-reply-nm-and-focus.md`, covering the GNU-nm finding above. **Owner decisions still open:** the release (entry 45), and whether to delete `/home/vash/Games/.yrcombined/corrupt-saves-quarantine/` (15 saves moved there tonight, none deleted).

#### Files Modified:

- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: FAIL

---

## 63 COMMIT Unreleased 2026-12-10T23:10:00-07:00

#### Coming From:

Unreleased c9dc10b

#### Purpose:

Fix the YR minimap, which took no click at all, and record the still-picture freeze honestly as open with the GPU stack eliminated and a leak named as the owner's next test.

#### Outcome:

**The minimap is fixed, and the root cause was a decompilation artefact.** `RadarClass::One_Time` (gamemd.exe `0x00652CF0`) writes the radar's clickable rectangle through a raw pointer alias: `mov 0x11f4(%esi),%eax; mov %eax,0xb04a20`, then `0xb04a24`, `0xb04a28` and `movl $0xdf,0xb04a30`. `RadarClass::RadarButton` is at `0x00B04A10`; its `X` is at `+0x0C`, `Y`/`Width`/`Height` at `+0x10`/`+0x14`/`+0x18`, and `Flags` at `+0x20` (read from the header's member order), so those four stores **are** the gadget's geometry and flags. The decompiler read that memory as two unrelated globals -- a `Rect DAT_00B04A20` and an `int DAT_00B04A30` -- neither of which anything reads, so in the port the stores landed on dead storage and the gadget kept its constructor's zeros. `GadgetClass::Extract_Gadget_At` builds `Rect(X, Y, Width, Height)` and tests `Is_Point_Within`; a zero-area rectangle holds no point, so no press, release or hover on the radar ever reached `RTacticalClass::Action`: no click to recentre, no right-click order, no hover. The fix is one `yr/fixups.json` row restoring the original's four stores to the gadget itself, with `X` left to `Reposition_Sidebar`, which already sets it with the widescreen sidebar offset (`Yr_Sidebar_X`) -- setting it in `One_Time` too would drop that offset. **The owner confirmed it in play: "the minimap seems to be working now."** Red Alert 2 was never affected because its rebuild tree sets the fields by name (`src/radar.cpp` `One_Time`), which is why the earlier note that the same click works in RA2 was an accurate observation and not a mystery. **The still-picture freeze is NOT fixed and stays open.** What this session established by measurement: with the window focused the game's loop advances at 31.2 frames/s while the window's pixels are byte-identical over three seconds, captured twice on the correct window at its exact geometry (938x1046 at 977,29, and 1920x1080 fullscreen) -- so the game simulates and the picture is stale, which matches the owner's "I heard my units get attacked". Three causes are now **eliminated**, each by a test rather than an argument: (1) **the GPU stack** -- a software-render build (`-DRA2_NATIVE_SOFTWARE_RENDER=ON`, SDL's `software` renderer confirmed in the log) freezes identically, which removes GLX, the NVIDIA driver, vsync and the swap chain from the picture; (2) **the present path failing** -- `SDL_CreateTexture`, `SDL_UpdateTexture` and `SDL_RenderPresent` were all made to check and log their results, and a real freeze produced **zero** `present:` lines, so none of them is reporting failure; (3) **the focus desynchronisation** -- a guard that tells the game it is active again when the window is focused and the game disagrees never fired during the owner's freezes, because the window really was unfocused at those moments (`focused=0`). **A hole in this session's own evidence is recorded rather than hidden:** an earlier headless run was called proof that the freeze needs a real window, but it ran 60 s (~3,700 frames) while the owner's freeze needs ~20 minutes (~37,000 frames at 31.2 a second), so it proved nothing about the freeze at all and the claim was withdrawn. **The owner's new hypothesis, and the plan for it:** a leak, because it recurs after about the same amount of play every time; a fixed-interval failure is what a slowly exhausted resource looks like, and RSS was flat only because the process was parked while unfocused when it was sampled. The owner has a test for it. **Two other corrections this session made to its own work.** Diagnostics were added to the present path, to the host's frame hook and to the port's activation state, and all of them were **reverted** before this commit except a one-line startup log naming the renderer, so the tree carries the minimap fix and the software-render option and no probes. And a mid-session error is recorded: a frame-dump comparison reported "3,110 identical frames" that were in fact zero-byte files after the run filled `/tmp` with 7.4 GB of every-present dumps; the files were deleted and the check re-run properly with sampling. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 62, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

**One: the leak test, which is the owner's and is next.** Sample `VmRSS` and `VmSize` from `/proc/<pid>/status` across a full played session rather than while the window is unfocused, and watch for a monotonic climb that reaches a limit near the ~20-minute mark; a leak that ends in a failed allocation would show as a silent stop of drawing while the loop continues. **Two: if no leak is found,** the remaining suspects are the windowing layer below SDL's X11 backend and the compositor (`xfwm4` is running; `_NET_WM_CM_S0` is not detected on the root, so compositing is off), and the next test is a bare `Xephyr`/second display so the freeze can be reproduced without touching the desktop. **Three: the missing YR cursor** remains open with its hypothesis unchanged (`WWMouseClass::Capture_Mouse` calls `::ShowCursor(FALSE)` and `Draw_Mouse` requires `Is_Captured()`, so a visible desktop cursor means capture never ran; check whether `DAT_00887640` is bound to the mouse YR's `WinMain` creates, `yr/glue/wwmous_native.inc`). **Four: an AST-based sweep for the phantom-alias class of decompilation bug** -- globals that the decompiled code writes but never reads are the signature found in the minimap, and a lexical scan was too loose to trust (it flagged 500+ adjacent globals and counted each definition as a read), so it needs a real parser before any list can be believed. **Five: the packaging `.desktop`** still reads `Exec=ra2yr-native --data-dir %f` and does nothing from a menu (HOST-012). **Owner decisions still open:** the release (entry 45), and whether to delete `/home/vash/Games/.yrcombined/corrupt-saves-quarantine/`.

#### Files Modified:

- yr/fixups.json
- platform/sdl/host.cpp
- CMakeLists.txt

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: FAIL

---

## 64 COMMIT Unreleased 2026-12-10T23:55:00-07:00

#### Coming From:

Unreleased 9cfcdf1

#### Purpose:

Record a night of measurement on the still-picture freeze that eliminated four causes and produced one untested lead, and hand the work to a fresh agent with the traps this session fell into stated plainly.

#### Outcome:

**The freeze is still open, and this entry is a handoff, not a fix.** What was measured with a real window: the game's loop advances at 31.2 frames/s while the window is not repainted, which matches the owner's report that units keep fighting and are heard dying while the picture is stale. **Four causes are now eliminated by test, not argument.** (1) **The GPU stack:** a software-render build (`-DRA2_NATIVE_SOFTWARE_RENDER=ON`, `host: renderer "software"` in the log) freezes identically, so GLX, the NVIDIA driver (`libGLX_nvidia.so.595.112.07`), vsync and the swap chain are all out. (2) **The present path:** `SDL_CreateTexture`, `SDL_UpdateTexture` and `SDL_RenderPresent` were all changed to check and log their results, and a real freeze logged **zero** `present:` lines -- none of them reports failure. Those changes were reverted after the test and are not in this commit. (3) **The focus desynchronisation:** a guard that re-activates the game when the window is focused and the game disagrees never fired during a real freeze, because the window genuinely was unfocused at those moments. (4) **A memory leak:** RSS in a 16-minute windowed soak moved 246 MB -> 256 MB and then **dropped 3.3 MB when the scenario was reloaded** (heap 125732 kB -> 122448 kB); a leak does not give memory back. The growth is allocator behaviour tied to activity, ~1.4 kB/s idle and ~12 kB/s while panning, and it plateaus as soon as input stops. **The one variable never varied, and it is the lead:** every automated run this session passed `-noaudio`, and every one of the owner's real sessions has audio playing. The 15-minute automated soak that survived past the usual freeze point was also silent. **The proposed test, not yet run:** one windowed soak with audio enabled (`--game-args='-CD.'`, no `-noaudio`), ~35 minutes, the same 23-tank orders and a once-a-minute sample of picture, RSS and frame rate; walled off from the owner's play so nobody has to sit through it. **A failed reproduction line is recorded so it is not repeated.** A headless soak (`SDL_VIDEODRIVER=dummy` and `offscreen`) shows the hash frozen for minutes while the loop ticks at 32 fps, which looks like the bug and is not: the **simulation** is paused there too. `RA2_NATIVE_ORDERS="+150 hunt; ... list"` sampled 197 units three times and **0 of 197 changed position**, so the headless state is a paused game, a different state from the owner's. Nothing can be reproduced headless; a real window is required and the units must be seen to move before any hash reading is trusted. **Four of this session's own measurements were wrong in the same way -- believing a signal without validating it -- and all four are withdrawn.** The present trace's hash sampled only the first 512 bytes of each row, so on a 1280-wide picture it never saw the sidebar, minimap or command bar on the right, and reported `changed=0` about a picture that was partly live; it now samples 32 rows x 32 columns across the full width and height, and **that fix is this commit**. A window capture was read as proof of a frozen picture when it was the owner's terminal sitting **on top** of the game window with no compositor running, so the game was merely occluded. A frame-dump comparison reported "3,110 identical frames" that were zero-byte files after the run filled `/tmp` with 7.4 GB of every-present dumps. And an earlier 60-second headless run was used to claim the freeze needs a real window, when the owner's freeze needs ~37,000 frames -- the claim happened to be right for a different reason and the run proved nothing. **Traps for the next agent.** The owner's freeze needs ~20 minutes of focused play at 31.2 frames/s, and asking them to reproduce it again is a real cost -- build automated soaks instead. `ptrace_scope=1` and `perf_event_paranoid` block gdb and perf, `sudo` is blocked by no-new-privs, and `/proc/<pid>/mem` is refused, so a live process cannot be attached. `xfwm4` is running but `_NET_WM_CM_S0` is absent, so there is **no compositor**: a window behind another is genuinely occluded on screen and any screen-region capture will show the wrong thing unless the game is raised first. `RA2_NATIVE_IGNORE_FOCUS=1` is what makes an unattended soak keep simulating while unfocused. A save loads headless through `--load-save=<file>` (YR's `LoadOptionsClass::Load` fixup), and `RA2_NATIVE_ORDERS` needs `select * all` (three words) to select every fighting vehicle -- `select *` alone is a syntax error that silently yields "no unit". The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 63, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

**One: the audio soak, which is the whole point of this handoff.** Run `./build/linux-one/ra2yr-native --data-dir /home/vash/Games/.yrcombined --load-save=SAVE1002.SAV --run-to=never --run-seconds=2100 --write-dir=<scratch> --game-args='-CD.'` windowed with `RA2_NATIVE_IGNORE_FOCUS=1` and `RA2_NATIVE_ORDERS="+150/600 select * all; +180/600 go 2 0; +480/600 go -2 0"` (23 tanks, short hops so nothing is aggroed), sampling `RA2_NATIVE_PRESENT_TRACE` and RSS once a minute. **Validate first that the units actually move** -- `+200 go 4 0; +400 list; +800 list` and compare positions -- because a paused headless game looks exactly like a freeze. If it freezes with audio, bisect the audio path (`port/src/ddraw_dsound.cpp`: the mixer thread's `mixer_mutex`, `attach`/`detach` around `~SoundBuffer`, and `SoundBuffer::Lock` returning a pointer into `data`, which the mixer reads on another thread). If it survives 35 minutes, audio is out too and the remaining suspect is the windowing layer below SDL's X11 backend. **Two: the missing YR cursor** is still open with its hypothesis unchanged (`WWMouseClass::Capture_Mouse` calls `::ShowCursor(FALSE)` and `Draw_Mouse` requires `Is_Captured()`, so a visible desktop cursor means capture never ran; check `DAT_00887640` in `yr/glue/wwmous_native.inc`). **Three: an AST-based sweep for the phantom-alias class of decompilation bug** found in the minimap (entry 63) -- a lexical scan was too loose to trust. **Four: the packaging `.desktop`** still reads `Exec=ra2yr-native --data-dir %f` and does nothing from a menu (HOST-012). **Owner decisions still open:** the release (entry 45), and whether to delete `/home/vash/Games/.yrcombined/corrupt-saves-quarantine/`. **State of the tree:** `main` is clean at this commit and pushed to `fork` (aquasock); `origin` (meastes) untouched. The minimap fix (entry 63) is in and confirmed working by the owner. No instrumentation from this session remains in the tree.

#### Files Modified:

- platform/sdl/host.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: FAIL

---

## 65 COMMIT Unreleased 2026-12-10T11:33:10-07:00

#### Coming From:

Unreleased f6ee243

#### Purpose:

Withdraw the "missing YR cursor" defect that entries 63 and 64 list as open, on the owner's report that the game's own cursor works and that the desktop cursor was seen at a freeze.

#### Outcome:

**The cursor is not broken, and the earlier reading of the symptom was wrong.** The owner reports that in Yuri's Revenge the pointer works in play and on the minimap and has for as long as they can recall, and that the Ubuntu desktop cursor was seen at the moment the picture froze -- which is where the "missing YR cursor" came from. Entry 63 listed it as one of two new defects and entry 64 carried it into its Next Steps as open, with a hypothesis that `WWMouseClass::Capture_Mouse` never ran, so that `DAT_00887640` was not bound to the mouse YR's `WinMain` creates, and `yr/glue/wwmous_native.inc` as the place to look. That hypothesis was never tested, and the symptom it was written for does not occur in normal play, so it is withdrawn rather than left standing as work for a future agent. The port's own code reads the same way rather than against it: the host hides the system cursor through `SDL_HideCursor` whenever the game holds the mouse (`set_relative_cursor` in `platform/sdl/host.cpp:2492`, wired into the `ra2port::Host` struct at 3167), so a visible desktop pointer is a state the game has to leave the captured state to reach, not the default a failed capture would produce; the game also draws its own cursor into the picture, which is what `HOST-003` rests on. What the sighting does contribute is a second, independent tell for the freeze itself, and it is an inference rather than a measurement: when the picture stops, the game's own cursor stops being redrawn into the frame, so the pointer the player is left looking at is the desktop's, which is how the owner came to notice it and which dates the observation to a freeze rather than to a session of play. Nothing about the freeze's trace work changes. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 64, and it lists no `.ai/` path under Files Modified. One stamping note is recorded rather than repaired: this entry's timestamp is the machine's real clock, and entries 63 and 64 are stamped later in the same day than the commits that carry them, which is an error in settled history and is left as written.

#### Next Steps:

Nothing follows for the cursor, and no one should spend time on `DAT_00887640` or `yr/glue/wwmous_native.inc` on its account. The still-picture freeze stays open and unchanged by this entry: the audio soak entry 64 proposes is still the variable never varied, and the lead a played session can test in minutes is the in-play dialog lifecycle -- `Yr_Dialog_Screen` (`yr/glue/yr_map_zoom.cpp`) rewrites the screen size and calls `Relayout_Interface_Art`, which frees and rebuilds the interface art on every in-play dialog open and close, and the freeze logs carry an `in-play dialogs at` with no matching `end`. The minimap was fixed in entry 63 and confirmed in play; the AST-based sweep for the phantom-alias decompiler bug class the minimap exposed is still unstarted.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 66 COMMIT Unreleased 2026-12-10T12:39:40-07:00

#### Coming From:

Unreleased 5bc7937

#### Purpose:

Resolve the Soviet campaign's failure at the first mission transition, which the owner met in play and which turned out to be a missing disc rather than a port defect.

#### Outcome:

**The cause was the game data, not the code: the Soviet disc was never ripped, and the Soviet campaign lives on it.** The owner played the Red Alert 2 Soviet campaign in an instrumented session and won mission 1, at which point the chain hit `scenario.cpp:921` with `Read_Scenario_INI` returning false, raised `TXT_UNABLE_READ_SCENARIO`, dropped to the main menu and stopped advancing (`game=` frozen at 16033, presents down to 0.1 a second, no dialog). A first hypothesis was tested and wrongly dismissed: `maps02.mix`, listed in `GAME-002` as a file the Soviet disc carries, was absent from the installation, and an A/B of `--load-save` runs with it present and absent both passed, so the file was called irrelevant and left in place. That test was invalid -- a save carries its own scenario state and never calls `Read_Scenario_INI`, so it cannot exercise the path that fails -- and the dismissal is withdrawn here. Checking the discs settled it: every root mix the installation holds matches the Allied disc byte for byte (`maps01.mix` 3,823,604, `movies01.mix` 357,481,664, `multi.mix` 18,666,588, `theme.mix` 76,862,662, `wdt.mix` 6,181,704), and the only files unique to the Soviet disc are `maps02.mix` (3,170,324) and `movies02.mix` (304,170,688), neither of which had ever been extracted; the folder was assembled from the Allied disc's `Game1.CAB` and root mixes alone. Scanning the map bodies inside the two archives shows the split, with `maps01.mix` carrying the Allied briefings A03, A09 and A12 alongside the Soviet first mission, and `maps02.mix` carrying the Soviet briefings S03 and S05 to S08 and S10 to S12. Verified on the path that actually fails, using the `ra2_routes.py --route chain` route, which had never been run on Linux and which starts a new campaign through the menus and force-wins each mission in turn: without `maps02.mix` it reports `force-end: win at frame 100 in SOV01T.MAP` and then stalls on dialogs with only mission 1 won, and with the file present it wins `SOV01T SOV02T SOV03U SOV04S SOV05U SOV06T SOV07S SOV08U SOV09U SOV10T SOV11S SOV12S` in order, returns to the main menu and exits 0; the Allied half of the same route passes too, `ALL01T` through `ALL12S` in order and exit 0, so both campaigns have now been chained end to end on Linux for the first time. Both files were extracted from the owner's own `RA2/Soviet Disk.iso` and installed (`maps02.mix` SHA-256 `8ff61284f726a67760563c7a278c9034ff44baa5ca86a6790eddeb273301b11f`, `movies02.mix` SHA-256 `e0e13c34b1b8299b9198317a...`), leaving the folder complete against both discs. `docs/PLAYING.md` gained an "Assembling the folder by hand from the two discs" subsection under section 2, listing what each disc contributes and stating the failure without `maps02.mix` and its cause, because the document had no from-ISO assembly list at all and assumed a Windows installer; the `movies02.mix` half of that paragraph is the disc's own pairing rather than a tested claim, since every MIX header in the installation is Blowfish-encrypted and the film names could not be resolved without playing a Soviet cinematic. Two things are recorded rather than acted on. No code changed in this cycle, so nothing here is a port fix. And Eric J's reply to the freeze lead narrows it: his crashing session logged three `zoom: in-play dialogs at` lines with three matching `end` lines, so a balanced dialog lifecycle does not by itself precede trouble, and the unmatched `at` in this tree's freeze logs is more likely the moment of the freeze than its cause, which is consistent with entries 60 and 61 where the ESC menu was audible but never drawn; he has no picture freeze on his machine yet. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 65, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The owner should play past a Soviet mission win on the completed folder to confirm the transition by hand, since the chain check wins missions by force-end and the owner's own path is what failed. The still-picture freeze is unchanged and unclaimed by this entry: the audio soak entry 64 proposes is still the variable never varied, and the in-play dialog lead is now weaker rather than stronger after Eric's balanced logs, so it should be treated as a timestamp for a freeze and not an explanation of one. Worth having on record for the next data question: `GAME-002` already carried the fact that the Soviet disc holds `maps02.mix`, so the information existed and was not applied when the folder was assembled; the new `docs/PLAYING.md` subsection is what closes that gap for a player.

#### Files Modified:

- docs/PLAYING.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: NOT RUN

---

## 67 COMMIT Unreleased 2026-12-10T13:08:20-07:00

#### Coming From:

Unreleased e08915f

#### Purpose:

Hand the project to a fresh agent after a session that set a new baseline for the campaigns, corrected two of this thread's own claims, and left the still-picture freeze as the one defect that matters.

#### Outcome:

**State of the tree.** `main` is clean at this commit and pushed to `fork` (aquasock); `origin` (meastes) sits 82 commits behind at `fd085ba` and carries none of this work. PR #4's head is `e427290`, which is Eric J's copy of our `9ac5cce`. No code changed in this cycle, so the two builds in the tree are current: `build/linux/ra2-native` (Dec 9) and `build/linux-one/ra2yr-native` with `ra2-engine.so` and `yr-engine.so` (Dec 10 00:02), with no source newer than the engines. **All four campaign chains now pass on Linux, which had never been true.** Red Alert 2's Soviet chain wins `SOV01T` through `SOV12S` in order and its Allied chain wins `ALL01T` through `ALL12S` in order, both through `ra2/tests/ra2_routes.py --route chain --side allied|soviet`, each returning to the main menu with exit 0. Yuri's Revenge's allied chain wins `ALL01UMD ALL02UMD ALL03UMD ALL04DMD ALL05UMD ALL06UMD ALL07SMD` and its soviet chain wins `SOV01UMD SOV02SMD SOV03UMD SOV04DMD SOV05UMD SOV06LMD SOV07TMD`, through `yr/tests/yr_campaign_chain.py`, each with the ending, the credits run and the main menu back, exit 0; that route had never been run on Linux either. YR needed no data fix, because every YR campaign map is inside `ra2md.mix`, which the installation already had; RA2 needed `maps02.mix` from the Soviet disc, as entry 66 records. **There is no Yuri campaign, and this is settled from the shipped data rather than from memory.** `ra2md.mix`'s `[Battles]` lists `1=ALL1` and `2=SOV1` and then a block headed "everything below this line should be removed before the game ships. These are temporary campaigns to assist us in debugging" holding `ALL02`-`ALL07` and `SOV02`-`SOV07`; only `[ALL1]` and `[SOV1]` carry data, both with `Scenario=` naming `ALL01umd.MAP` or `SOV01umd.MAP` and an empty `FinalMovie`. A hunt for campaign map names across every mix in the installation returns `ALL01`-`ALL07umd` and `SOV01`-`SOV07umd` and nothing else, and the only `YURI` strings in the rules are the Yuri infantry unit and the Yuri Clone. The campaign dialog confirms it from the other side: in the YR run its two emblem statics are control 1770 (`0x6EA`, Allied) at y=58 and control 1772 (`0x6EC`, Soviet) at y=364, with no `0x6EB`, which is Red Alert 2's boot-camp slot and which YR removed. Yuri is a faction for skirmish and multiplayer, not a third campaign; a Yuri campaign is a mod. **The instrumentation and the traps, for whoever picks this up.** A played session is started with `build/linux-one/ra2yr-native --game=ra2 --data-dir /home/vash/Games/.yrcombined` under `setsid` with standard input from `/dev/null` so it takes PPID 1 and nothing of the agent's can reap it, and `RA2_NATIVE_PRESENT_TRACE=1 RA2_NATIVE_FPS_LOG=1 RA2_NATIVE_PRESENT_COUNT=1 RA2_NATIVE_CRASH_TRACE=1 RA2_NATIVE_LOG_STDERR=1`; `/home/vash/ra2-evidence/freeze-watch.sh <pid> <game.log> <out-dir>` then samples RSS, threads and CPU and the last trace line once a minute and photographs the window every second sample. The two RA2 sessions this thread recorded are kept at `/home/vash/ra2-evidence/ra2-freeze-20261210-110832/game.log` and `/home/vash/ra2-evidence/ra2-run2-20261210-112358/game.log`; the four chain runs' logs were written under `/tmp` and are disposable, so re-run the routes rather than looking for them. Five traps cost time this session and are each worth avoiding: a `--load-save` run does not exercise `Read_Scenario_INI` and cannot test a campaign transition, which is how an earlier entry came to dismiss `maps02.mix` wrongly; the clicked routes assume 1024x768 game pixels, so they sit at the menu with 0 frames against an installation whose own INI says anything else, and the fix is `ra2/tools/ra2_test_data.py --data-dir <install> --out <folder> --screen 1024x768`; both route harnesses delete their `--work` folder at start, so a redirected log must live outside it; `DebugString` compiles to an empty inline function without `_DEBUG`, so the game's own error text, including the scenario name in "Unable to read scenario", is built and thrown away and cannot be recovered from a log; and `ptrace_scope` is 1 with sudo blocked by the no-new-privs flag, so `gdb -p` cannot attach to a running game and a backtrace has to come from launching it under gdb or from the port's own handler. Every MIX header in the installation is Blowfish-encrypted while the bodies are plaintext, so a mix's contents can be read by scanning bodies but not by walking its index without the key. **The freeze is where it was, with one lead weakened.** Four causes are eliminated by test, not argument: the GPU stack, the present path, a focus desynchronisation, and a memory leak. The audio variable has still never been varied in an automated run. The in-play dialog lead is now weaker: Eric J's crashing session logged three `zoom: in-play dialogs at` lines with three matching `end` lines, so a balanced dialog lifecycle does not by itself precede trouble, and the unmatched `at` in this tree's freeze logs is more likely the moment of the freeze -- consistent with entries 60 and 61, where the ESC menu was audible and never drawn -- than its cause. He has not seen the picture freeze on his machine at all. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 66, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

**The freeze, and nothing else should displace it.** The audio soak entry 64 proposed is still the one variable never varied: a windowed run with sound at `--data-dir /home/vash/Games/.yrcombined`, `RA2_NATIVE_IGNORE_FOCUS=1`, orders that keep units moving, sampling the present trace and RSS once a minute for about 35 minutes, with the units' motion validated first because a paused headless game looks exactly like a freeze. If it survives, the remaining suspect is the windowing layer below SDL's X11 backend and the next test is a bare second display. **Then the mouse-thread crash**, which Eric J has now reproduced independently on `linux-native` a few seconds after an in-play dialog closed, on the same stack as `GAME-009`; P109 is in our tree and unproven, and his play build now prints the fault address, so the question to him is whether a recurrence faults on a small null-plus-offset address or on a plausible heap one, the second meaning use-after-free and wanting AddressSanitizer as the instrument rather than another guard. **Then the phantom-alias sweep**: the minimap was a decompilation artefact where the original wrote one object through two phantom globals the port never read, and a lexical scan was too loose to trust, so the sweep needs a real parser before any list from it can be believed. **Three items belong to us rather than to Eric:** he is taking P103, the P104 pointer-width row and the minimap fix from `9cfcdf1` into his local play build only and says plainly they are ours to send upstream, so those want either a commit on our `main` offered to `meastes`, or a PR of their own; the `.desktop` that `packaging/make_release_linux.sh` generates still reads `Exec=ra2yr-native --data-dir %f` and does nothing from a menu (`HOST-012`); and the port never posts `WM_LBUTTONDBLCLK`, so double-clicking a save in the Load dialog does nothing (`WIN32-002`, left unfixed at the owner's direction). **Known and deliberately not fixed**, so nobody re-derives them as new: at render scale 2 the shell lays its menus out at 1x inside a 2x screen and no window mapping can place them (`HOST-009`, owner declined, `enh_zoomgestures=off` is the workaround), and `hd_vehicles.py`'s time budget has no platform gate although its own docstring names the Mac only. **Two pre-existing test failures** that are not regressions: `yr-native-pause-screen` reports the backdrop lit in 89.3% of tiles against a 90% threshold, and `yr-native-controls` fails its queue-five and double-click checks in every configuration tried. **Owner decisions still open:** the release in entry 45 (fork or upstream, which version, whether the Linux artifact rides a `0.1.4` tag; nothing is tagged, published or staged) and whether to delete `/home/vash/Games/.yrcombined/corrupt-saves-quarantine/`. **Also unfinished and worth a session:** the local branch `linux-native-aquasock` (`4cc95f5`) holds 35 unpushed commits that were read but not retired, and `docs/linux-port-notes.md` should be taken from it before that branch goes; and entries 63 and 64 carry timestamps later in the same day than the commits that hold them, an error in settled history that entry 65 records rather than repaired. The installation itself is now complete against both discs, with `maps02.mix` and `movies02.mix` added from the owner's own Soviet disc, so a Soviet mission win should be confirmed by hand on the next play session.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 68 COMMIT Unreleased 2026-12-10T14:31:30-07:00

#### Coming From:

Unreleased 782cea9

#### Purpose:

Record the owner's hands-on confirmation that the Soviet campaign now carries past its first mission on the completed installation, which is the one step the forced-win chain could not stand in for.

#### Outcome:

**The owner played the Soviet campaign on the folder assembled in entry 66, continued past the mission that had previously failed, made a save and exited, and reports it passing.** This closes the hand-played gap entry 66 and entry 67 both left open, where the transition had only been proven by a chain check that force-wins each mission rather than finishing one through its own triggers. The run was an ordinary instrumented session, `build/linux-one/ra2yr-native --game=ra2 --data-dir /home/vash/Games/.yrcombined` under `setsid` with standard input from `/dev/null`, with audio playing on PipeWire at 44100 Hz stereo rather than the `-noaudio` the automated routes use, and with the present trace, the frame-rate log, the present count and the crash trace all on. Read from the session's own log at `/home/vash/ra2-evidence/ra2-play-20261210-141906/game.log` rather than taken from the report alone: the game ran 14,755 Main_Loop frames, the last three frame-rate samples read 31.2, 31.2 and 5.9 frames a second with the final slow one spanning the 18.58 seconds from the last play sample to the exit, and the exit path is the clean one, `host: released for the next engine (window kept)` then `one-game: Red Alert 2 ended (0)`, so nothing faulted and nothing was reaped. The save is real and in the original's format: `SAVE04D5.SAV`, 1,139,200 bytes, written at 14:29 beside an updated `SOV02T.sav`, both beginning `d0 cf 11 e0 a1 b1 1a e1`, the OLE compound-file signature `DATA-002` records. **The freeze did not occur in this session, and the instrument was armed for it.** Of the 623 present-trace samples the run produced, none showed the state the defect is defined by: no sample had the game's frame counter advancing while the picture stood still (`changed=0` with `frames>0`), and no sample had the host asked for a present and answering nothing (`called=0`) while a game ran. That is a negative result for one session of played Red Alert 2 with sound, not a refutation of the defect: every freeze the owner has caught so far has been in Yuri's Revenge and most of them long into a session, and this run is the first time Red Alert 2 has been played past a mission transition with the trace armed. It does add to the pattern entries 63 and 64 began, that no YR freeze has ever been reported in Red Alert 2. Nothing in this cycle changed a repository file. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 67, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

The Soviet campaign is playable and saves on the completed installation, so nothing more is owed here. The still-picture freeze remains the open defect and this session narrows rather than closes it: the untested variable is still audio, and the run that would settle it is entry 64's soak in the game the owner has actually seen freeze, Yuri's Revenge, windowed, with sound, for long enough to pass the point where it has happened before. If that soaks clean, the remaining suspect is the windowing layer below SDL's X11 backend and the next instrument is a bare second display. Also still open and unchanged: the mouse-thread crash (`GAME-009`), whose fix P109 is in the tree and unproven, with Eric J now able to print the fault address on a recurrence; the phantom-alias sweep for the decompiler bug class the minimap exposed; and the three items entry 67 lists as ours to send upstream, P103, P104 and the minimap fix.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: PASS

---

## 69 COMMIT Unreleased 2026-12-10T20:44:40-07:00

#### Coming From:

Unreleased 091cc35

#### Purpose:

Revise `HOST-009` after a retest showed the render-scale menu defect no longer reproduces, and record the night's measurements on the still-picture freeze.

#### Outcome:

**`HOST-009` is withdrawn: at render scale 2 the menus place correctly, and the thing that was read as a layout fault is this port's own Menu fill.** Retested on 2026-12-10 with the Trackpad and wheel zoom enhancement on, windowed 1280x720 at a 1280x720 mode, Menu fill on blurred backdrop, and the Options page opened by the owner by hand rather than driven by a script. A pixel scan of the window dump puts the 800x600 panel at **x 240..1039, y 60..659**, every label and control inside it, which is exactly the bounds upstream's maintainer measured on the Mac at the same window and mode (reported on `meastes/redalert2-modern#5`, 2026-12-11T02:28Z: `lit x 240..1039, y 60..659`). The arithmetic shows why: `update_layout_scaled` derives `nominal_w = (2392-168)/2+168 = 1280` and `nominal_h = (1408-32)/2+32 = 720`, sets `scale = 1.0`, and builds the picture rect from `pic_w`/`pic_h` -- a 2392x1408 rect centred on the window; the shell centres its 800x600 menu inside that scaled screen at picture (796,404)-(1596,1004), and the window shows the middle slice (columns 556..1836, rows 344..1064), which maps to 240,60-1040,660. **So building the rect from the scaled screen is what puts the menu in the right place, and the record's 2026-12-08 reading of it as the cause was backwards.** What lit the region to the left of the panel, which the upstream maintainer could not explain from his Mac, is `enh_menufill=backdrop` drawing a dim blurred copy of the screen behind it (`host: menu fill blurred backdrop`); upstream 0.1.3 does not draw that, so the same window shows nothing there. The record, its fast-lookup line and its routing row were revised in place, and two consequences are recorded: `enh_zoomgestures=off` is not needed for readable menus, and a future "black to the left of the menu" report at render scale 2 should be checked against Menu fill before the layout code is suspected. One measurement artefact is recorded so it is not mistaken for a fault: the capture is 1122 wide rather than 1280 because the window hung 163 px past the right edge of the 1920-wide screen, so the outer columns were off-screen; the panel's own bounds sit well inside that. **The night's freeze work reached its first real stack and narrowed the defect without closing it.** gdb ran the game from start-up, which needs no ptrace, so `ptrace_scope=1` did not block it, and an interrupt at a live freeze gave the main thread as `wait_until` <- `Sync_Delay` <- `Main_Loop` <- `yr_native_main_loop` <- `Main_Game` <- `WinMain`: asleep in its own frame limiter, with no deadlock and no fault. **686 game frames (about 22 seconds) had run with no present at all** -- the last trace line named frame 11984 and `ra2port_last_frame()` at the interrupt read 12670 -- so the simulation was healthy and the picture had stopped being drawn. The gate that does exactly that is `Main_Loop`'s `if (SpecialDialog == SDLG_NONE && GameInFocus) { ... Map.Render(); }`: with either condition false the frame completes, `Sync_Delay` paces it, and nothing is drawn or unlocked, so no present happens. That is the still picture over a live game, and it also explains the audible-but-invisible menu reports. **Three earlier hypotheses were eliminated by measurement rather than argument.** The memory-leak idea does not fit: RSS rose 176 MB to 359 MB across the intro movies and then sat at 318,848 kB unchanged for the whole 22 seconds before the freeze, and in a later 2-hour run it plateaued at 255,208 kB, so nothing was climbing when drawing stopped. The in-play dialog lead is contradicted by the owner's own logs, where every `zoom: in-play dialogs at` had its `end` and the freeze came with no ESC pressed. The focus pause is not the trigger either: the freezing run had both `RA2_NATIVE_IGNORE_FOCUS=1` and `RA2_NATIVE_FOCUS_PAUSE=0` set. **Two incidental defects were found and are worth fixing on their own.** `--run-to` forces `SDL_AUDIO_DRIVER=dummy` (`platform/sdl/main.cpp:452`, `setenv` with an overwrite flag of 0), so every automated run that claimed to exercise audio was mixing into a silent dummy with no device threads -- a false premise in entry 64's soak plan, though the code is deliberate and documented. And the game's own volume sliders never reach the port's mixer: `SoundVolume`, `VoiceVolume` and `ScoreVolume` at `0.000000` left the mixed output's peak at 22,912 against 23,303 with the owner's normal values, so a player who mutes the game in its Options page still gets full-scale audio. **The night's negative results, for whoever continues.** A 35-minute YR soak with real PipeWire audio routed to a null sink froze not at all (2088 samples, 0 stale, 0 refused presents), and a 2-hour YR soak did the same (7,027 samples, 7,006 advancing, 0 stale, 0 refused, 3 in-play dialog cycles balanced, RSS 130 MB -> 255 MB with one allocation step and then flat). A 49-minute played YR session under gdb also did not freeze. The one thing every freezing session tonight had in common and every clean one did not is that the freezing ones played the intro movies and the in-game briefing, which every automated route skips through `[Intro] Play=no`, a save, or `-noaudio`; that correlation is recorded as an observation and not a cause. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 68, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

**The freeze now has one question worth asking and it needs no new code: print `GameInFocus`, `SpecialDialog` and `Scen->HoldCount` at a freeze.** gdb can read all three by name from the engine's symbols, and the setup is written down and working (`/home/vash/ra2-evidence/yr-gdb-vars.sh`): normal play, windowed, both focus flags off, movies not skipped, then interrupt on the owner's signal. A non-zero `SpecialDialog` would name the invisible-menu path outright; a false `GameInFocus` would point at focus handling despite `IGNORE_FOCUS`; both nominal would put the fault after `Map.Render`, in the unlock and present seam. **The movie correlation deserves the next cheap test**, since it is the only separator the evidence offers: one automated YR run that plays the intro movies in full and then a mission, with the trace armed, would either reproduce the freeze without a human at the keyboard or eliminate the movies as the trigger. **Then the two incidental defects:** the Options volumes not reaching the mixer, which makes the mute control a lie, and a note in `docs/PLAYING.md` that an automated run's audio is a dummy unless the driver is named. **Ours to send upstream, unchanged from entry 67:** P103, the P104 pointer-width row and the minimap fix, which Eric J has asked us to submit rather than carry. **Upstream moved to `v0.1.4-preview` (`368c8f6`) while this session ran**, and one commit in it matters here: `872c773` forgets the save pointer-id table at each load and refuses a save that announces one id for two objects, which is plausibly the SIGFPE Eric J reported in `SwizzleManagerClass::Reset` -- and which in this tree is our own deliberate `raise(SIGFPE)` in `ra2port_swizzle_done` rather than the game dying. Taking that fix is a code change and needs its own cycle. Still open and unmade: the release decision (entry 45), and whether to delete `/home/vash/Games/.yrcombined/corrupt-saves-quarantine/`.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: NOT RUN

---

## 70 COMMIT Unreleased 2026-12-10T22:14:10-07:00

#### Coming From:

Unreleased 8561179

#### Purpose:

Take upstream's save-pointer-id fix from v0.1.4, which this tree branched off before it existed, and verify it on Linux.

#### Outcome:

**Upstream's `872c773` is in, with one file resolved by hand and everything else auto-merged.** The fix is a save-loading correctness change: the address-to-swizzle-id table lived for the whole process, so a save gave each address a fresh id, a later load in the same run noted the loaded save's ids (from the same 0x10000000 range) for the new objects while the old addresses kept theirs, and a new object that took an old address was written with an id another object also had; loading such a save gave pointers objects of the wrong class and the game died (`LayerClass::Sort` through a `TeamClass` vtable on the owner's iPhone checkpoint). Now the ids are forgotten when an original save's CONTENTS is opened for reading (`port/src/storage.cpp` calls `ra2port_original_load_begins`), an id announced by two objects is counted and its pointers left NULL by `ra2port_original_swizzle_pointer` in both games' `Process_Tables` rows, and `Load_Game` fails on such a save so the load dialog shows its own "Error loading game" instead of the game faulting. Four of the six files differ from upstream's pre-image in this tree (`original_save.cpp`, `storage.cpp`, `yr/fixups.json`, `mainloop_native.inc`), and five of those six auto-merged; `yr/fixups.json` conflicted as a whole file because this tree indents it with two spaces where upstream uses one, so it was resolved by hand: the two Y10 rows were edited in place and the two new `saveload.cpp` rows inserted, with our formatting kept and the diff coming out as 18 insertions against 2 deletions rather than a reformat. **Verified by building both games and running the routes the fix exists for.** `build/linux` and `build/linux-one` both configure and build clean (`ra2_aliases: 32 function aliases`, `yr_data: 1591 globals with 528 loaded from gamemd.exe`, `3042 types and 24086 ops with 0 problems`), and the changed rows are in the generated units: `ra2port_original_swizzle_pointer` and `ra2port_original_load_refused` each appear in `build/linux/gen/units/swizzle.cpp` and `saveload.cpp` and in their `gen-yr` twins. `ra2/tests/ra2_routes.py --route reload` passes: a save, a load of it and a second save in one process, with the second save loading with no id announced twice -- the condition upstream says failed before the fix -- and the constructed ambiguous save (`RA2_NATIVE_TEST_DUPLICATE_ID`) refused rather than crashing, the log carrying `load: refused: 1 ids announced by two objects` and the load dialog reporting `resume: could not load RBOLD.SAV`. Regressions on the save paths pass: `--route save` (12,256 frames) and `yr/tests/yr_save_roundtrip.py` ("saved at frame 500, loaded, saved after the load, loaded again; the installed game's ALL01UMD.sav loaded and played"). **One gap found upstream and not fixed:** its commit message and `docs/regressions.md` both name `ctest ra2-native-reload`, but no `add_test` for that name exists anywhere in `origin/main`; the route is reachable only through `ra2/tests/ra2_routes.py --route reload`, which is how it was run here. **One thing not established:** that this is what Eric J's `SIGFPE` in `SwizzleManagerClass::Reset` was. The mechanism is the same region and the commit is plausibly the answer, but his stack has not been reproduced here and the SIGFPE he saw is this port's own deliberate `raise(SIGFPE)` in `ra2port_swizzle_done`, not the game faulting, so the two are not yet the same fact. This branch is `take-save-id-fix`, one commit on `8561179`, not yet merged to `main`. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 69, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

**Merge this branch to `main` and push**, then run the wider save family (`resave`, `combatsave`, and `yr-native-save-dialog`) against it, since only `reload`, `save` and the YR round trip were run here. **Ask Eric J for the stack and the save** he offered: if his SIGFPE is followed by `load: refused: N ids announced by two objects` then this fix already answers it, and if it is preceded by `swizzle: N unmatched fields` it is a different fault and wants its own look. **The independent gap:** upstream documents a `ra2-native-reload` ctest that does not exist in their tree, so either they register it elsewhere or the documentation is ahead of the build; worth raising rather than quietly adding, since the naming is theirs. **Still open from entry 69, unchanged:** the freeze itself (the gdb state-variable capture is written and has not fired), the movie correlation as the next cheap test, the two audio defects (Options volumes not reaching the mixer, and `--run-to`'s dummy driver), our open PRs #6 and #8, and the release decision.

#### Files Modified:

- port/src/original_save.cpp
- port/src/storage.cpp
- ra2/fixups.json
- ra2/glue/mainloop_native.inc
- ra2/tests/ra2_routes.py
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: NOT RUN

---

## 71 COMMIT Unreleased 2026-12-10T22:36:20-07:00

#### Coming From:

Unreleased f03c887

#### Purpose:

Hand the project to a fresh agent at the end of a session that closed two long-standing records, took an upstream fix, opened our first pull request against upstream, and captured the still-picture freeze's stack for the first time.

#### Outcome:

**State of the tree.** `main` is clean at this commit and pushed to `fork` (aquasock); `origin` (meastes) has meanwhile published `v0.1.4-preview` (`368c8f6`), so `main` is 86 ahead and 4 behind, and the four commits it lacks are `872c773` (now taken by hand, entry 70), `41f22b0`, `5318d31` and the version bump. `build/linux` and `build/linux-one` are both current and were rebuilt under entry 70, so `ra2-native`, `yr-native`, `ra2-engine.so` and `yr-engine.so` all carry tonight's change; nothing is running, no gdb is attached, and the `ra2silent` null sink the soaks used has been unloaded. `pr/yr-movie-list-and-minimap` (`f38517e`) lives in the worktree at `/tmp/pr-upstream` because upstream PR #8 is open from it. Branches still present: `linux-native-aquosock` (`4cc95f5`, 35 unpushed commits from the earlier lineage, entry 67 says take `docs/linux-port-notes.md` from it before retiring) and `yr-text-hash` (`67cbc41`, the branch behind upstream PR #6). Two stashes remain from the stutter investigation. **Two records changed and one was withdrawn.** `HOST-009` is no longer a KNOWN BUG: at render scale 2 the 800x600 menu lands at exactly x 240..1039, y 60..659, matching upstream's Mac measurement, and the arithmetic says the picture rect built from `pic_w` is what places it correctly; the light to the left of the panel that looked like a layout fault is this port's own Menu fill blurred backdrop. The record, its lookup line and its routing row were revised, and the diagnosis that `pic_w` was the cause is explicitly withdrawn. **The freeze was captured for the first time.** gdb run from start-up (which needs no ptrace, so `ptrace_scope=1` does not block it) interrupted at a live freeze gave the main thread as `wait_until` <- `Sync_Delay` <- `Main_Loop` <- `yr_native_main_loop` <- `Main_Game` <- `WinMain`: asleep in its own frame limiter, not deadlocked and not faulted, while **686 game frames and about 22 seconds had passed with no present at all** (last trace line frame 11984, `ra2port_last_frame()` 12670). The gate that produces exactly that is `Main_Loop`'s `if (SpecialDialog == SDLG_NONE && GameInFocus) { ... Map.Render(); }`: with either false the frame completes, `Sync_Delay` paces it, and nothing is drawn or unlocked. Three hypotheses were eliminated by measurement rather than argument -- a leak (RSS rose across the movies then sat at 318,848 kB unchanged for the whole 22 seconds, and 255,208 kB flat in a later 2-hour run), the in-play dialog (the owner's logs show every `at` with its `end`, and the freeze came with no ESC pressed), and the focus pause (the freezing run had both `RA2_NATIVE_IGNORE_FOCUS=1` and `RA2_NATIVE_FOCUS_PAUSE=0`). **Several negative results are now on record.** A 35-minute YR soak with real PipeWire audio froze not at all (2,088 samples, 0 stale, 0 refused presents); a 2-hour YR soak likewise (7,027 samples, 7,006 advancing, 0 stale, 0 refused, 3 in-play dialog cycles balanced, RSS 130 MB -> 255 MB with one allocation step and then flat); a 49-minute played YR session under gdb likewise. Eric J's independent 89.6-minute soak on his machine also did not freeze. **The one separator the evidence offers** is that every freezing session tonight played the intro movies and the in-game briefing, which every automated route skips through `[Intro] Play=no`, a save, or `-noaudio`; that is recorded as an observation, not a cause, and it is the cheapest untested lead. **What went upstream.** PR #8 (`aquasock:pr/yr-movie-list-and-minimap` -> `meastes:main`) carries four YR fixes: the owner-draw list boxes that painted no rows because `GetUpdateRect` never reports a region, the pointer-width rows that made pressing a movie crash, the `MovieUnlockableInfo` record arrays that were declared and never defined so the list was empty, and the minimap whose click gadget was never sized because the decompiler invented two phantom globals. Six fixup rows, one test and its registration, +255 lines; the branch was built and each row verified to match its vendored source once, but it has not been run on Windows or macOS and the PR body says so. Also open: PR #6 (our `.text`-pin fix, still needed -- upstream still pins `.text` to a hash no disc pressing carries) and the reply on issue #5 standing behind the `HOST-009` withdrawal. **Two audio defects were found and are not fixed.** `--run-to` forces `SDL_AUDIO_DRIVER=dummy` (`platform/sdl/main.cpp:452`, `setenv` overwrite flag 0), so an automated run that claims to test audio has no device unless the driver is named -- the code is deliberate and its comment says so, but entry 64's soak plan did not account for it. And the game's own volume sliders never reach the port's mixer: all three at `0.000000` left the mixed peak at 22,912 against 23,303 at the owner's normal values, so muting in the Options page still plays at full scale. **One upstream gap found:** its commit message and `docs/regressions.md` both name `ctest ra2-native-reload`, but no `add_test` for that name exists anywhere in `origin/main`; the route is reachable only through `ra2/tests/ra2_routes.py --route reload`. The core-syntax audit was performed: `.ai/core.md` was not changed, this entry carries the six canonical sections in order ending with `---`, its number follows entry 70, and it lists no `.ai/` path under Files Modified.

#### Next Steps:

**The freeze, and the cheapest test is the movie correlation.** One automated YR run that plays the intro movies in full and then a mission, with the present trace armed and no human at the keyboard, would either reproduce it without a player or eliminate the films as the trigger; every automated attempt so far has skipped them. **If it does reproduce, the state variables are ready:** `/home/vash/ra2-evidence/yr-gdb-vars.sh` runs the game from start-up under gdb, normal play, windowed, both focus flags off, movies not skipped, and on an interrupt prints `GameInFocus`, `SpecialDialog`, `Scen->HoldCount`, `Scen->IsGamePaused`, `Scen->PauseTimer` and `ra2port_last_frame()` before every thread's stack. All three symbols are readable by name from the engine. A non-zero `SpecialDialog` names the invisible-menu path outright; a false `GameInFocus` points at focus handling despite `IGNORE_FOCUS`; both nominal puts the fault after `Map.Render`, in the unlock-and-present seam. **What to know before running any game here:** the machine is X11 with `ptrace_scope=1` and sudo blocked, so `gdb -p` cannot attach to a running game and a backtrace must come from launching under gdb; `core_pattern` is apport with `ulimit -c 0`, so no core is written; the game's own volumes do not silence it, so silence it by loading a null sink and `pactl move-sink-input` (SDL ignores `PULSE_SINK`); automated routes assume 1024x768 game pixels, so use `ra2/tools/ra2_test_data.py --screen 1024x768`; both route harnesses delete their `--work` folder, so redirect logs outside it; and `DebugString` compiles to an empty inline without `_DEBUG`, so the game's own error text is never printed. **Ours to answer:** Eric J offered the stack and the save for his `SIGFPE` in `SwizzleManagerClass::Reset`; entry 70's fix is plausibly the answer but that is not established, and the question to ask him is whether `load: refused: N ids announced by two objects` appears after it. **Not run against entry 70:** `--route resave`, `--route combatsave` and `yr-native-save-dialog`, so the save family is only partly regressed. **Housekeeping:** merge `main` with `origin` when convenient (86 ahead, 4 behind, and the 4 include the version bump), and note that entries 63 and 64 carry timestamps later in the same day than the commits that hold them, which entry 65 records rather than repaired. **Owner decisions still open:** the release (entry 45, now further complicated by upstream's `v0.1.4-preview`), and whether to delete `/home/vash/Games/.yrcombined/corrupt-saves-quarantine/` (25 MB, 15 saves). **Gaps left unfixed and recorded:** the missing `WM_LBUTTONDBLCLK` (`WIN32-002`), the `.desktop` `Exec` line (`HOST-012`), our P109 and P110 lanes (excluded from PR #8 for good reason), upstream's `menu_zoom` ctest which we lack, and the phantom-alias sweep the minimap pointed at.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 72 COMMIT Unreleased 2026-12-11T12:23:13-07:00

#### Coming From:

Unreleased e725135

#### Purpose:

Fix the YR save load that fails with SIGFPE on a 64-bit build, which wormeyman reported as meastes/redalert2-modern#10 while this session was resuming.

#### Outcome:

The YR tree swizzled a 4-byte member as a pointer, and the fix is the twin of a row Red Alert 2 has carried since 2026-12-08. `ObjectClass::Load` swizzles five fields and the fourth is `AbstractClass::unknown_18`, which `vendor/ra2-decomp/include/abstract.h:52` declares `int` with `LONG RefCount` immediately after it. Disassembling `gamemd.exe` at `0x005F5E80` shows the original lea's `+0x18` as a pointer, the fourth of `Next` `+0x30`, `Tag` `+0x34`, `AttachedBomb` `+0x38` and `Parachute` `+0x88`, so the slot is pointer-sized in the original and the decompiler typed it `int`; natively the member sits at `+0x28` with `RefCount` at `+0x2C`, the `0x10` being the second vtable pointer each of the four base interfaces needs. Lane Y10 had keyed `SwizzleManagerClass::Swizzle` on `intptr_t`, so the swizzle read 8 bytes and took `unknown_18` and `RefCount` as one id: with the field 0 and `RefCount` 2 that id is `0x200000000`, no object announced it, and `SwizzleManagerClass::Reset` raised SIGFPE. `ra2/fixups.json` already had lane P4 for exactly this, with the same `0x200000000 ... +0x28` signature in its `why`; YR had no row for `src/object.cpp` at all. The row added is `if (unknown_18 != 0) Swizzle_Pointer((void **)&unknown_18);`, which is behaviour-identical to the original because its `Swizzle` returns `S_OK` without adding a request when the pointer is null, and no code stores a non-zero value there. Retyping the member as a pointer was rejected: it resizes `AbstractClass` on every 64-bit target and shifts every derived field the generated i686-against-native field maps are built against, which is a layout migration rather than a fixup. Verified before and after on the owner's `SAVE5410.SAV`, which had been sitting in `corrupt-saves-quarantine` as a corrupt save and never was: before, `swizzle: unmatched id 0x200000000 field ... | field in ... (+0x28)` eight times, `swizzle: 8 unmatched fields`, `stopped: signal 8 at pthread_kill+284`; after, `resume: loaded SAVE5410.SAV`, 2,096 frames at 31.2 frames/s, no swizzle line. ctest `yr-native-save` passes all four stages in 88.39 s, and `tools/check_tree.py` reports clean over 2,917 files with 2,549 vendored files matching their PIN. Two limits are recorded rather than smoothed: wormeyman's own save was not run here and his log showed one unmatched field where this one showed eight, so the mechanism is verified and the count is not a property of the defect; and a non-zero `unknown_18` would still be read across `RefCount`, which lane P4 accepted for RA2 on the same reasoning. `.ai/core-reference.md` gained `GAME-012` with its index line and routing row; the reference was then checked by script and holds 52 records, 52 index lines and 51 routing rows with no dangling, duplicate or unindexed id, and `.ai/core.md` was not changed. The core-syntax audit was performed: `.ai/core.md` is unchanged, this entry carries the six canonical sections in order ending with `---`, its number follows entry 71 and the log holds 72 entries against the 100-entry limit, and no settled history was rewritten. The reply on #10 was posted after the owner authorized the cycle: https://github.com/meastes/redalert2-modern/issues/10#issuecomment-7632032730, reporting the fix, the disassembly and the correction that this was a missing YR twin of RA2's lane P4.

#### Next Steps:

The quarantined saves deserve a re-read on the fixed build: `SAVE5410.SAV` was the one confirmed to be the swizzle defect, and a serial headless pass over the folder was started and stopped before it reached a verdict on the rest, so which of the remaining saves are this bug and which are genuinely unreadable is still unknown. Upstream's `42ed549` and `41f22b0` are still untaken, so `yr-native-pause-screen` keeps its known 89.3% failure and the tree still lacks `ra2-native-menu-zoom`; the still-picture freeze, our PRs #6 and #8, the two audio defects and the release decision are unchanged from entry 71.

#### Files Modified:

- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: NOT RUN

---

## 73 COMMIT Unreleased 2026-12-11T12:41:53-07:00

#### Coming From:

Unreleased 68b765a

#### Purpose:

Take upstream's two test-only commits, `42ed549` and `41f22b0`, so the pause-screen check stops reporting a known false failure and the render-scale menu layout gains the regression guard issue #5 was filed for.

#### Outcome:

Both commits are in with their authorship preserved and upstream's documentation left out, because this fork's `docs/` replaces it and the two notes files conflicted. `42ed549` (lane P104) changes `tests/pause_screen.py` so a tile counts as lit above one RGB565 step rather than above 24 per channel, and raises the backdrop's required share from 0.9 to 0.98: the Allied backdrop's lower rays are RGB565 blue steps 2 and 3, which the old limit called black, which is why the check reported 89.3% on this machine and 87% on wormeyman's while the pictures showed the menu whole. `41f22b0` (lane P103) adds `tests/menu_zoom.py` and registers `ra2-native-menu-zoom`, which pins the Options page at render scale 2 against the same page with Trackpad and wheel zoom off across four layouts, and registers the `reload` route that upstream's commit message and `docs/regressions.md` had named since `872c773` without an `add_test` anywhere. Verified by running all three against the installed game. `ra2-native-menu-zoom` reports the same lit bounds with the zoom row on and off in every layout -- 16x9 and wide at `(240, 60, 1039, 659)`, 4x3 at `(265, 79, 1014, 640)`, Menu fill's Scale to fit at `(160, 0, 1119, 719)` -- and ends `OK: 4 layouts`; the 16x9 bounds are the ones `HOST-009` records, so the withdrawn record now has a guard. `pause_screen.py` passes for both games, each backdrop lit in 99.9% of its tiles, where the RA2 run had been failing at 89.3%. The `reload` route passes with `1627 frames`, which is the route entry 70 verified by hand now reachable as a ctest. Two things about the environment, not the commits, cost time and are worth recording: `build/linux` was configured with an empty `RB_DATA_DIR`, so ctest registers the new tests but skips them (77) unless `--data-dir` and `--game-exe` are given; and the played routes need the installation's own INI at 1024x768, so `reload` failed first with `the harness save was not made` and `furthest milestone: menu` until `ra2/tools/ra2_test_data.py` made a test-data folder, which is `TOOL-007` again. This is the first cycle where the tree carries `ra2-native-menu-zoom` at all. No reference record was added: these are test-side changes with no new external fact, and `HOST-009` already holds the bounds the new check asserts. The core-syntax audit was performed: `.ai/core.md` is unchanged, this entry carries the six canonical sections in order ending with `---`, its number follows entry 72 and the log holds 73 entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

The upstream delta is now two commits instead of six, and both carry authorship upstream would recognise, so a future merge with `meastes` should be quieter. Nothing else about these tests is outstanding. Unchanged and still open: the still-picture freeze, our PRs #6 and #8, the two audio defects (the Options volumes not reaching the mixer, and `--run-to`'s dummy audio driver), the quarantined saves the swizzle fix did not account for, and the release decision.

#### Files Modified:

- ra2/ra2.cmake
- tests/menu_zoom.py
- tests/pause_screen.py

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: NOT RUN

---

## 74 COMMIT Unreleased 2026-12-11T14:27:56-07:00

#### Coming From:

Unreleased 52cb588

#### Purpose:

Hand the still-picture freeze to a fresh agent with the branch narrowed by measurement to three silent returns, the instruments that name them already compiled in, and this session's three wrong answers stated so they are not repeated.

#### Outcome:

**The freeze is not fixed, and this entry is a handoff.** Four played sessions on the owner's machine, each captured, moved the question from "the picture stops" to "where the picture is dropped". What the freezes establish by measurement: the game simulates at 31.2 frames/s throughout and is not hung (main thread asleep in `Sync_Delay`'s frame limiter, `wait_until`); `GameInFocus=1`, `SpecialDialog=0`, `Scen->HoldCount=0`, `Session.Play=0` and the blit gate `DAT_00A9FA94=0` for the whole freeze; `present_now` is never called (no `present-trace` line for 1,722 game frames, and the trace prints before every early return in that function); the game's blit never reaches the host at all (`blit: present(...) -> queued` stops and only `present_deferred with nothing pending` remains); and the primary surface is alive throughout (`surface: #15 created 1280x720 pitch=2560 primary=1`, never destroyed) with no lock refused and no empty buffer. So the picture is produced and dropped between `Map.Render()` and `present()`. `GAME-013` records the chain and the exact set of silent returns in it: `Main_Loop`'s two render gates, `GScreenClass::Blit_Display`'s `if (!DAT_00A9FA94)`, `Update_Visible_Surface`'s silent return when `GetClientRect` or `ClientToScreen` fails, and `DSurface::Blit_From`'s refusal of any blit whose four rectangles are not all `Width > 0 && Height > 0` -- and `TRect(void)` initialises nothing, so a default-constructed rectangle is garbage and is refused. One such refusal was captured live, once, at start-up (`dest 16777215,16777215 -16777215x-16777215`, an uninitialised Rect as the menu laid out); a one-off is normal and the same line repeating once a second is the defect. **The instruments that answer it are in this commit and compiled in both binaries**: `RA2_NATIVE_BLIT_LOG=1` prints `blit: GScreenClass::Render entered`, `blit: present(...) -> queued` and `blit: Blit_From refused: dclip ... sclip ... dest ... src ...`; `RA2_NATIVE_LOOP_LOG` prints all of `Main_Loop`'s gate values including `blit_flag`; `RA2_NATIVE_SURFACE_LOG=1` prints every Surface created and destroyed by serial. A smoke run with them off confirms they are silent and that drawing works (753 presents a second at the menu, 27 blits queued), so they do not disturb a normal run. **Three wrong answers from this session, recorded so they are not re-derived.** One: the focus gate and a hidden dialog were named as the cause in earlier entries and are dead -- both were measured nominal at every freeze. Two: running the game under gdb is not a usable capture harness; the session under gdb did not freeze at all, and the two captures that worked came from a `LD_PRELOAD` catcher plus a log watcher outside the process. Three, and the worst: `pitch=0 texture=1` in the present trace was read as a destroyed surface and reported to the owner as a finding; it is the host's normal re-present of an existing texture (`present_now(nullptr, tex_w, tex_h, 0)`, `platform/sdl/host.cpp:2478` and `:2487`), and the diagnostic written to catch it fired zero times, which is what disproved it. Also dead: the movie correlation entry 71 proposed, because the installation has `[Intro] Play=no` and the freezes happened with the films skipped. The core-syntax audit was performed: `.ai/core.md` is unchanged, this entry carries the six canonical sections in order ending with `---`, its number follows entry 73 and the log holds 74 entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

**One: take one more freeze with the diagnostics already built.** Launch `build/linux-one/yr-native` with `RA2_NATIVE_BLIT_LOG=1 RA2_NATIVE_LOOP_LOG=1 RA2_NATIVE_SURFACE_LOG=1 RA2_NATIVE_PRESENT_TRACE=1 RA2_NATIVE_FPS_LOG=1` and `LD_PRELOAD=/tmp/ra2-freeze4/cap.so`, windowed with `fullscreen=0`; `/tmp/ra2-freeze4/launch-freeze4.sh` does all of that and `/tmp/ra2-freeze3/launch-freeze3.sh` is the gdb variant to avoid. The reading at the freeze decides it: `Render entered` but no `-> queued` means the blit is refused or short-circuited and the printed rectangles name which; `Render entered` absent means the fault is above the render, in a `Main_Loop` gate, and the `loop:` line settles which; `present(...) -> queued` still appearing means the host drops it and the fix is in `platform/sdl/host.cpp`. **Two: treat the uninitialised Rect as the leading suspect** -- `TRect(void) {}` leaves it garbage, `Is_Valid` is `Width > 0 && Height > 0`, and a negative extent persists rather than flickering, which matches a permanent freeze better than anything else measured. The scripts in `/tmp` are disposable; the four diagnostics and the reason for each are in this commit and in `GAME-013`. **Three: the rest of the tree's open work is unchanged** -- PRs #6 and #8, the two audio defects (the Options volumes never reaching the mixer, and `--run-to` forcing SDL's dummy driver), the quarantined saves the swizzle fix does not explain, and the release decision. **Owner decisions still open:** the release, and whether to delete `/home/vash/Games/.yrcombined/corrupt-saves-quarantine/`.

#### Files Modified:

- platform/sdl/host.cpp
- port/src/ddraw_dsound.cpp
- yr/glue/yr_app_hooks.cpp
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: FAIL

---

## 75 COMMIT Unreleased 2026-12-11T16:05:56-07:00

#### Coming From:

Unreleased 122aca4

#### Purpose:

Record the root cause of the still-picture freeze that entries 56 to 74 could not find, the fix that removes it, and the reproduction that shows both, after another agent's handoff named the mechanism.

#### Outcome:

**The freeze is a data race on the primary surface's `LockCount`, and it is the same bug Red Alert 2 fixed as lane C23.** `XSurface::Lock` is `LockCount++` and `XSurface::Unlock` is `LockCount--` over a bare `mutable int` (`vendor/ra2-decomp/include/xsurface.h:49-51`), with no atomic and no mutex. Two threads move it on the primary: the main thread through `GScreenClass::Blit_Display` -> `Update_Visible_Surface` -> `VisibleSurface->Blit_From`, and the game's mouse thread through `Low_Show_Mouse`/`Low_Hide_Mouse`, whose `Save_Background` and `Restore_Background` blit from and to the same `Surface`. The mouse thread holds the mouse mutex and the main thread's blit never takes it, so nothing serialises them. `DSurface::Unlock` calls `SurfacePtr->Unlock` -- the port's only present on this path -- only when the count reaches zero, so one lost decrement leaves the count at 1 for good and every frame after it is copied into the primary and never shown, while the game plays on. That is the freeze, and it explains what entries 56 to 74 could not: the loop at its full 31.2 frames/s, `GameInFocus=1`, `SpecialDialog=0`, the render gate open, the surface alive with its buffer, no lock refused, and `present_now` never called. It also explains why no unattended soak reproduced it and why the gdb session did not: the race needs the mouse thread busy, which needs a moving pointer, and gdb changes the thread timing. **Reproduced and fixed on this machine, by A/B on one binary.** With `RA2_NATIVE_TEST_NO_SURFACE_LOCK=1`, a scripted edge-scrolling run of 150 s with the cursor-jitter hook gave sixteen consecutive `primary_locked=1` samples and a 671-frame gap between presents; with the lock on, 300 s and then 520 s gave `primary_locked` all 0 and a largest gap of 32 frames, which is the trace's own interval and therefore no gap at all. The fix is `yr/fixups.json` lane P111, three rows that declare a `Surface_Lock_Guard` and take it at the top of `DSurface::Lock` and `DSurface::Unlock`, with `ra2port_surface_lock`/`ra2port_surface_unlock` holding one recursive mutex in `port/src/ddraw_dsound.cpp` because the game's units cannot include the C++ library's headers; it is recursive because `Restore_Surface` re-enters `surface->Lock()`. Two supporting changes are test scaffolding and inert without their environment variables: `RA2_NATIVE_TEST_NO_SURFACE_LOCK` makes the lock a no-op so the race can be shown on the same binary, and `ra2_native_test_mouse_delay` in `yr/glue/wwmous_native.inc` gives YR the cursor stress that was a weak no-op there. Diagnostics were trimmed back to what a later agent needs: the `RA2_NATIVE_LOOP_LOG` line gains `primary_locked=`, and the earlier `RA2_NATIVE_BLIT_LOG`, `RA2_NATIVE_SURFACE_LOG` and `RA2_NATIVE_LOOP_LOG` instrumentation from entry 74 is kept as it was. Regressions: `yr-native-skirmish-smoke` (75.42 s) and `yr-native-save` (88.12 s) pass. Three tests fail -- `yr-native-skirmish-score`, `yr-native-map-zoom` and `yr-native-interface-size` -- and they fail identically with the lock disabled, so they are pre-existing and not from this change; they are not recorded as known failures anywhere and need their own cycle. `yr-native-controls` remains the known failure of entries 54 and 67. Not run: the long campaign-won and LAN tests. Two corrections to the record are made alongside this entry: `GAME-013`'s attribution is revised, because the silent `Blit_From` refusal it named is a real path but is not this freeze, and `GAME-014` records the race itself with the `primary_locked=` recogniser. The core-syntax audit was performed: `.ai/core.md` is unchanged, this entry carries the six canonical sections in order ending with `---`, its number follows entry 74 and the log holds 75 entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

**The owner should play normally on this build**, and if a freeze ever recurs, launch with `RA2_NATIVE_LOOP_LOG=1` and read `primary_locked=` at the freeze: 1 on consecutive lines means the race is still reachable, all 0 means a different cause and `GAME-013`'s silent returns become the place to look again. Then the three newly noticed failing tests need their own cycle, since they are unattributed and predate this change, and the long campaign and LAN suites have not been run against this build. Still open and unchanged: PRs #6 and #8, the two audio defects, the quarantined saves the swizzle fix does not explain, and the release decision. Worth doing while this is fresh: a ctest that wraps the lock-on stress as the YR equivalent of RA2's `cursor_stress.py`, so the race cannot come back unnoticed, and an upstream report, since `meastes`'s YR tree carries the same unguarded count.

#### Files Modified:

- port/src/ddraw_dsound.cpp
- yr/fixups.json
- yr/glue/wwmous_native.inc
- yr/glue/yr_app_hooks.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: NOT RUN

---

## 76 COMMIT Unreleased 2026-12-11T17:06:44-07:00

#### Coming From:

Unreleased cce72d5

#### Purpose:

Record the owner's first played session on the lane P111 fix and state that the owner has explicitly not accepted it as fixed, so no later reader takes the commit as a confirmation.

#### Outcome:

The fix from entry 75 stays in the tree, and this cycle adds no code. The owner launched `build/linux-one/yr-native` normally, with no environment variables and no instrumentation, fullscreen per their own settings file, and played for **33 minutes 20 seconds**: launched 2026-12-11 16:29:23 -0700 and quit at 17:02:43, established from the session journal's record of the launch command and from the files the game writes on exit (`RA2MD.INI` at 17:02:41 and the settings file rewritten at 17:02:43, which only happens on the clean quit path). The last save in the same span is `SAVE6369.SAV`, written at 17:02:29. **No freeze occurred, and the game exited normally rather than crashing.** The owner then said plainly that they do not want it called fixed until they have tested it far more, so this entry is deliberately not a confirmation: a single 33-minute session against a fault that used to strike within one is encouraging and is not proof, and the record is written that way on the owner's instruction. Two things about the evidence are worth keeping. The owner's previous freezes all stopped presenting with the pointer pinned at the top edge, and the mechanism explains why: `WWMouseClass::Update_Mouse_Position` redraws the software cursor on the primary only when the pointer's position actually changes, so a still pointer produces no collision and a moving one does, which is why every unattended soak in entries 64 to 74 was a false negative. And a first attempt to reproduce the race by hand on the guard-off build with scripted pointer movement did **not** trigger it in three minutes, while the owner's real play did repeatedly, which is recorded so a future agent does not treat a scripted run that stays clean as evidence against the diagnosis. `GAME-014` gains the played session in its verification and says the acceptance is withheld. The core-syntax audit was performed: `.ai/core.md` is unchanged, this entry carries the six canonical sections in order ending with `---`, its number follows entry 75 and the log holds 76 entries against the 100-entry limit, and no settled history was rewritten -- entry 75 is left as committed, and its `User Test: NOT RUN` stands unamended.

#### Next Steps:

The owner keeps playing on this build and reports whether a freeze ever recurs; if one does, the first question is whether it is the same fault, which `RA2_NATIVE_LOOP_LOG=1` answers by printing `primary_locked=` -- ones on consecutive lines mean the race is still reachable and the guard is wrong or incomplete, all zeros mean a different cause and `GAME-013`'s silent returns are the place to look again. Two things would shorten that: a ctest wrapping the lock-on stress as YR's equivalent of RA2's `cursor_stress.py`, so the race cannot come back unnoticed, and a note to `meastes`, whose YR tree carries the same unguarded count. Also still open and unchanged: the three unattributed failing tests (`yr-native-skirmish-score`, `yr-native-map-zoom`, `yr-native-interface-size`), PRs #6 and #8, the two audio defects, the quarantined saves the swizzle fix does not explain, the long campaign and LAN suites not yet run against this build, and the release decision.

#### Files Modified:

- None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: NOT RUN

---

## 77 COMMIT Unreleased 2026-12-11T17:09:57-07:00

#### Coming From:

Unreleased ff35734

#### Purpose:

Record wormeyman's confirmation of his own save case for the swizzle fix of entry 72, and his independent kill of the movie lead that entry 71 had left open.

#### Outcome:

Two pieces of external evidence arrived after the reply on meastes/redalert2-modern#10 was posted (aquasock, 2026-12-11T19:23Z), and both are recorded rather than left in the issue thread. **His own save case is confirmed by him.** Entry 72's reply said explicitly that it claimed the mechanism and not his exact file, because his save had not been run here and his log showed one unmatched field where the owner's showed eight. At 2026-12-11T21:56Z he reported testing our row on a copy of his own `SAVE3287` (Soviet 01) in a 0.1.3 build that also carries `872c773`: without the row, one unmatched field, id `0x200000000` at `+0x28`, then signal 8 before the first frame; with the row, `resume: loaded SAVE3287.SAV`, 2,500 frames at about 31.3 frames/s, no `swizzle:` line. That closes the gap the reply had named and settles the count difference as a difference in how many bullets each save had alive, not a discrepancy. **He also killed the movie lead from the other side.** Entry 71 proposed that the freeze correlated with playing the intro movies, because every automated route skipped them; entry 74 recorded that the owner's installation has `[Intro] Play=no` and that the freezes happened with the films skipped. He now reports that the intro movies played in every session he has run and that none of those sessions froze, which is the same conclusion reached from the opposite direction. The lead is dead and should not be re-opened. `GAME-012` carries both: its verification now rests on two independent save files each with a before-and-after on two people's builds, and its sources gain the comment. No code changed and nothing was posted to the issue in this cycle. The core-syntax audit was performed: `.ai/core.md` is unchanged, this entry carries the six canonical sections in order ending with `---`, its number follows entry 76 and the log holds 77 entries against the 100-entry limit, `.ai/core-reference.md` still holds 54 records with 54 index lines and no dangling id, and no settled history was rewritten.

#### Next Steps:

Nothing follows from the swizzle fix, which is now confirmed on two files and can be considered closed. **The open item that matters is lane P111**, the `LockCount` race of entry 75: wormeyman has not been told about it, and upstream's YR tree still lacks the guard, so it wants either a report on #10 or a PR — a decision for the owner, since posting is external publication. Also unchanged: the owner's play test of P111 is withheld pending more play (entry 76), the three unattributed failing tests (`yr-native-skirmish-score`, `yr-native-map-zoom`, `yr-native-interface-size`), PRs #6 and #8, the two audio defects, the long campaign and LAN suites not yet run against this build, and the release decision.

#### Files Modified:

- None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 78 COMMIT Unreleased 2026-12-11T18:01:28-07:00

#### Coming From:

Unreleased 103be41

#### Purpose:

Hand the project to a fresh agent at the end of a session that found and tentatively fixed the still-picture freeze, closed the save swizzle defect with a reporter's own confirmation, and took upstream's two test fixes.

#### Outcome:

**State of the tree.** `main` is at this commit, clean, and pushed to `fork` (aquasock); `origin` (meastes) is `368c8f6` plus two lane P104 commits, so `main` is 95 ahead and 6 behind. Eight commits landed today: `68b765a` (the YR save swizzle, entry 72), `1a546cc` and `a414899` (upstream's pause-screen fix and the menu-zoom guard plus the `reload` route, entry 73), `122aca4` (the render-to-present instrumentation and the entry 74 handoff), `cce72d5` (lane P111, the freeze fix, entry 75), `ff35734` and `103be41` (entries 76 and 77), and this entry. Both build trees are current as of 18:01: `build/linux` (`ra2-native`, 18:00:44) and `build/linux-one` (`yr-native`, `yr-engine.so`, `ra2-engine.so`, 18:01:16-18:01:17), which matter because the combined launcher loads the `.so` files rather than the standalone binary; `build/linux-one/ra2yr-native` itself is still the 2026-12-09 launcher, which is expected, since the launcher does not change with an engine fix. Nothing is running and no gdb is attached. **The freeze.** `GAME-014` records the root cause and `cce72d5` fixes it: `XSurface::Lock`/`Unlock` move a bare `int LockCount` with `++` and `--` (`vendor/ra2-decomp/include/xsurface.h:49-51`), two threads move the primary's, and `DSurface::Unlock` calls `SurfacePtr->Unlock` -- the port's only present on that path -- only at zero, so one lost decrement froze the picture for good while the loop ran at 31.2 frames/s. It is the same defect Red Alert 2 fixed as lane C23 and YR never got. The fix is `yr/fixups.json` lane P111 (three rows taking a `Surface_Lock_Guard` at the top of `Lock` and `Unlock`) plus a recursive mutex in `port/src/ddraw_dsound.cpp`. **It is not accepted as fixed.** The owner played 33 minutes 20 seconds on it with no freeze and a clean exit and then said explicitly that it should not be called fixed until tested far more, so entry 76 carries `User Test: NOT RUN` and this handoff does too. **What is verified and what is not.** Verified by A/B on one binary: with `RA2_NATIVE_TEST_NO_SURFACE_LOCK=1` sixteen consecutive `primary_locked=1` samples and a 671-frame present gap in 150 s; with the guard, all zeros across 300 s and again across 520 s, largest gap 32 frames, which is the trace interval; `yr-native-skirmish-smoke` and `yr-native-save` pass. Not verified: that it holds beyond one played session, and that the Mac, Windows and iOS YR builds behave -- only Linux x86_64 was built and played, though the guard sits in the shared fixups and port. **The other closed item.** meastes/redalert2-modern#10 is settled: entry 72 fixed the YR `ObjectClass::Load` swizzle as the twin of RA2's lane P4, and the reporter then confirmed it on his own `SAVE3287` with a before-and-after, so the record rests on two save files and two builds (entry 77, `GAME-012`). The movie lead entry 71 proposed is dead from both directions. **Three unattributed failing tests were noticed and are not from this work:** `yr-native-skirmish-score`, `yr-native-map-zoom` and `yr-native-interface-size` fail identically with the guard disabled, so they predate it, and they are recorded nowhere else. `yr-native-controls` remains the known failure of entries 54 and 67. **External activity at handoff:** a new contributor, `lastowl`, opened meastes/redalert2-modern#11 on 2026-12-11T21:46Z (a touch toolbar, tested on an iPad mini) against upstream, and meastes/redalert2-modern#9 (`shietgrupe-cpu13`, a game-directory selector) is unanswered on upstream's tracker and is **not** addressed to this fork -- the reporter names no platform, and the first-run picker works on the Mac, Windows and iOS but is unreachable on Linux, where it is `HOST-012`, still open. Two reply drafts were written this session and deliberately not posted: `/home/vash/ra2-evidence/p111-reply-draft.md` (superseded, the substance went to #10) and `/home/vash/ra2-evidence/issue9-reply-draft.md` (withdrawn once #9 turned out to be upstream's and platform-unknown). The core-syntax audit was performed: `.ai/core.md` is unchanged, this entry carries the six canonical sections in order ending with `---`, its number follows entry 77 and the log holds 78 entries against the 100-entry limit, and no settled history was rewritten.

#### Next Steps:

**One: the owner keeps playing on the P111 build and decides.** A recurrence means launching with `RA2_NATIVE_LOOP_LOG=1` and reading `primary_locked=` at the freeze -- ones on consecutive lines means the race is still reachable and the guard is wrong or incomplete, all zeros means a different cause and the silent returns in `GAME-013` are where to look again. A clean run of hours, not minutes, is what would justify `User Test: PASS`, and only the owner can call it. **Two: the race can be made permanent evidence rather than a memory** -- a ctest wrapping the lock-on stress, as YR's equivalent of RA2's `cursor_stress.py`, so it cannot come back unnoticed; the pieces exist (`RA2_NATIVE_TEST_NO_SURFACE_LOCK`, `RA2_NATIVE_TEST_CURSOR_JITTER`, `primary_locked=`). **Three: upstream does not have P111.** `meastes`'s YR tree carries the same unguarded count, so a report on #10 or a PR is worth doing once the owner is satisfied -- and note that this fork's reply already went to #10 describing the race as tentative, so the thread has the lead either way. **Four: the three unattributed failures need their own cycle**, since they predate P111 and nothing records why they fail. **Five: `HOST-012` is still open on this fork** -- `launched_as_app()` is a hardcoded `false` on Linux so the first-run picker is unreachable, `data_dir` in the settings file is written and never read outside app mode, and the tarball's `.desktop` is `Exec=ra2yr-native --data-dir %f` which does nothing from a menu; entry 59's attempt to fix the first was reverted the same day (`84fe0d4`) because app mode drags `pause_on_focus_loss` along and left an invisible menu, so the two need decoupling. **Six, unchanged from before:** PRs #6 and #8 are open against upstream with no comments, the two audio defects (the Options volumes never reaching the mixer, and `--run-to` forcing SDL's dummy driver), the quarantined saves the swizzle fix does not explain, the long campaign and LAN suites not run against this build, and the release decision. **Owner decisions still open:** the release (entry 45, complicated by upstream's `v0.1.4-preview`), whether to delete `/home/vash/Games/.yrcombined/corrupt-saves-quarantine/`, and whether to send P111 upstream.

#### Files Modified:

- None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: NOT RUN

---

## 79 COMMIT Unreleased 2026-12-12T11:08:18-07:00

#### Coming From:

Unreleased 86d46ae

#### Purpose:

Resolve the three YR checks that entry 78 handed on as unattributed failures, `yr-native-skirmish-score`, `yr-native-map-zoom` and `yr-native-interface-size`, by establishing what they actually depend on rather than assuming they were port defects.

#### Outcome:

All three reproduce on this machine and all three are the same fault, which is the checks' own input and not the port. Each of them starts a game whose write folder is empty and never writes the settings file the game reads its battlefield mode from, so Yuri's Revenge takes that mode from the installation's own `.yrcombined/RA2MD.INI`, which on this machine holds `ScreenWidth=1280` and `ScreenHeight=720` from the owner's play; every click and every expected number in the three scripts is written for an 800x600 battlefield, so the in-play sidebar and map clicks land on nothing and each check fails on its own arithmetic. The first measurements named the mechanism before any change was made: `yr-native-skirmish-score` reached `MainMenu -> SinglePlayerMenu -> SkirmishGame` and never the score screen, `yr-native-map-zoom` reported the render scale as `(2, 2392, 1408, 1280, 720)` where its docstring states `1432x1168 for 800x600` and the in-play dialogs list came back empty, and `yr-native-interface-size` reported `480 of 720` sidebar rows and a 1364-wide play window where it asserts `400 of 600` and 884. The decisive A/B was run on the unchanged binary against a data folder that symlinks the installation and holds both INIs at 800x600: all three then passed with every number their docstrings state, which proves the mode is the only variable and that the port draws exactly what these checks were written to see. The fix pins the mode inside each check instead, following the form 36 of the 51 YR checks already use: a `SETTINGS` constant holding `[Video]` at 800x600, written to `RA2MD.INI` in the run's `--write-dir`, which takes precedence over the data folder's file; each script's docstring now states the dependency and why the coordinates need it. No port, vendored, cmake or platform file changed, and no rebuild was needed because only Python checks were edited. `.ai/core-reference.md`'s `TOOL-007` was revised in place to carry both mechanisms now that both are measured, since the record previously described only the test-data folder and that gap is what let three checks sit unattributed. Verified: `ctest` on `build/linux-one` runs 6 of 6 passing against the untouched 1280x720 installation, the three repaired checks at 110.40 s, 121.25 s and 150.95 s and the neighbouring `yr-native-skirmish-smoke`, `yr-native-hd-vehicles` and `yr-native-combat` unchanged at 75.41 s, 110.82 s and 170.39 s, with the logs confirming the seeded file took effect (`800x600 16 bpp caps 0x200` for the primary surface, `the game's screen 1432x1168 for 800x600`, `enhancements: new game: sidebar surface 400 rows, was 600`). The installation's INIs were not touched; every diagnostic artefact lives outside the tree under `/tmp/ra2-triage`. This also confirms entry 78's observation that the three predate lane P111 and are not caused by it, and it corrects the implication there and in entry 76 that they might be port defects: they fail or pass by what the player last chose in the game's own options. Stated as a limit rather than a claim: the three are now pinned to 800x600 by construction, so YR's zoom, interface size and score screen have no coverage at the higher modes a player may actually use, and whether every remaining YR check pins its own mode by one of the two routes was not audited. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff since `86d46ae`, this entry carries the six canonical sections in order ending with `---`, its number follows entry 78 and the log holds 79 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and `.ai/core-reference.md` still holds 54 records with 54 index lines and 47 routing rows and no dangling or duplicate id.

#### Next Steps:

The remaining open work is unchanged and the freeze still leads it: lane P111 is in the tree and the owner has explicitly not accepted it, so the owner keeps playing and a recurrence is read with `RA2_NATIVE_LOOP_LOG=1` and `primary_locked=`, and a ctest wrapping the lock-on stress as YR's `cursor_stress.py` equivalent would keep that race from coming back unnoticed. Worth doing next on this thread: an audit of the remaining YR checks for the same dependency, since three were found only because they happened to be run on an installation whose resolution differs from the one they were written on, and separate coverage for map zoom, interface size and the score screen at the higher modes, which the 800x600 pinning leaves open. Also unchanged: PRs #6 and #8 against upstream, the two audio defects (the Options volumes never reaching the mixer and `--run-to` forcing SDL's dummy driver), P111 not yet reported upstream, `HOST-012`'s `.desktop` entry, the quarantined saves the swizzle fix does not explain, the long campaign and LAN suites not run against this build, and the owner's open decisions on the release and on whether to delete the quarantine folder.

#### Files Modified:

- yr/tests/yr_interface_size.py
- yr/tests/yr_map_zoom.py
- yr/tests/yr_skirmish_score.py

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 80 COMMIT Unreleased 2026-12-12T12:58:56-07:00

#### Coming From:

Unreleased 71a5bcb

#### Purpose:

Measure one played Yuri's Revenge session on the lane P111 build, which entry 78 left waiting on the owner's play, taking the session's start and length from the launcher rather than from a report made after the fact.

#### Outcome:

The owner played Yuri's Revenge for 58 minutes 32 seconds (3,512 s) on the P111 build and quit through the game's own menu with `EXIT_CODE 0`, launched at 11:53:32 and ended at 12:52:04 local, from `build/linux-one/ra2yr-native --data-dir <install> --game=yr` with `ra2-engine.so` and `yr-engine.so` as built on 2026-12-11 at 18:01, so the guard under test is the one entry 78 left in the tree. It was a plain run: no `LD_PRELOAD` crash shim, no `RA2_NATIVE_PRESENT_TRACE`, no `RA2_NATIVE_LOOP_LOG`, and `RA2_NATIVE_IGNORE_FOCUS` deliberately unset, which means the freeze did not recur but a recurrence would have left no `primary_locked` or present trace to read it from, and the owner's "worked perfect" is the whole of the evidence for this session. The session log is `/home/vash/.local/state/RA2Native/stress-tests/yr-20261212-115332.log` (7,603 bytes, 183 lines); its startup lines are the usual two unimplemented stubs, `EnumProtocolsA` and `LoadTypeLib`, and a scan of the whole log for error, fail, refus, signal, unrecovered, freeze, stale and warn returns nothing else, with sound on PipeWire at 44100 Hz stereo, fullscreen at 1920x1080 on OpenGL, and the owner's saved enhancements applied. Two limits are recorded rather than smoothed over: 58m32s is short of the "hours, not minutes" the owner set in entry 76 as the bar for calling `GAME-014` fixed, and one clean session is absence of the fault in that session and not proof it is gone, so P111 stays unaccepted and this entry is evidence toward that decision rather than its closure; and the duration is wall clock from launch to exit, so the menus, movies and loading are inside it and the time spent in a mission is less. The recorder was turned into a deterministic tool, `tools/play_session.sh`, which takes `--data-dir`, `--binary`, `--game` and `--out` (defaulting to `$XDG_STATE_HOME/RA2Native/play-sessions`) and writes `START_ISO`, `START_EPOCH`, `END_ISO`, `END_EPOCH`, `EXIT_CODE` and `DURATION hh:mm:ss` around the game, passing anything after `--` through unchanged and exiting with the game's own code; it was exercised against a stub binary, where the arguments arrived intact, exit code 7 came back out and the duration read 00:00:02, and its `--help` and missing-`--data-dir` paths were checked, while `tools/check_tree.py` reports clean over 2,919 files with 2,549 vendored files matching their PIN. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff since `71a5bcb`, this entry carries the six canonical sections in order ending with `---`, its number follows entry 79 and the log holds 80 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

The owner keeps playing on the P111 build, since one 58-minute session does not meet the bar entry 76 set, and the cheapest way to make the next session diagnosable is to launch it as `RA2_NATIVE_PRESENT_TRACE=1 tools/play_session.sh --data-dir <install> --game=yr`, which leaves the game otherwise untouched and puts the per-second present samples in the same log as the start and end stamps, so a recurrence can be read as whether `frames` advances while `changed` stays 0; a clean run of hours, not minutes, is what would let `GAME-014` be called fixed. Beyond that the open work is unchanged from entry 78: lane P111 is still wanted upstream, the three YR checks repaired in entry 79 leave map zoom, interface size and the score screen uncovered at the higher modes, the remaining checks have not been audited for the same battlefield-mode dependency, and PRs #6 and #8, the two audio defects, `HOST-012`'s `.desktop` entry, the quarantined saves, the long campaign and LAN suites, and the owner's decisions on the release and the quarantine folder all stand as they were.

#### Files Modified:

- tools/play_session.sh

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: PASS

---

## 81 COMMIT Unreleased 2026-12-12T16:54:07-07:00

#### Coming From:

Unreleased 34ec2c6

#### Purpose:

Fix the stale Description box in Yuri's Revenge's Options > Keyboard, where changing the category left the closed drop-down's rows and selection bar inside the Description box with the new description text painted over them.

#### Outcome:

The fault was in the port's window layer and not in the text: `GetUpdateRect` answers none on this port because it keeps no update regions, so what a closing window uncovers has to be invalidated explicitly, and `DestroyWindow` did that only for dialogs that overlap each other. A combo box's dropped list is not a dialog -- `OwnerDraw::ComboBoxHandler` (0x00617250) makes it a `ComboDropWin` child of the combo's parent and closes it through `CB_SHOWDROPDOWN` -> `DestroyWindow` -- so when it closed nothing repainted the dialog, whose backdrop kept the list's rows and red selection bar while the controls that did repaint drew their text on top. Reproduced on the owner's running window before any change: the Description box held the truncated category rows (`In`, `In`, `S`) under the red bars, exactly as the owner's screenshot showed. The fix makes `DestroyWindow` repaint the nearest dialog ancestor of a visible destroyed child, after the handle is gone, with `invalidate()` followed by `UpdateWindow()`. **The synchronous paint is the fix, not a refinement:** the first version only marked the dialog dirty, and `RA2_NATIVE_PAINT_LOG` -- added in the same change, naming the window each generated WM_PAINT goes to -- showed every control repainting (`ComboBox id 1223`, `ListBox id 1224`, the statics) and no `paint ... #32770` line for the dialog itself, because the game's close path validates in the same breath and the next `PeekMessage` cleared the bit; that build looked fixed on one round of testing and leaked rows on the next, which is how it was caught. Two guards hold it: a `destroying` flag on `Window` refuses paint and invalidation between a window's own `DestroyWindow` entry and its removal, since a dialog destroys its controls inside its own teardown, and a re-entrancy flag stops the repaint triggering itself. Verified in play on the owner's machine: after the rebuild, four rounds -- Taunt, Team, Interface and one open-then-dismiss-elsewhere -- each left the box clean with the command's own text (`Send taunt 4 to an opponent.`, `Select members of team 5 without unselecting other units.`, `Used to place a communication beacon.`), and the owner then reported that the fault could not be made to return in either Yuri's Revenge or Red Alert 2. Both engines were rebuilt (`yr-engine.so` and `ra2-engine.so`, 16:46) since the change is in the shared port. `ctest` passed on the owner-draw paths it touches: `yr-native-movie-list` at 63.53 s, `yr-native-save-dialog` at 70.41 s and `yr-native-skirmish-smoke` at 75.42 s; `ra2-main-shell-options` and `ra2-main-menu-movie` are Skipped in this build, so they give no evidence either way, and no wider suite was run against this change. `tools/check_tree.py` reports clean over 2,919 files with 2,549 vendored files matching their PIN. `.ai/core-reference.md` gained `WIN32-007`, placed with `WIN32-005` whose no-region behaviour it extends, and was checked by script afterwards: 55 records, 55 index lines and 55 routing rows with no dangling, duplicate or unindexed id, `TOOL-002` being the only record with no routing row as it was before. The session was played windowed on the owner's request, which needed `fullscreen=0` in `~/.local/share/RA2Native/settings` (no `--windowed` flag exists on the Linux binary) and `RA2_NATIVE_IGNORE_FOCUS=1`, without which the game's own `Wait_For_Focus` (`msengine.cpp:418`) stops the simulation while another window is in front. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff since `34ec2c6`, this entry carries the six canonical sections in order ending with `---`, its number follows entry 80 and the log holds 81 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

The no-pause-on-focus-loss question the owner raised while this was fixed is still open and is the next thing worth deciding: `RA2_NATIVE_IGNORE_FOCUS=1` is a launch-time workaround, and making it the default on Linux means both dropping `Wait_For_Focus` and clearing `port/src/user32.cpp`'s `hold_presents` on `WM_ACTIVATEAPP 0`, or the game would run while its picture stayed held -- the same still-picture signature as `GAME-010` and `GAME-014` -- so it wants its own cycle and an A/B, not a patch slipped in beside this one. Also worth doing: `ra2-main-shell-options` and `ra2-main-menu-movie` are Skipped on Linux, so the two menu paths nearest this change have no coverage here, and the wider suite has not been run; and the still-open upstream work is unchanged, with PRs #6 and #8 unreviewed, lane P111 unaccepted and not yet sent upstream, the two audio defects, `HOST-012`'s desktop entry, the quarantined saves, and the owner's decisions on the release and that folder.

#### Files Modified:

- port/src/user32.cpp

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---

## 82 COMMIT Unreleased 2026-12-12T17:06:46-07:00

#### Coming From:

Unreleased 8494221

#### Purpose:

Make the game play on while another window is in front the default on a plain launch, the owner's report of 2026-12-12 that it paused when it lost focus and should not.

#### Outcome:

The pause was the game's own, not the host's: `platform/sdl/host.cpp` passed SDL's focus reports on as `WM_ACTIVATEAPP`, `winstub.cpp:215` turned them into `GameInFocus`, and `Sync_Delay` -> `Wait_Delay` then called `Wait_For_Focus` (`msengine.cpp:418`), which pauses every animation and sleeps 500 ms a pass until the focus returns -- the same global that pauses the startup movie. On Windows that was right, because losing the focus stopped the simulation as well; this port keeps the simulation running, so the pause only ever stopped the game the player was watching. The fix derives the decision instead of fixing it: `ra2_install_sdl_host` now sets `ignore_system_focus` to `!pause_on_focus_loss` after `RA2_NATIVE_FOCUS_PAUSE` is read, so a plain launch tells the game nothing and app mode -- the one host that does pause (Scout1247) -- still tells it. **Deciding the two together is the substance of the change, not tidiness:** telling the game about a loss the host does not act on leaves the simulation running with presents held (`port/src/user32.cpp` sets `hold_presents` on `WM_ACTIVATEAPP 0`), which is the still-picture signature of `GAME-010` and `GAME-014` presented as a feature; with the reports withheld `window_focused` never moves, so nothing holds presents and `resume_unreported_foreground` has nothing to reconcile. `RA2_NATIVE_IGNORE_FOCUS=1` or `0` remains an override either way, and a startup line now states the rule in force (`host: focus reports ignored: the game plays on unfocused`, or `passed on: the game stops while another window is in front`). Verified by A/B on one build, with the game in a skirmish at 800x600 and `RA2_NATIVE_LOOP_LOG=1`, the terminal holding the focus in both runs: on the default, zero `app: active/inactive` lines were emitted, `GameInFocus=1` on every one-second sample, the loop held 62.5 fps across a 12-second blur (frame 1763 to 2519) and two window dumps three seconds apart differed by 2,912 pixels; on the `RA2_NATIVE_IGNORE_FOCUS=0` control, one `app: inactive (WM_ACTIVATEAPP 0)` appeared, the frame counter read 756 before and after 12 unfocused seconds while the loop log kept printing at 62.5 fps, and two dumps three seconds apart were identical, so the picture was frozen, exactly the fault the owner reported; refocusing resumed it at frame 1197. `ctest` passed on the two focus-sensitive checks, `yr-native-pause-screen` in 180.72 s and `yr-native-skirmish-smoke` in 75.38 s; `ra2-native-skirmish`, `ra2-native-pause-screen` and `one-game-menu-backdrop` are Skipped in this build, so they give no evidence either way, and no wider suite was run. `README.md` and `docs/PLAYING.md` were corrected -- both still instructed a player or a scripted run to set `RA2_NATIVE_IGNORE_FOCUS=1`, which is now unnecessary -- and the test scripts keep their explicit `=1`, which is still valid as an override. `.ai/core-reference.md` gained `HOST-013` with its index line and routing row, and `HOST-001`'s title, consequence and lookup line were revised to say the loops no longer pause by default; the reference was then checked by script and holds 56 records, 56 index lines and 56 routing rows with no dangling, duplicate or unindexed id, `TOOL-002` being the only record with no routing row as before. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff since `8494221`, this entry carries the six canonical sections in order ending with `---`, its number follows entry 81 and the log holds 82 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

**The windowed-mode window size is the next thing worth looking at, and it is unverified rather than broken:** YR opened at 800x600 windowed while its `RA2MD.INI` holds `ScreenWidth=1280`, `ScreenHeight=720`, and whether the window grows to the mode when a mission loads was never checked in either game -- the docs say YR's menus stay 800x600 whatever the resolution, so the menu reading is expected and the in-game one is the question. **The owner then plays this build**, which is what would turn this entry's `User Test` from `NOT RUN` to `PASS`: the A/B above used a skirmish driven by a script, and a played campaign -- the case the report came from -- is the evidence wanted. Unchanged and still open: `ra2-native-skirmish`, `ra2-native-pause-screen` and `one-game-menu-backdrop` being Skipped on Linux leaves the RA2 menu and pause paths unchecked here, `WIN32-007`'s wider suite was never run, PRs #6 and #8 are unreviewed upstream, lane P111 is unaccepted and unsent, the two audio defects, `HOST-012`'s desktop entry, the quarantined saves, and the owner's decisions on the release and that folder.

#### Files Modified:

- platform/sdl/host.cpp
- README.md
- docs/PLAYING.md

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: NOT RUN

---

## 83 COMMIT Unreleased 2026-12-12T22:57:19-07:00

#### Coming From:

Unreleased 7a5aee6

#### Purpose:

Fix the crash the owner hit at 22:34, where starting a Yuri's Revenge skirmish ended the process with SIGSEGV before the first frame.

#### Outcome:

The crash was a null dereference in the game's loading screen, not in the port and not in either of this tree's changes from earlier the same day. `LoadProgressMgr::Draw` (`vendor/ra2-decomp/src/ldprgmgr.cpp`) asks the co-op campaign table for the scenario with `CoopCampSource_0049E4F0::FUN_0049E400(Session.ScenarioFileName, &entry)`, which leaves its out pointer alone and returns false when nothing matches, and then reads `entry->Text48.length()` without testing the answer: `entry` stays NULL and `entry->Text48` is address `0x70`, the fault the port's own summary printed. The block is entered whenever `Session.MPGameMode->vt_entry_08()` is true, which is true for `MultiplayerGameMode` itself and for every mode but `MultiplayerBattle`, and the mode is read from the skirmish's own settings (`[Skirmish] GameMode`, `session.cpp:511`), so a skirmish is safe only in plain Battle; campaign missions return earlier through the `GAME_NORMAL` branch. The owner's session ended with exit code 139 after 2 m 15 s; a run under gdb gave `Wstring::length()` with `rdi=0x70` from `LoadProgressMgr::Draw` from `Read_Scenario_INI` from `Start_Scenario` from `Select_Game`, and a scripted run's fault summary read `stopped: signal 11 at ?+0 (fault address 0x70)`. **The two commits from earlier today were excluded by test, not by argument:** `platform/sdl/host.cpp` was reverted to `8494221` and rebuilt, then `port/src/user32.cpp` to `34ec2c6` and rebuilt, and the scripted skirmish failed identically both times, so the focus default and the dialog repaint are not the cause. The trigger was then isolated on one binary through `ctest yr-native-skirmish-smoke`: with the installation's `RA2MD.INI` moved aside (defaults, Battle) it passed in 75.41 s, with `[Skirmish] GameMode=2` it failed in 14.75 s at the same address, and with `GameMode=0` it passed in 75.42 s. The fix is one row in `yr/fixups.json` -- `if (entry != NULL && entry->Text48.length() != 0 && entry->Text44.length() != 0)` -- which only removes the fault: the code below already handles a map that is not a co-op map with `if (found == false) Background_Name(name, country);`, so nothing is drawn differently. Red Alert 2's tree does not carry the line and needs no row. Verified after the rebuild with the generated unit showing the check (`build/linux-one/gen-yr/units/ldprgmgr.cpp:560`): `yr-native-skirmish-smoke` passed in 75.42 s with `GameMode=1` and again in 75.42 s with `GameMode=2`, and the real menus were then driven by hand (Single Player, Skirmish, Start Game), where the loading screen drew and the skirmish ran. Two things learned in passing are recorded rather than claimed as tested: the window takes the game mode's size once a mission loads (1280x720 from the INI, not the shell's 800x600), which closes the window-size question entry 82 left open; and the settings the skirmish setup remembers (Side=YuriCountry, the map, the player slots) are the owner's own, so the crash depended on what had been chosen in the setup rather than on anything in the build. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff since `7a5aee6`, this entry carries the six canonical sections in order ending with `---`, its number follows entry 82 and the log holds 83 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten; `.ai/core-reference.md` gained `GAME-015` with its index line and routing row and now holds 57 records, 57 index lines and 57 routing rows with no dangling, duplicate or unindexed id.

#### Next Steps:

**The owner plays this build**, which is what turns this entry's `User Test` into `PASS`: the fix is proven by the scripted route and by one hand-driven skirmish, and the crash is a loading-screen fault that a longer session would exercise the same way, but only the owner can say the mode they were using now plays. If a skirmish still stops early, `RA2_NATIVE_LOOP_LOG=1` and the fault summary name the frame and the address, and a fault other than `0x70` is a different defect. Worth doing next on this thread: the same unchecked-lookup shape may exist elsewhere in the co-op path, which has not been audited beyond this one line; and whether the skirmish's remembered settings are written into the installation's own `RA2MD.INI` rather than only the port's write folder is unresolved -- its mtime moved during this session's experiments, but every change seen so far was made by this session's own `cp` and `sed`, so it is an observation, not a finding. Unchanged and still open: the freeze (`GAME-014`, lane P111 unaccepted and unsent), `WIN32-007`'s wider suite never run, PRs #6 and #8 unreviewed upstream, the two audio defects, `HOST-012`'s desktop entry, the quarantined saves, the RA2 paths the Linux build Skips, and the owner's decisions on the release and that folder.

#### Files Modified:

- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: NOT RUN

---

## 84 COMMIT Unreleased 2026-12-12T23:01:30-07:00

#### Coming From:

Unreleased 648d7ee

#### Purpose:

Hand the project to a fresh agent at the end of a session that fixed three YR play defects, with the owner's acceptance of the last one and no further stress testing tonight.

#### Outcome:

**The owner's decision, which supersedes entry 83's `User Test: NOT RUN`.** Entry 83 fixed the skirmish loading-screen crash (`GAME-015`) and left only the scripted route and one hand-driven skirmish as its evidence; the owner has now reported "works good now. i tried a few skirmish maps. they all opened ok. pass", so that cycle's user test is `PASS` and its entry stands as written. The final recorded play session began at 22:56:50 and ended at 22:59:46 local, 2 minutes 56 seconds, `EXIT_CODE 0`, in `~/.local/state/RA2Native/play-sessions/20261212-225650.log`; that is the wrapper's own wall clock and not a measure of the map testing, and the owner has closed the night rather than continue stress testing. **Four commits landed today, each with its entry:** `34ec2c6` (entry 80, the session recorder `tools/play_session.sh` and a 58m32s played YR run), `8494221` (entry 81, `WIN32-007`: a closed control repaints the dialog it uncovers, which fixed the Keyboard page's stale Description), `7a5aee6` (entry 82, `HOST-013`: the game is no longer told about focus loss unless the app pauses on it, so it plays on unfocused) and `648d7ee` (entry 83, `GAME-015`: the YR skirmish loading-screen null dereference). `main` is at this commit, clean, and pushed to `fork` (aquasock) at 101 ahead of and 6 behind `origin` (meastes), the six being upstream's `v0.1.4-preview` lineage and lane P104 which this tree has not merged. **Build state, which is not uniform and matters for the next agent:** `build/linux-one` is current through `7a5aee6` -- `yr-engine.so` rebuilt at 22:52 for the YR fixup, `ra2-engine.so` at 16:56, and all four of its binaries (`yr-native`, `ra2-native`, `yr-engine.so`, `ra2-engine.so`) carry tonight's port changes, checked by the `host: focus reports` string in each; **`build/linux/ra2-native` is stale**, dated 2026-12-11 18:00 and missing both the `WIN32-007` repaint and the focus default, so a standalone Red Alert 2 run from that folder would show none of tonight's fixes and wants `cmake --build build/linux` first, while the combined `build/linux-one/ra2yr-native` loads the current engines and is what the owner played. `.ai/core-reference.md` holds 57 records, 57 index lines and 56 routing rows with no dangling, duplicate or unindexed id (`TOOL-002` is the one record with no routing row, as it was before); the active log holds 84 entries against the 100-entry limit. **Three things the owner's own environment now carries, so they are not mistaken for defects:** `~/.local/share/RA2Native/settings` has `fullscreen=0` and a backup beside it, `settings.bak-before-windowed-20261212-163027`, both left by this session's windowed testing; the installation's `RA2MD.INI` was rewritten during today's runs (its mtime moved to 22:43 and again to 22:56), which is recorded as an observation and not a finding because every change this session made there was its own `cp` and `sed`, and the file was restored from a copy taken before those experiments with `[Skirmish] GameMode=1` and `ScreenWidth=1280`/`ScreenHeight=720`, matching the owner's own values; and `/tmp` holds the scratch copies from the A/B (`RA2MD.INI.bak`, `RA2MD.datadir.gm2`, `RA2MD.owner.bak`, `/tmp/kb-bug/`), none of which is needed. Nothing is running and no gdb is attached. **One open question was closed in passing and one new fact is worth carrying:** the window does take the game mode's size once a mission loads (1280x720 from the INI, seen in the hand-driven skirmish), which answers the window-size question entry 82 left open; and the skirmish crash depended on the game mode remembered in the setup's own settings rather than on the build, which is why the same install played one skirmish and died on the next. **One correction of record, made here because entry 82 is settled.** Entry 82 reports the reference as holding 56 records, 56 index lines and 56 routing rows; the routing-row count was taken with a `grep` that also counted the routing table's own header and separator lines, and the file at that commit actually held 55 routing rows against 56 records, `TOOL-002` having none. The figures above for this commit are counted by script and are right. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff since `648d7ee`, this entry carries the six canonical sections in order ending with `---`, its number follows entry 83, it lists no `.ai/` path under Files Modified, and no settled history was rewritten -- entry 83 was left as committed and its user test is recorded here as the syntax requires.

#### Next Steps:

**The freeze still leads the queue and is unaccepted.** `GAME-014` records the primary surface's `LockCount` race and lane P111 is in the tree, but entry 76's bar was hours of play, not minutes, and the longest play on it is entry 80's 58m32s, so the next owner session with `RA2_NATIVE_PRESENT_TRACE=1` is what would settle it; a recurrence reads as `frames` advancing while `changed` stays 0, and the recorder takes the variable without any other change (`RA2_NATIVE_PRESENT_TRACE=1 tools/play_session.sh --data-dir <install> --game=yr`). **A fresh agent should start from four facts recorded here rather than rederiving them:** the co-op lookup `GAME-015` fixed has not been audited anywhere else in that path; the installation's `RA2MD.INI` being rewritten during runs is unexplained and unexplained only; `build/linux/ra2-native` is stale as above; and the RA2 menu and pause paths have no coverage on Linux because `ra2-native-skirmish`, `ra2-native-pause-screen`, `ra2-main-shell-options`, `ra2-main-menu-movie` and `one-game-menu-backdrop` all report Skipped in this build. Unchanged and open: `WIN32-007`'s wider suite was never run; PRs #6 and #8 sit unreviewed upstream with their bodies accurate; lane P111 is unaccepted and unsent; the two audio defects (the Options volumes never reaching the mixer, and `--run-to` forcing SDL's dummy driver); `HOST-012`'s `.desktop` entry; the saves quarantined in `/home/vash/Games/.yrcombined/corrupt-saves-quarantine/` that the swizzle fix does not explain; the long campaign and LAN suites not run against these builds; and the owner's own decisions on the release (entry 45, complicated by upstream's `v0.1.4-preview`) and on whether to delete that quarantine folder. Upstream contact is unchanged and unanswered: Eric J's last word to this tree was issue #10 on 2026-12-11T21:56Z, Mike Eastes' was issue #5 on 2026-12-11T02:28Z, and the P111 race as described to Eric on #10 has had no reply -- if it is sent, it should say plainly that the fix is unaccepted.

#### Files Modified:

- None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: PASS

---

## 85 COMMIT Unreleased 2026-12-14T14:42:09-07:00

#### Coming From:

Unreleased e702c02

#### Purpose:

Record what VERA20K is and how it differs from this project after the user found its README online.

#### Outcome:

`.ai/core-reference.md` gained `GAME-016`, "VERA20K is an independent Rust reimplementation of Yuri's Revenge, not derived from this port", with a routing row ("How does VERA20K differ from this port?") and a fast-lookup line. The record is marked `SOURCED`: it states that `YuriPlanet/vera20k` is a community-led, from-scratch Rust reimplementation of the Yuri's Revenge engine, not a fork of this tree and sharing no code with the `redalert2-decomp`/`ra2-decomp` C++ sources; that its workspace separates simulation (`src/sim`), GPU rendering (`src/render`) and application (`src/app`); that it reads the player's retail game files rather than distributing `gamemd.exe`; that as of v0.5.0, released 2026-12-13, its README reports skirmish, LAN and online play working and campaigns unfinished, with features such as formation orders, terrain deformation, a Red Alert 2 mode, Wasm mod modules, partial Ares/Phobos/Kratos/NPatch support, HD art packs and translations; and that it has Windows, macOS (arm64/x64), Linux, Android (`vera20k-shell`), WebAssembly preview and unofficial Switch/HarmonyOS builds under GPLv3 with additional terms and branding restrictions. The consequence records the different lineage and goals: this project compiles reconstructed original C++ and reads the user's own executables at run time while preserving original formats and campaigns, whereas VERA20K reimplements the engine in Rust with new capabilities and extension APIs; neither is derived from the other. Sources are the project's README, `Cargo.toml`, `LEGAL.md` and GitHub repository metadata fetched on 2026-12-14, including `main` at `83b37f7f6092d3d0a6626c3c577d1bc8eb431a32`, GPL-3.0 licence, creation date 2026-03-29, 1,268 stars, 205 forks and the v0.5.0 release published 2026-12-13T20:32:02Z. Verification states that the online repository was read directly with local tools but VERA20K was not built or run here, so the project's behavioural claims are from its own README and release notes and are marked SOURCED, not VERIFIED. No code changed. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, all six sections of this entry are present in canonical order ending with `---`, its number follows entry 84, it lists no `.ai/` path under Files Modified, no settled history was rewritten, and `.ai/core-reference.md` was checked by script after the edit with 58 records, 58 index lines and 57 routing rows, no dangling, duplicate or unindexed id, and `TOOL-002` still the one record without a routing row.

#### Next Steps:

No engineering work follows from this reference-only record. The open work recorded in entry 84 remains, and separately PR #18 (`user32: a closed control repaints the dialog it uncovers`) is now open upstream against `meastes/redalert2-modern`; the release/status reply draft is still unposted at `/home/vash/ra2-evidence/pr4-reply-status-and-release.md`.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 86 COMMIT Unreleased 2026-12-14T20:36:09-07:00

#### Coming From:

Unreleased c161a5b

#### Purpose:

Record the owner's Yuri's Revenge play session of about half an hour on the current build, with `RA2_NATIVE_PRESENT_TRACE=1` enabled, and its evidence toward the still-picture freeze.

#### Outcome:

The owner played Yuri's Revenge and reported no crashes. The session was launched as `RA2_NATIVE_PRESENT_TRACE=1 tools/play_session.sh --data-dir /home/vash/Games/.yrcombined --game yr`, which ran `build/linux-one/ra2yr-native --data-dir /home/vash/Games/.yrcombined --game=yr`; the log is `/home/vash/.local/state/RA2Native/play-sessions/20261214-201003.log` (201,066 bytes, 1,610 lines). Its stamps read `START_ISO 2026-12-14T20:10:03-07:00`, `END_ISO 2026-12-14T20:35:07-07:00`, `DURATION 00:25:04 (seconds=1504)` and `EXIT_CODE 0`; the owner's "about a half hour" is therefore 25m04s of wall clock. The run used the current `build/linux-one` binaries (`yr-engine.so` and `yr-native` built 2026-12-12 22:52, which include lane P111, `WIN32-007`, `HOST-013` and `GAME-015`), sound on PipeWire at 44100 Hz stereo, and the owner's saved enhancements: fullscreen at 1920x1080 on OpenGL with the menu at 800x600 and the in-play screen at 1280x720, map view lines, and in-play dialogs opening and closing throughout. A scan of the log finds no fault, signal, trap, crash, abort, unrecovered, `swizzle: unmatched` or `stopped:` line; the only unimplemented calls are the usual startup stubs `EnumProtocolsA` and `LoadTypeLib`. The present trace holds 1,471 samples: no sample has `called=0`, none has `held=1`, and none has `frames>0` with `changed=0`, which is the freeze signature recorded in entry 84; `frames` advanced up to 32 per second and the game frame counter reached 37,719. There were 21 samples with `called>0` and `changed=0`, each with `frames=0` and the same game frame counter on both sides, so they are static screens rather than a frozen simulation. This is additional evidence toward `GAME-014`/lane P111, but it does not by itself meet the hours-of-play bar entry 76 set, and the owner has not called P111 accepted here; the record in `.ai/core-reference.md` is unchanged. No code changed. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 85, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

The owner keeps playing on the current build; a recurrence would be read from a session launched with `RA2_NATIVE_PRESENT_TRACE=1 tools/play_session.sh --data-dir /home/vash/Games/.yrcombined --game yr` as `frames` advancing while `changed` stays 0, and only the owner can decide when the play evidence is enough to call lane P111 accepted. The open work from entries 84 and 85 is otherwise unchanged, including PR #18 awaiting upstream review and the unposted release/status reply draft at `/home/vash/ra2-evidence/pr4-reply-status-and-release.md`.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: PASS

---

## 87 COMMIT Unreleased 2026-12-15T11:54:30-07:00

#### Coming From:

Unreleased 49a890d

#### Purpose:

Record the session's upstream coordination, the issue #10 fix PR, the acceptance of PR #17, and the locally built and tested Linux release tarball branch waiting for PR #4.

#### Outcome:

Upstream PR #23 (`YR: guard ObjectClass::Load's swizzle of the 4-byte unknown_18 (fixes #10)`) is open against `meastes/redalert2-modern` from `aquasock:yr-object-load-swizzle` (`f9f605e`, one `yr/fixups.json` row, based on upstream `ec1e5b1`); the JSON parses, the row is unique, and `yr/tools/yr_units.py` generated all 435 units with the guard present in `units/object.cpp`, while the branch's own tree was not built here (the play evidence is the owner's `SAVE5410.SAV` and Eric's `SAVE3287` with the same row). PR #17 (`tests/menu_zoom.py` 2x-desktop rectangle comparison) was cherry-picked into our `main` as `49a890d` with Eric J's authorship kept; the file matched the PR's base and `py_compile` passed, and the ctest was not run here because the local CMake cache has `RB_DATA_DIR` and `RB_GAME_EXE` empty. Eric's issue #4 comment of 2026-12-15T18:33Z agreed it is time to converge and said he would be glad to see #18, #8, #6, #17 and #4 go in, that merging is Mike's decision and #4 is still a draft, that `make_release_linux.sh` should be its own PR from us once #4 is in (he will test it on CachyOS), and that the version is Mike's call. The Linux tarball branch `linux-release-tarball` sits in worktree `/tmp/tarball-pr` based on PR #4's head `af8ec55`: commit `b928411` makes `build.sh linux-one` pick the versioned clang/lld and pass `-stdlib=libc++` as `build_linux` does (Ubuntu has no unversioned `clang++` without the metapackage); commit `07ddb58` adds `packaging/make_release_linux.sh` (builds with `build.sh linux-one`, writes `dist/RA2-linux-x64.tar.gz` with `ra2yr-native`, `ra2-engine.so`, `yr-engine.so`, README, licenses, icon, `install-desktop.sh` and sums, asserts the glibc floor, RPATH and `ldd` checks, game-data refusal and sampled-code scan against `game.exe`/`gamemd.exe`, and requires the release README to state the glibc version and name the desktop installer), adds `packaging/install-desktop.sh` for HOST-012 (writes `~/.local/share/applications/ra2.desktop` with the unpacked folder's absolute `Exec=`, installs the icon, `--uninstall` removes both, no static `.desktop` in the archive), and updates the minimal Linux sections of `README.md`, `docs/PLAYING.md`, `packaging/README.md` and `packaging/release/README.txt`; commit `c9a50cb` makes `packaging/notices.sh` name the Linux toolchain (distribution SDL3, clang with libc++ and lld) in `SOURCE.txt`. Built here from a clean tree and packaged with `--game-exe` and `--yr-exe`: 6.9 MB tarball (`de628ca5...`), glibc needs 2.38 / 2.38 / 2.43 against the stated 2.43, both scans clean, `sha256sum -c` OK, extracted RA2 reached the `menu` milestone (exit 0) with no writes into the extract, `install-desktop.sh` tested from the extract with `desktop-file-validate` and with a path containing spaces, `$` and quotes, `--uninstall` tested, and the glibc guard made to fail on purpose with `RA2_LINUX_GLIBC=2.42`. YR launched from the tarball refuses the owner's two-byte no-CD `gamemd.exe` (`b29c47a9...`, different `.text`) because PR #6 has not landed, and crashes instead of exiting with that refusal; with `main`'s `yr-engine.so` beside the tarball's host, YR reached its `menu` milestone. Nothing was published for the tarball and no PR was opened for it; `main` is at `49a890d`, clean apart from this log entry, with `fork` still at `99be0aa` before this push. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 86, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

Wait for Mike to decide on PR #4 and merge it, then rebase `linux-release-tarball` onto upstream `main` and open `packaging/make_release_linux.sh` as its own PR (with `install-desktop.sh` and the minimal Linux docs); PR #6 will be needed for YR to accept the owner's retail 1.001 no-CD `gamemd.exe` in the tarball, and the refusal path's crash should be checked then. PR #23, #18, #8 and #6 await upstream review; the tarball branch is pushed only to our fork and is not published.

#### Files Modified:

None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 88 COMMIT Unreleased 2026-12-15T12:11:21-07:00

#### Coming From:

Unreleased ebe4826

#### Purpose:

Record a scripted 1280x720 skirmish profile of the current Linux build in both games, capped and with their diagnostics uncapped.

#### Outcome:

`docs/perf-skirmish.md` records the measurements from `build/linux-one/ra2yr-native` (`main` at `ebe4826`) on 2026-12-15: a 1280x720 windowed skirmish started through the real menus (27 scripted inputs, 75 s wall clock), sound on PipeWire at 44.1 kHz stereo, `[Audio] SoundVolume=VoiceVolume=ScoreVolume=1.0`, vsync off, sharp scaling, HD vehicles off and `zoomgestures=off`. Capped, both games held 16.0 ms/frame: YR 62.45 fps mean with 55 of 57 present-trace samples at 62-63 frames/s (first sample 12 while loading) and presents at 57.7/s median, RA2 62.4 fps mean with 55 of 56 samples at 62-63 (first 49) and presents at 31.3/s median; no sample had `held=1`, every YR loop line had `primary_locked=0`, audio peaks were 4,181-32,767 in YR and 8,261-32,768 in RA2, and first playable frame was at 17.99 s and 18.08 s after launch. With `RA2_NATIVE_UNCAPPED=1` at `[Skirmish] GameSpeed=0`, YR ran about 3,276-3,774 fps (~0.26-0.30 ms/frame, 25,772 frames in ~8 s) and RA2 4,592, 4,447 and 3,497 fps in its three full seconds (~0.22-0.29 ms/frame, 12,725 frames before the player lost), both still presenting at ~55/s and ~53/s (display-bound), with no faults. An intermediate YR run with the setup still at `GameSpeed=1` stayed at 62.5 fps even with `UNCAPPED=1`, since the original `Sync_Delay`/`FrameTimer` pacing applies at slower game speeds and the uncapped switch only bypasses the RA2 port's 16 ms floor at GameSpeed 0. RA2's present rate is about half of YR's on the same run and was flat throughout; recorded as an observation, not explained. Limits: no per-frame frametime histogram exists, only opening skirmishes at 1280x720 without HD vehicles were run, and no symbol-level profile was taken (`perf` is blocked with `perf_event_paranoid=4` and the build is Release without `-g`). No source code changed. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 87, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

The profile is a baseline only; the open work recorded in entries 84-87 is unchanged. To go deeper, a build with `-g` and a per-frame timing instrument would be needed, and the RA2 present-rate gap (~31/s against YR's ~58/s) is worth a look if presents ever matter for smoothness.

#### Files Modified:

- docs/perf-skirmish.md

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 89 COMMIT Unreleased 2026-12-15T12:12:33-07:00

#### Coming From:

Unreleased 0eb5d8c

#### Purpose:

Add the scripted skirmish profile results to the README as a documentation cycle.

#### Outcome:

`README.md` gained a `docs/perf-skirmish.md` row in the "What is here" table and a new `## Performance` section after "Checks" summarising the 2026-12-15 Linux profile: capped 62.5 fps (16.0 ms/frame, the single-player frame floor) in both games with no missed second, YR presenting ~58/s against RA2's ~31/s; uncapped (`RA2_NATIVE_UNCAPPED=1`, `[Skirmish] GameSpeed=0`) YR ~3,300-3,800 fps and RA2 3,500-4,600 fps, presents still display-bound at ~55/s and ~53/s, no faults; a slower game speed keeps the original pacing; and the limits (1 s / 5 s averages, opening skirmish without HD vehicles, no per-frame histogram or symbol profile). The section links to `docs/perf-skirmish.md` for the full numbers and setup. No code changed; no build or test was needed for a README edit. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 88, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

No engineering work follows from this documentation cycle; the open work recorded in entries 84-88 is unchanged.

#### Files Modified:

- README.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 90 COMMIT Unreleased 2026-12-15T12:46:32-07:00

#### Coming From:

Unreleased b1c6423

#### Purpose:

Record the software-renderer profile and the fullscreen 1080p Enhanced-preset comparison in the perf notes and README.

#### Outcome:

`docs/perf-skirmish.md` gained a software-renderer section (1280x720, `build/linux-soft` rebuilt from current source, every run logging `host: renderer "software"`): capped 62.5 fps in both games, uncapped GameSpeed 0 YR 3,782 then 3,249 fps and RA2 4,665, 4,402, 3,156 fps, presents display-bound, no faults — matching hardware mode. It also gained a fullscreen 1920x1080 Enhanced-preset section (real X11 display, `_NET_WM_STATE_FULLSCREEN`, window 1920x1080, `preset=enhanced,uisize=2,mapzoom=2,moviescale=on,zoomgestures=on,hdvehicles=3`, sound on PipeWire with all three volumes 1.0, Classic controls): HW YR 62.2-62.5 fps (3,542 frames, ~56 presents/s), HW RA2 61.2-62.4 fps (3,509 frames, ~41.5/s), SW YR 62.2-62.5 fps (3,511 frames, ~55/s), SW RA2 54.5-56.6 fps (3,138 frames, ~55/s). HW held the 62.5 cap in both games; SW YR held it, but SW RA2 settled about 11% below the cap with HD vehicles 3x kept active (no budget line), whereas HW YR (8.39 ms), HW RA2 (8.20 ms) and SW YR (8.47 ms) all logged the HD pass dropping itself from 3x to 2x over its 8.00 ms budget; the software renderer alone kept up in YR. No faults or `primary_locked=1`, startup to first frame 18.0-18.8 s, audio peaks normal. `README.md`'s Performance section and `docs/perf-skirmish.md` row were updated with both findings. No source code changed; no build or test needed for a documentation edit. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 89, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

No engineering work follows from this documentation cycle; the open work recorded in entries 84-89 is unchanged. If the SW RA2 HD 3x shortfall matters, it can be tested with HD vehicles at 2x or with the software renderer alone at 3x disabled to separate the two costs.

#### Files Modified:

- README.md
- docs/perf-skirmish.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 91 COMMIT Unreleased 2026-12-16T11:44:36-07:00

#### Coming From:

Unreleased ce2b313

#### Purpose:

Fix the Skirmish setup country description that stopped typing partway until the mouse moved, in both the YR and RA2 trees.

#### Outcome:

The owner reported in the native build that changing country in the Skirmish setup typed the status line (owner-draw static control `0x695`, window id 1685, typewriter mode) a few characters and then stopped until the mouse moved over the open drop list; the fault showed in both the `redalert2-modern` Linux build and the Ares build of Tom's `mod-support` clone, and in RA2 as well as YR. The cause was in the games' own owner-draw message filter: `OwnerDraw::DefaultHandler` (`vendor/ra2-decomp/src/ownrdraw.cpp:5650`) and RA2's `Control_Proc` (`vendor/ra2-rebuild/src/ownrdraw.cpp:5629`) both set `forward = FALSE` for `OD_GETTIPTEXT`, `WM_TIMER` and `OD_GETCELLTIP`, and drop messages for any window not under `topwindow`; while a combo box's drop list is open it is the top window, so the static's 15 ms reveal timer (`WM_USER + 238` calls `SetTimer(window, 0, StaticTextRevealDelay, NULL)`) never reached its handler, and the typewriter's `WM_PAINT` (each adds `StaticTextRevealStep`, 3, characters) only came from mouse moves over the list invalidating the static. Each tree gained one `src/ownrdraw.cpp` fixup row dropping `|| message == WM_TIMER` from the test (`yr/fixups.json`, `ra2/fixups.json`). Verified with scripted YR and RA2 skirmish-setup runs and `RA2_NATIVE_MSG_LOG=2` (temporary timer and text logging in `port/src/user32.cpp` was reverted before the commit): before the change the static got 150 `WM_TIMER` and 1 `WM_PAINT` after its last text set, after it 143 `WM_TIMER` and 144 `WM_PAINT` in the rebuilt `build/linux-soft/ra2yr-native`, 149 and 150 in the Ares build under `redalert2-modern-ares`, and 151 and 152 for RA2 at 1024x768. Both builds were rebuilt (`build/linux-soft` and the Ares `build/linux-one`), the owner played the Ares build with the fix and reported the description now finishes typing on its own (2026-12-16). `GAME-017` records the mechanism. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 90 and the log holds 91 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten; `.ai/core-reference.md` gained `GAME-017` with its routing row and fast-lookup line.

#### Next Steps:

No further work is pending on this defect; the owner continues play-testing Mental Omega on the Ares build and any fault from that is the next cycle.

#### Files Modified:

- ra2/fixups.json
- yr/fixups.json

#### Status:

- Build: PASS
- Deployment: PASS
- User Test: PASS

---

## 92 COMMIT Unreleased 2026-12-17T15:30:00-07:00

#### Coming From:

Unreleased 4b45e39

#### Purpose:

Rebase the Linux release tarball branch onto upstream main after PR #4 and #29, rebuild and re-verify the tarball, and open the packaging PR upstream.

#### Outcome:

The local branch `linux-release-tarball` was rebased with `git rebase --onto origin/main af8ec55`: the build.sh compiler-picker commit b928411 was skipped as already in upstream (`build_linux_one` now picks clang/lld and passes libc++), leaving three commits on `f94dd5b`. The PLAYING.md conflict was resolved into main's rewritten section 7: the contributor-tested text, LAN and save status stay, and the release download paragraph (RA2-linux-x64.tar.gz, glibc 2.43 or later and SDL3, `--data-dir` run form, `--game=yr`, `install-desktop.sh` and menu-launch app form) was added above the build-from-source commands; README's Linux paragraph no longer says "there is no Linux download yet" and names `packaging/make_release_linux.sh` and the glibc requirement; `docs/linux-port-notes.md`'s Not done yet bullet now records the tarball as the only format; `make_release_linux.sh`'s `need_notices` also asserts `Oxanium-OFL.txt`, `IBMPlex-OFL.txt` and `libarchive-COPYING.txt`, which main's `packaging/notices.sh` now copies for every artifact (commit fffaf53); `packaging/notices.sh` names the Linux toolchain in SOURCE.txt (9807781); the tarball commit message was reworded for the new base (093a1e9). Built from clean on this branch with `packaging/make_release_linux.sh --game-exe /home/vash/Games/.yrcombined/game.exe --yr-exe /home/vash/Games/.yrcombined/gamemd.exe` (clang 21, lld, system SDL3, `RA2_LLVM_MINGW` at the repo's toolchains folder; build folder `build/release/linux-one` in the `/tmp/tarball-pr` worktree): `dist/RA2-linux-x64.tar.gz` 7.2 MB, SHA-256 `c5794fdc2eeafe4b6f769a5eb3acb178d8e1186b8d414975a32162b11198a837`, `sha256sum -c` OK; the script reported glibc 2.38 for `ra2yr-native`, 2.38 for `ra2-engine.so` and 2.43 for `yr-engine.so` against the claimed 2.43, no non-system RPATH/RUNPATH, no missing libraries, no sampled code or resource from either `game.exe` or `gamemd.exe`, and all notice files present; SOURCE.txt names commit d04b664 (same tree as the rebased fffaf53). Extracted the tarball to `/tmp/ra2-verify/unpacked q 'x' $home`: `install-desktop.sh` wrote an entry whose Exec quoted the awkward path, `desktop-file-validate` passed, and `--uninstall` removed the entry and icon; from that extract `ra2yr-native --game=ra2` and `--game=yr` with `--data-dir /home/vash/Games/.yrcombined --run-to=menu --run-seconds=60 --write-dir` (RA2_NATIVE_IGNORE_FOCUS=1, SDL_AUDIO_DRIVER=dummy) each reached the `menu` milestone and exited 0, with the extract's file list, sizes and mtimes unchanged; the glibc guard was made to fail on purpose with `RA2_LINUX_GLIBC=2.42` (exit 1 naming yr-engine.so 2.43). The branch was force-pushed to `fork` (aquasock) replacing the old `c9a50cb`, and PR #32 (`Linux: the release tarball (make_release_linux.sh and install-desktop.sh)`) is open against `meastes/redalert2-modern` `main` from `aquasock:linux-release-tarball`, three commits and eight files, not a draft. Limits: the scripted runs reached the main menu only (no played session, audio on the dummy driver), and the interactive first-run prompt from a menu launch was not exercised. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 91 and the log holds 92 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

PR #32 awaits upstream review and, with it, whether the maintainer cuts a release carrying the Linux asset; when he does, the release notes' "No Linux download yet" line (written in v0.1.6-preview) will need updating. The worktree at `/tmp/tarball-pr` holds the branch and the build (`build/release/linux-one`); `/tmp/ra2-verify` holds the extraction and logs. `main` is unchanged apart from this entry and still diverged from upstream (110 ahead, 104 behind `origin/main`); the other open items from entries 84-91 are unchanged.

#### Files Modified:

None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 93 COMMIT Unreleased 2026-12-17T17:10:00-07:00

#### Coming From:

Unreleased 3338c0f

#### Purpose:

Converge fork main onto upstream main f94dd5b, carrying only the fork's own fixes, features and notes that upstream lacks.

#### Outcome:

Fork `main` was rebuilt on origin/main f94dd5b rather than on its parallel Dec 8-17 history. Dropped as superseded upstream: the early Linux port in CMakeLists, build.sh, platform/linux, port/src/os_linux.cpp, the link/data tools and the YR Linux glue (PR #4 and #29), the PIE bias in original_save.cpp (upstream uses dl_iterate_phdr), the P111 surface lock (upstream PR #20, issue 16), the save-id fix (872c773), the swizzle guard (PR #23), the closed-control repaint (PR #18), wheel scrolling partial (PR #21), the YR movie list (PR #8), the menu-zoom test (PR #17), the pause-screen test fix, the picker wording and the Linux tarball script from main (PR #32 carries it). Carried onto upstream as one commit: scale-movies enhancement (enhancements.cpp, host.cpp, win32_port.hpp, bink.cpp), Options slider drag flags (host.cpp), one present per display refresh plus RA2_NATIVE_PRESENT_COUNT (host.cpp), dialog list scrolling by LB_SETTOPINDEX, WM_KEYDOWN list keys and canonical class names (user32.cpp), click-outside-the-menu suppression (user32.cpp), video mode list nominal size (ddraw_dsound.cpp, zoom_native.inc), fullscreen/resolution-change texture reset and pending-present drop (host.cpp, user32.cpp), lock on an empty surface returning DDERR_SURFACELOST and the P109 dsaurafce row, the P110 GameInFocus gate row, YR glue definitions NukeFlash::IsFadingIn, ChronoScreenEffect::Active, PsyDom::Active, OwnerDraw::WideToCharString, INIClass::GetTechnoType and HouseClass::IonSensitivesShouldBeOffline (yr/glue/yr_twins.cpp), HOST-013 focus default (host.cpp), GAME-015 ldprgmgr null check and the ownrdraw WM_TIMER fix in both trees, RA2_NATIVE_SOFTWARE_RENDER (CMakeLists, host.cpp), RA2_NATIVE_PRESENT_TRACE (host.cpp), the YR test RA2MD.INI pinning, docs/perf-skirmish.md, the README Performance section, tools/play_session.sh and the .ai folder. README/PLAYING carry the unfocused-play note. Built clean with `RA2_BUILD_DIR=/tmp/converge-build/linux-one ./build.sh linux-one` (clang 21, lld, system SDL3) and both games reached the `menu` milestone (exit 0) with `--data-dir /home/vash/Games/.yrcombined --run-to=menu`. `tools/check_tree.py` clean. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 92 and the log holds 93 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

Force-push the converged `main` to `fork` and keep the old `main` sha `3338c0f` in mind; PR #32 and its branch are based on upstream main and unaffected. Open PRs for the fork-only fixes if they are wanted upstream (moviescale, slider drag, present throttle, list scrolling, click suppression, nominal video mode, render reset, P110/P109, YR twins, focus default, ldprgmgr, ownrdraw, software renderer). The other open items from entries 84-92 are unchanged.

#### Files Modified:

- CMakeLists.txt
- README.md
- docs/PLAYING.md
- docs/perf-skirmish.md
- platform/sdl/enhancements.cpp
- platform/sdl/host.cpp
- port/include/ra2port/win32_port.hpp
- port/src/bink.cpp
- port/src/ddraw_dsound.cpp
- port/src/user32.cpp
- ra2/fixups.json
- ra2/glue/zoom_native.inc
- yr/fixups.json
- yr/glue/yr_twins.cpp
- yr/tests/yr_interface_size.py
- yr/tests/yr_map_zoom.py
- yr/tests/yr_skirmish_score.py
- tools/play_session.sh

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 94 COMMIT Unreleased 2026-12-17T23:47:00-07:00

#### Coming From:

Unreleased e51f6c5

#### Purpose:

Run the ctest suite against the converged Linux build, fix the test-side and host-side problems it found, and record the full results and what remains unfinished.

#### Outcome:

Built the converged tree clean in `build/conv` (`./build.sh linux-one -DRB_DATA_DIR=/home/vash/Games/.yrcombined -DRA2_NATIVE_YR_DATA_DIR=/home/vash/Games/.yrcombined`; clang 21, lld, system SDL3) and ran the suite by label on `/home/vash/Games/.yrcombined` (167 tests). **Passed as-is:** `static` 5 of 5; `ra2-quick` 17 pass and 2 skipped (`ra2-native-resave`, `ra2-native-original`, no original saves in the install); YR and one-game rows (51, everything but campaign-won/soak/LAN/wine) 50 pass and one fail (`yr-native-controls`); `ra2-main` 27 pass, 3 skipped (touch-cross rows) and two fails (`ra2-main-shell-options`, `ra2-main-menu-movie`); `ra2-native-soak` (420 s), `ra2-native-walls` (78 s), `ra2-native-planning-click` (24 s), `ra2-native-frame-clock` (50 s), `ra2-native-chain-allied` (395 s), `ra2-native-chain-soviet` (391 s), `mission-soak-yr-allied` (201 s), `mission-soak-yr-soviet` (200 s), `yr-native-lan-lobby` (52 s) and `yr-native-lan-pair` (190 s); `yr-native-lan-pair-wine` skipped. **Fixed in tests:** `yr-native-controls` failed on this installation because the game took the install's 1280x720 `RA2MD.INI` and the 800x600 click coordinates missed; `yr/tests/yr_controls.py` now writes `[Video] ScreenWidth=800 ScreenHeight=600` into the write folder's `RA2MD.INI` as `yr_interface_size.py`, `yr_map_zoom.py` and `yr_skirmish_score.py` already do (rerun: pass, 241.08 s). `ra2-main-shell-options` failed because `tests/shell_paths.py`'s `ini_options` opened only `w/RA2.INI` while the Linux install names the file `ra2.ini`; it now accepts either spelling (also failed identically on a clean upstream `f94dd5b` RA2-only build; rerun: pass). `ra2-main-menu-movie` failed on the converged build only (passes 3 of 3 on upstream `f94dd5b`): the carried-over one-present-per-display-refresh throttle leaves one loading-screen frame (the RA2 splash with "Loading..." top-left, which has red in the button column) in the dumps just before the startup movie, and the test took the first red frame as the main menu; `tests/menu_movie.py` now starts at the first pair of consecutive red frames (passes, and still passes on the upstream dumps; disabling the throttle also made it pass, which confirmed the diagnosis). **Fixed in the host:** `ra2-native-window-resize` failed under the throttle with no screenshots taken (`ra2port_screenshot` calls `present_now(nullptr, ...)` and we returned early before drawing/dumping); `platform/sdl/host.cpp`'s throttle now applies only to a new picture (`pixels != nullptr`) so a re-present (redraw, screenshot) is never held (rerun: pass, 71.04 s). **Failed and not the convergence's doing:** all 24 `ra2-native-campaign-won-*` replays failed (lost at the recorded tick or no end in 900 s); `campaign-won-all01` and `campaign-won-sov07` re-run on the clean upstream `f94dd5b` build fail identically (`game over at tick 12393 (lose)` and `16065 (lose)`). The YR `yr-native-campaign-won-*` rows tried so far also fail: `all01` lost at tick 544602, `all03` ran the replay to its 28362 "game over: won" line without the game ending (2400 s timeout), `all04` lost at tick 38697, and `all05` was still running (replay to tick 132325 of 132330, its "game over: won" line reached, no end) when the batch was stopped at the user's request after 3 of 18 rows; the wine rows were not reached. Counts of the interrupted 62-row batch: 39 done (6 pass, 8 skip, 24 campaign-won failed, window-resize failed then fixed), 23 not run. Worth keeping from the run: `build/conv` holds the build and each test's work folder, `/tmp/upstream-build` the clean upstream RA2 baseline, and the four files changed (`platform/sdl/host.cpp`, `tests/menu_movie.py`, `tests/shell_paths.py`, `yr/tests/yr_controls.py`) are in this commit. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 93 and the log holds 94 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

Investigate the failing campaign-won replays (`ra2-native-campaign-won-*` all 19, and the YR `yr-native-campaign-won-*` rows) on Linux: they fail on upstream `f94dd5b` as well, so the question is whether Linux replays step-replay differently (fixed ticks, the `@^` object-id points, or a Linux build difference) or the recordings assume the Mac build; the YR rows `all05`, `sov01`, `sov02`, `sov03`, `sov06`, `sov07` and the wine rows are still unrun. `build/conv` and `/tmp/upstream-build` remain for the next session. PR #32 and the open items from entries 84-93 are unchanged.

#### Files Modified:

- platform/sdl/host.cpp
- tests/menu_movie.py
- tests/shell_paths.py
- yr/tests/yr_controls.py

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 95 COMMIT Unreleased 2026-12-18T11:56:00-07:00

#### Coming From:

Unreleased b9e7a07

#### Purpose:

Finish the rows left unrun when last night's 62-row batch on the converged Linux build was stopped, and record each result.

#### Outcome:

Ran the remaining rows in `build/conv` against `/home/vash/Games/.yrcombined`: `yr-native-campaign-won-all05`, `sov01`, `sov02`, `sov03`, `sov06`, `sov07` and `yr-native-lan-pair-wine` with the nine `yr-native-campaign-won-wine-*` rows. The wine rows ran and all skipped (exit 77) because `RA2_NATIVE_YR_WINDOWS_EXE` is empty in `build/conv`, so there is no Windows build to put under Wine; `yr-native-lan-pair-wine` 0.06 s and the nine campaign-won-wine rows 0.03-0.04 s each, in `/tmp/ctest-yr-won-rest.log` and the ctest output. All six YR campaign-won rows failed, the same failure shape as the three YR rows tried last night and the 24 RA2 rows: `all05` 2400.44 s, replay ran to its last tick 132330 with no game over (exit 2); `sov01` 2400.45 s, replay reached 66933 with no game over; `sov02` 2400.41 s, reached 9858 with no game over; `sov03` 2400.47 s, reached 50790 with no game over; `sov06` 2400.45 s, reached 120111 with no game over; `sov07` 90.40 s, lost at tick 29249 (step-replay: game over (lose)) with all ten of its save points not written. Work folders are `build/conv/tests/yr-campaign-won-*`; the run log is `/tmp/ctest-yr-won-rest.log`. Also confirmed from last night's directories that `mission-soak-yr-allied` and `mission-soak-yr-soviet` completed (7 missions each, code 0, no faults or desyncs in `soak.json`) and `yr-native-lan-lobby` and `yr-native-lan-pair` completed (the pair's frames reached 2999 with equal CRCs in `yr-lan-pair/Alpha/run.log`). The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 94 and the log holds 95 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

All 23 rows of the interrupted batch now have a result. The open item remains the failing campaign-won replays: all six YR rows here and the three YR rows tried last night (all01, all03, all04) fail (RA2's 24 fail identically on upstream `f94dd5b`), so the question is whether Linux step-replay differs from the recordings' Mac build (fixed ticks, the `@^` object-id points, or a Linux build difference) rather than anything the convergence introduced. No Windows build exists in `build/conv`, so the wine rows need `./build.sh yr-windows` (or a copied build) and `RA2_NATIVE_YR_WINDOWS_EXE` before they can run.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 96 COMMIT Unreleased 2026-12-18T15:52:00-07:00

#### Coming From:

Unreleased 6987fba

#### Purpose:

Investigate why the wine rows reported failure and establish whether the campaign-won replay failure is wine-specific.

#### Outcome:

The ten wine rows had not failed: they skipped (exit 77) because `RA2_NATIVE_YR_WINDOWS_EXE` was empty in `build/conv` and no Windows build existed on disk, so ctest printed `skipped: no Windows build given (--binary-b)` and `skipped: no Windows build (--binary)`. Downloaded SDL 3.4.2 (`https://libsdl.org/release/SDL3-3.4.2.tar.gz`, SHA-256 `ef39a2e3f9a8a78296c40da701967dd1b0d0d6e267e483863ce70f8a03b4050c`), extracted it into `toolchains/SDL3-3.4.2`, configured `build/windows` with `cmake -S . -B build/windows -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/llvm-mingw-x86_64.cmake -DRA2_LLVM_MINGW=toolchains/llvm-mingw-20261020-ucrt-ubuntu-22.04-x86_64 -DRA2_SDL_SOURCE=toolchains/SDL3-3.4.2 -DRA2_NATIVE_YR=ON`, and built the `YRNative` and `yr-native` targets (PE32+ x86-64 console, 17,750,016 bytes, build exit 0; ld.lld duplicate-symbol warnings only). Reconfigured `build/conv` with `-DRA2_NATIVE_YR_WINDOWS_EXE=/run/media/vash/GIT/redalert2-modern/build/windows/yr-native.exe` (build-folder cache only, no tracked file changed). Ran all ten wine rows four at a time (`wine-batch.sh`, `xargs -P4`), after deleting the earlier aborted work folders and prefixes. `yr-native-lan-pair-wine` passed in 198.64 s. All nine `yr-native-campaign-won-wine-*` rows failed, with the same outcomes and ticks as the native Linux rows: all01 lost at tick 544602 (289.66 s), all03 no end at tick 28362 (2406.43 s, 2400 s run limit), all04 lost at tick 38697 (76.37 s), all05 no end at tick 132330 (2404.34 s), sov01 no end at tick 66933 (2404.27 s), sov02 no end at tick 9858 (2406.47 s), sov03 no end at tick 50790 (2404.74 s), sov06 no end at tick 120111 (2404.67 s), sov07 lost at tick 29249 (109.08 s). Since the Windows build under Wine reproduces the Linux native failures tick for tick, the campaign-won replay failure is not Linux-specific and not wine-specific: it is the same pre-existing replay divergence seen on the Linux rows. Results in `/tmp/ctest-wine-yr-*.log`; work folders under `build/conv/tests/yr-campaign-won-wine-*`. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 95 and the log holds 96 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

Debug the campaign-won replay divergence itself, now known to be platform-independent (RA2's replays fail on a Mac-recorded recording, YR's fail identically on Linux and on the Windows build under Wine): compare the recording's expected state with the replayed run to find the first diverging tick. The Windows build (`build/windows/yr-native.exe`) and `RA2_NATIVE_YR_WINDOWS_EXE` in `build/conv` remain for wine rows; no tracked files changed in this cycle.

#### Files Modified:

None.

#### Status:

- Build: PASS
- Deployment: N/A
- User Test: N/A

---

## 97 COMMIT Unreleased 2026-12-18T18:16:00-07:00

#### Coming From:

Unreleased a3dc554

#### Purpose:

Investigate why the campaign-won replays fail on Linux and establish the cause before changing code.

#### Outcome:

The Yuri's Revenge failure is the data folder, not the build: `/home/vash/Games/.yrcombined` lacked `expandmd01.mix`, the patch mix of YR's official 1.001 update (the same file sits in `/home/vash/Games/expandmd01.mix`, outside the combined folder). Linking it in (`/home/vash/Games/.yrcombined/expandmd01.mix -> /home/vash/Games/expandmd01.mix`) made all nine `yr-native-campaign-won-*` ctests pass at their recorded ticks in `build/conv`: all01 32,608, all03 28,362, all04 72,717, all05 132,330, sov01 66,933, sov02 9,858, sov03 50,790, sov06 120,111, sov07 174,227 (ctest results in `/tmp/yr-ctest-summary.txt`, logs `/tmp/ctest-yrfix-yr-native-campaign-won-*.log`; run four at a time). No source code changed. For Red Alert 2 the replay IDs are consistently one higher in the recordings than in our run: the recording's first click at tick 901 is `@^1018554`, our Tanya has ID 1018553 (gdb over `build/conv/ra2-native`: Technos vector, ID is at TechnoClass +0x20), and every initial object ID is likewise one lower than the replay's (e.g. the DREDs our 1018523/1018526/1018529/1018532 vs recorded 1018524/1018527/1018530/1018533), so the clicks miss and the mission runs on to its loss. The same run shows our RA2 data folder is only partly patched to 1.006: `language.mix` differs from the Allied disc's CAB copy (patched), but `ra2.mix` is byte-identical to the unpatched disc (`/tmp/isoext/cab/ra2.mix` extracted from the ISO's `INSTALL/Game1.CAB`, SHA-256 `adea10f3…` in both; `language.mix` SHA-256 `30345ccc…` on disk vs `1e568782…` in the CAB). The official 1.006 patch (`RA21006EN.EXE`, MD5 `43c5a0a6d05179efba12cd161d1f42c7`) lists game.exe, language.mix, mph.exe and ra2.mix as its files, and the install folder lacks `mph.exe` and `ra2.exe` (they are on the disc); the patch evidently stopped at the missing files before `ra2.mix`, leaving `game.exe` and `language.mix` patched only. No Wine was used for this finding (the patch was not re-run; the disc and patch were only read), and the RA2 replays were not rerun against patched `ra2.mix` because no patched copy exists on this machine. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 96 and the log holds 97 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

Complete the Red Alert 2 data folder's 1.006 patch: run `RA21006EN.EXE` against a copy of the folder that also holds the disc's `ra2.exe` and `mph.exe` (or otherwise obtain the 1.006-patched `ra2.mix`), then rerun the 24 `ra2-native-campaign-won-*` ctests on `build/conv`. The YR campaign-won rows have no code issue; the `expandmd01.mix` link in `.yrcombined` is the complete fix for them.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 98 COMMIT Unreleased 2026-12-18T18:42:00-07:00

#### Coming From:

Unreleased f6607f3

#### Purpose:

Complete the 1.006 patch of the Red Alert 2 data folder and verify the campaign-won replays.

#### Outcome:

Re-ran Westwood's official 1.006 patch (`RA21006EN.EXE`, MD5 `43c5a0a6d05179efba12cd161d1f42c7`) under Wine in the existing `~/.wine-ra2patch` prefix after copying the unpatched disc files (`game.exe`, `Ra2.exe`, `mph.exe`, `language.mix`, `ra2.mix`) to `/tmp/ra2-patch` and pointing the prefix's `HKLM\Software\Westwood\Red Alert 2` and `...\Wow6432Node\...` `InstallPath`/`Version` values at `Z:\tmp\ra2-patch`. The patch reported "Patch successful" and actually rewrote the CAB-extracted copies in place: `/tmp/isoext/INSTALL/` into which the patch had walked via `Z:\tmp\isoext\INSTALL\game.exe` (its search for `game.exe` found `tmp\isoext\INSTALL` before `tmp\ra2-patch`): `/tmp/isoext/INSTALL/mph.exe` 73,728 -> 77,824 bytes (`a8206165…`), `/tmp/isoext/cab/ra2.mix` 281,074,192 -> 281,888,480 bytes, SHA-256 `896a8b64f9f1bb8ad5e0bc64fc0b8ea8c84112494761ea1a43478d10c5ef9914`, and the extracted `language.mix` unchanged at `1e568782…` (the 1.001 install already had its patched `language.mix`, `30345ccc…`). Installed the patched `ra2.mix` as `/home/vash/Games/.yrcombined/ra2.mix` (the unpatched hardlink to `YurisRevenge/ra2.mix` was removed; `RedAlert2/ra2.mix` stays unpatched on disk). Then `ra2-native-campaign-won-all01` passed in 29.91 s, and all 24 `ra2-native-campaign-won-*` ctests passed, four at a time (summary `/tmp/ra2-ctest-summary.txt`, 24 rows `EXIT=0`; logs `/tmp/ctest-ra2won-*.log`). Re-verified the 9 `yr-native-campaign-won-*` rows with the patched `ra2.mix` underneath (that game reads `ra2.mix` and `ra2md.mix`): all 9 pass (`/tmp/yr-ctest-summary2.txt`, logs `/tmp/ctest-yrfix2-*.log`). Together with entry 97's `expandmd01.mix` link, the Linux native suite now has no campaign-won failures: 33 previously failing rows now pass with no source change; only the 5 data/install skips recorded in entry 94 remain. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 97 and the log holds 98 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

No campaign-won work remains on Linux. The `.yrcombined` folder now holds `expandmd01.mix` (symlink) and the 1.006-patched `ra2.mix` (281,888,480 bytes, SHA-256 `896a8b64…`); `YurisRevenge/ra2.mix` and `RedAlert2/ra2.mix` remain the unpatched copies. The remaining Linux-native failures are none; the suite's other open items are the 5 skips from entry 94 and the previously listed open items from entries 84-96.

#### Files Modified:

None.

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 99 COMMIT Unreleased 2026-12-18T19:16:00-07:00

#### Coming From:

Unreleased 9a7214a

#### Purpose:

Clear the five skipped Linux Native rows (two save-loading routes and three touch-crossing routes).

#### Outcome:

Two of the five were data-folder gaps, three were the check's own assumption about the loaded view. `ra2-native-resave` and `ra2-native-original` skipped because `ALL01T.sav` was not in the data folder; the user's five saves live in `/home/vash/Games/RedAlert2` (the RA2-only folder) and never came into the combined `.yrcombined` folder used by the checks. Symlinked `/home/vash/Games/.yrcombined/ALL01T.sav` and `ALL02S.sav` to the `RedAlert2` copies and regenerated `build/conv/test-data` (`ra2/tools/ra2_test_data.py`): both pass (`resave` 125.75 s, `original` pass; `/tmp/skips-summary.txt`). The three `ra2-main-touch-cross-*` rows then ran and failed: loading `ALL02S.sav` restores the saved view at 1024x768, where Tanya and the GIs at (121,115)/(123,115) are 30-100 px below the 856x736 tactical view, so every tap fell outside the view (`@E1 is at 413,772, outside the tactical view`). The test assumed the view centered on the mission units (as the Mac's 1440x900+ window or the iOS screen did). Fixed in `tests/touch_input.py`: `CROSS_PAN` holds Down and Left for 20-40 frames before the taps to pan the eased view to the mission start; the frame windows in `cross_problems` and the case FRAMES moved to match (cross-classic/modern 240, cross-mouse 180). With that all three pass (`cross-classic`, `cross-modern`, `cross-mouse` pass; `/tmp/ctest-skip2-*.log`), and the five-row ctest rerun is 5 of 5 exit 0 (`/tmp/skips-summary2.txt`). The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 98 and the log holds 99 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

The Linux-native suite now has no skips and no failures: 167 tests, the 33 campaign-won rows passing after the data fixes of entries 97-98, and these 5 passing. The log is at 99 of 100 entries and the next entry will archive it first. Open items remain those of entries 84-96: the owner's acceptance of lane P111, the audio and LAN open items, and the release PRs.

#### Files Modified:

- tests/touch_input.py

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---

## 100 COMMIT Unreleased 2026-12-18T19:05:00-07:00

#### Coming From:

Unreleased 575f9ca

#### Purpose:

Record the results of the converged Linux-native test cycle in the Linux port notes.

#### Outcome:

`docs/linux-port-notes.md` gained a paragraph in its Status section recording the converged-tree run of 2026-12-18 (`build/conv`, upstream main `f94dd5b` with the fork's fixes, `/home/vash/Games/.yrcombined`): the whole Linux-native suite passes, 167 tests, no failures and no skips; the three test fixes and the present-throttle host fix from core-log entry 94; the five rows that had skipped on the install now passing with the user's saves present and the touch-cross pan fix; and the 33 campaign-won rows passing once the game folder was completed. It names what the folder needs on Linux, found by the suite (entries 97-99): the YR 1.001 patch's `expandmd01.mix` beside `ra2md.mix`, the Red Alert 2 1.006 patch's `ra2.mix` (281,888,480 bytes), and the user's own `ALL01T.sav` and `ALL02S.sav` for the save and touch-cross rows (the cross scripts pan the view down and left with the arrow keys first, since the `ALL02S` save's view does not show Tanya and the GIs at 1024x768). The Known issues heading now says those failures were on 0.1.5 on a CachyOS desktop and that the converged run did not see them; the Not done yet bullet on a 0.1.5 full run points to the Status section's converged-tree run. The core-syntax audit was performed: `.ai/core.md` is unchanged and shows no diff, this entry carries the six canonical sections in order ending with `---`, its number follows entry 99 and the log holds 100 entries against the 100-entry limit, it lists no `.ai/` path under Files Modified, and no settled history was rewritten.

#### Next Steps:

The active log is at its 100-entry limit: the next entry must first archive `.ai/core-log.md` as a timestamped tar.gz under `.ai/archived_logs`, clear the log, and add the handoff as entry 1 (core.md, core-syntax.md). No other work remains from this cycle: the 167-test Linux-native suite passes on `build/conv` with `/home/vash/Games/.yrcombined` as completed (expandmd01.mix linked, 1.006-patched ra2.mix, ALL01T.sav and ALL02S.sav linked).

#### Files Modified:

- docs/linux-port-notes.md

#### Status:

- Build: N/A
- Deployment: N/A
- User Test: N/A

---
