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
