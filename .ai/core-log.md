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
