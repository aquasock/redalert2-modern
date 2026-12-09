# redalert2-modern

Red Alert 2 and Yuri's Revenge as native apps for the Mac (Apple silicon), iPhone/iPad, Windows (x86_64) and Linux
(x86_64). Red Alert 2 is built from the **rebuild tree** of
redalert2-decomp: C++ reconstructed from the base Red Alert 2 executable (1.006) and checked there against it
function by function, here compiled by modern clang — for arm64 on the Mac and iPhone, and for x86_64 on Windows and
Linux — on an SDL3 platform layer. No emulation, Wine, Rosetta or original code runs.

**You need your own copy of the game.** Nothing of the game is in this repository or in the apps it builds: no
executables, mix files, movies, maps, tables or saves. The apps ask for your installed Red Alert 2 folder the
first time they start (the Mac: a folder; iPhone/iPad: the Files picker, copied once into the app) and read the
game's files and the data the original executables store from your own `game.exe` (and `gamemd.exe` for Yuri's Revenge)
at run time. Supported
`game.exe` builds are listed in `port/include/ra2port/game_builds.hpp` (the base 1.006 executable of 4,485,392
bytes, and copies whose data is unchanged, such as the signed 4,489,184-byte no-CD build). The CD check is skipped.

**Playing it:** see [docs/PLAYING.md](docs/PLAYING.md). **Installing on iPhone/iPad:** see [docs/INSTALL-iOS.md](docs/INSTALL-iOS.md).

## Status

Red Alert 2 runs natively on all four targets. This table says how far each has been taken; it is not a
compatibility promise for any particular machine.

| Target | State |
| --- | --- |
| macOS (Apple silicon) | The reference platform. Built and played through the campaign, skirmish, saves and the combined RA2 + Yuri's Revenge app; every check in `Checks` below is written and run against it. |
| iPhone/iPad | Built and played on a device and in the Simulator, both games in one app. |
| Windows (x86_64) | Built and played on Windows 10/11; its automated checks also run under Wine on a Mac. |
| Linux (x86_64) | **New and less proven.** Built with clang, libc++ and lld, and played: Red Alert 2's intro movie, a skirmish, its in-game menus, audio on PipeWire, and a 1920x1080 widescreen mode all work, and a skirmish save written on Linux loads back on Linux. **Yuri's Revenge** builds and runs as its own binary (`yr-native`): the main menu, the Options and Movies screens, the campaign picker, the first Allied campaign mission played through to its end and saved, and a skirmish through an MCV deploy and unit orders all work. YR saves are OLE compound files and write correctly on Linux; they have not been opened on the Mac or Windows builds. Two Linux copies have also played a LAN game against each other on one machine (`ra2-main-lan-pair`: 5,200 frames with zero per-frame CRC differences). Not yet exercised on Linux: LAN between separate machines, and the rest of the played checks below. Saves have **not** been exchanged with the Mac or Windows builds in either direction, so whether a Linux save opens elsewhere is unverified. |

The Linux target is a native ELF build: no Wine and no emulation. Wine is only mentioned elsewhere in this file as
the way the Windows build's checks are run from a Mac.

## What is here

| Path | What |
| --- | --- |
| `vendor/ra2-rebuild/` | the rebuild's `src/` and `include/` at a pinned commit of redalert2-decomp, unchanged, with its `LICENSE.md`, `adopted.csv` (per-file origin), `symbols.tsv` (names and addresses) and `PIN` (commit and SHA-256 of every file) |
| `ra2/` | the Red Alert 2 build on that tree: the generator (`tools/ra2_units.py`), the clang fixups (`fixups.json`, each with its VC6 meaning), native glue for what the rebuild carries neither exact nor as a draft (`glue/`), data binding, the checks (`tests/`) and `ra2.cmake` |
| `port/` | the platform seams: Win32, DirectDraw, DirectSound, Winsock, OLE and the VC6 C runtime the game imports, on POSIX and SDL3 |
| `platform/` | the SDL host (window, input, touch, the first-run setup, the Enhancements page); `platform/win` is the Windows host (built by `./build.sh windows`, `yr-windows` and `windows-one`; played on Windows 10/11); `platform/linux` is the Linux host (built by `./build.sh linux`) |
| `vendor/ra2-decomp/`, `vendor/tibsun/` | the Yuri's Revenge tree (gibbo101/ra2-decomp) and the TibSun headers it falls back on, at pinned commits, unchanged, each with its `PIN` (`tools/update_yr_vendor.sh`) |
| `yr/` | the Yuri's Revenge port on that tree (`yr.cmake`: generated units, `fixups.json`, `glue/`, data binding, `tests/`), which uses none of Red Alert 2's game code, and the combined app (`combined.cmake`, `combined/`: both games behind one thin host, a toggle in each main menu); also the SDK headers and tools the Red Alert 2 build shares. Notes: `docs/yr-port-notes.md` |
| `cmake/` | the Windows cross-build (llvm-mingw toolchain file, `windows.cmake`) |
| `tools/` | link closure, data binding and layout tools, `update_rebuild.sh` (re-vendor), `check_tree.py` (hygiene) |
| `tests/` | the feature tests the played checks run (scripted input through the real menus) |
| `packaging/` | the Mac app bundle, the iOS bundle audit and device signing, the placeholder icon |
| `docs/ra2-port-notes.md` | the lane-by-lane record of the move onto the rebuild (from the decompilation repository; its paths name that layout; see History) |

Where everything came from, and the licences: `THIRD_PARTY.md`.

Internal names in the Red Alert 2 build keep an `rb`/`RB_` prefix (CMake variables and options such as `RB_DATA_DIR`
and `RB_IDENTITY_SRC`, environment variables such as `RB_IOS_UDID`, the glue files `ra2/glue/rb_*.cpp`, generated
files and the `__rb_init_func` section): it means "built from the rebuild tree". Targets, test names and labels use
`ra2-` (`ra2-native`, `ra2-quick`), as Yuri's Revenge uses `yr-`.

## Building

One command per platform. The Mac and iOS targets build on a Mac with Apple silicon; the Windows and Linux targets
have their own sections below.

| Command | Result |
| --- | --- |
| `./build.sh mac` | `build/mac/RA2.app`: Red Alert 2 for the Mac |
| `./build.sh ios simulator` | `build/ios-simulator/RA2YR.app`: the iPhone/iPad app, both games in one executable, for the Simulator (home-screen name "RA2"; bundle id `io.github.ra2native.RA2`, the old app's, so its saves, settings and imported files carry over; `-DRA2_ONE_BUNDLE_ID=` names another). `./build.sh ios simulator --ra2`: Red Alert 2 alone, `RA2.app` (bundle id `io.github.ra2native.RA2Single`) |
| `RA2_IOS_TEAM=<team id> ./build.sh ios device` | `build/ios-device/RA2YR.app`, signed for your devices |
| `./build.sh mac-one` | `build/mac/RA2YR.app`: Red Alert 2 and Yuri's Revenge in one Mac app |
| `./build.sh windows` / `yr-windows` | `build/windows/RA2Native.exe` / `YRNative.exe` (each self-contained) |
| `./build.sh windows-one` | `build/windows-one/RA2/`: both games for Windows, `RA2.exe` (the folder is the app) |
| `./build.sh linux` | `build/linux/ra2-native`: Red Alert 2 for Linux x86_64 |
| `./build.sh all` | mac, mac-one, ios simulator, windows, yr-windows and windows-one in turn |
| `packaging/make_release.sh` | `dist/`: the binary release (Mac zip, Windows zip, unsigned iOS .ipa, notes, SHA-256 sums; players: `docs/PLAYING.md`). Runs on a Mac |
| `packaging/make_release_linux.sh` | `dist/RA2-linux-x64.tar.gz` and its sums: `ra2yr-native` with both engine shared objects, a .desktop file, an icon and the notices. Runs on Linux, and only packages what it built there |

Prerequisites (the script downloads and installs nothing):

- Xcode (for iOS; the command line tools are enough for the Mac), CMake 3.24 or later, Ninja and Python 3
  (`brew install cmake ninja`).
- All builds: the llvm-mingw 20261020 macOS release (`llvm-mingw-20261020-ucrt-macos-universal`,
  github.com/mstorsjo/llvm-mingw) extracted, at `RA2_LLVM_MINGW` or under `toolchains/`. The game's Win32 and
  DirectX headers come from it at build time; nothing of it is copied or linked. A Linux build uses the same
  release's Linux edition instead (Building on Linux, below).
- All builds: the SDL 3.4.2 source, `RA2_SDL_SOURCE` or `toolchains/SDL3-3.4.2.tar.gz` (SHA-256 checked), except the
  Linux build, which uses the SDL3 its system package installs. iOS builds
  it statically into the app; windows-one as the one `SDL3.dll` beside the thin host and the two engine DLLs; the Mac
  as `libSDL3.0.dylib` in the app's Frameworks, with the deployment target `RA2_MAC_MIN` (default 13.0), so the Mac
  app runs on macOS 13 and later (lane P98). `RA2_MAC_SDL=system` uses Homebrew's SDL3 instead (`brew install sdl3`;
  the app then needs the build Mac's macOS).
- Windows: llvm-mingw (above) is also the cross compiler (`cmake/llvm-mingw-x86_64.cmake`); the executables link libc++
  statically and need only Windows 10 or later. The Windows build's checks (`ctest --test-dir build/windows`, label
  `ra2-wine`, and the YR and one-game rows) run the .exe under Wine when `RA2_NATIVE_WINE` names one, else skip.
- iOS device: your Apple team id in `RA2_IOS_TEAM` (never stored in Git) and a development profile Xcode has made
  that covers the app's bundle id (`io.github.ra2native.RA2` for the combined app,
  `io.github.ra2native.RA2Single` for `--ra2`'s RA2.app; a wildcard profile covers both);
  `packaging/ios_sign.py` signs. Install with `xcrun devicectl device install app --device <udid> build/ios-device/RA2YR.app`.

The Mac and Simulator apps are signed ad hoc; nothing is notarised or signed with a developer identity. The release
(`packaging/make_release.sh`) ships the Mac app ad-hoc signed and the iOS app unsigned, for players to sign with
their own Apple ID (`docs/PLAYING.md`).

The Linux release is its own script (`packaging/make_release_linux.sh`), because the Linux binaries have to be built
on Linux and `make_release.sh` packages from a Mac. It builds both games, writes `dist/RA2-linux-x64.tar.gz` with the
same licence and source notices, and asserts what the tarball requires: the newest `GLIBC_` symbol either binary asks
for must be no newer than the version it records (2.43 at present -- Red Alert 2 needs 2.42 for `pthread_gettid_np`,
Yuri's Revenge 2.43 for `sqrtf`, which the units' `-frounding-math` keeps out of line). It ships one program, `ra2yr-native`,
with Red Alert 2 and Yuri's Revenge as the two engine shared objects it loads, as the Mac and Windows releases do.

### Building on a Windows PC

The Windows targets (`windows`, `yr-windows`, `windows-one`) also build on a Windows 10/11 PC (x86_64). The Mac cross
build above is the one the checks run; a Windows host build makes the same programs. You need:

- llvm-mingw 20261020's Windows release, `llvm-mingw-20261020-ucrt-x86_64` (github.com/mstorsjo/llvm-mingw), extracted;
- the SDL 3.4.2 source, extracted;
- CMake 3.24 or later, Ninja and Python 3 on PATH;
- Git Bash (from Git for Windows) or MSYS2 for `build.sh`; or a plain shell and the CMake commands below.
- Developer Mode on (Settings, System, For developers), or an administrator shell: one build step (the save-layout
  dumps, `ra2/tools/ra2_original_layouts.py`) makes symbolic links in the build folder.

No macOS SDK is needed: where the Mac build asks it which C library headers to leave out of the rewritten Win32 headers,
a Windows host reads the same list from `yr/data/host_c_headers.txt` (`tests/host_paths.py` checks it against the Mac's
SDK). The build's tools find `llvm-nm`, `llvm-cxxfilt` and `clang++` in llvm-mingw's `bin` (`tools/host_tools.py`;
`RA2_NM` and `RA2_CXXFILT` name others).

In Git Bash or MSYS2, from the checkout:

```
export RA2_LLVM_MINGW=C:/ra2/llvm-mingw-20261020-ucrt-x86_64
export RA2_SDL_SOURCE=C:/ra2/SDL3-3.4.2
./build.sh windows-one        # build/windows-one/RA2/
```

Without bash (PowerShell; the same steps `build.sh windows-one` takes):

```
$env:RA2_LLVM_MINGW = "C:/ra2/llvm-mingw-20261020-ucrt-x86_64"
$env:PATH = "$env:RA2_LLVM_MINGW/bin;$env:PATH"
cmake -S . -B build/windows-one -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/llvm-mingw-x86_64.cmake `
      -DRA2_LLVM_MINGW="$env:RA2_LLVM_MINGW" -DRA2_SDL_SOURCE=C:/ra2/SDL3-3.4.2 -DRA2_NATIVE_YR=ON -DRA2_NATIVE_COMBINED=ON
cmake --build build/windows-one --target RA2YRNative ra2yr-native ra2-engine yr-engine
```

The game is `RA2.exe` (target `RA2YRNative`) with `ra2-engine.dll`, `yr-engine.dll` and `SDL3.dll` beside it in `build/windows-one`
(`build.sh` also copies the four, and the licence and source notices, into `build/windows-one/RA2/`). For Red Alert 2 alone:
the same configure without the two `RA2_NATIVE_` options and `--target RA2Native ra2-native` (`build/windows`).
Use forward slashes in the paths given to CMake. The Wine checks do not apply on Windows.

### Building on Linux

The Linux target (`linux`) builds Red Alert 2 as a native x86_64 ELF executable. It needs clang with libc++ and lld,
because the recovered code is written in VC6's dialect and needs a 16-bit `wchar_t` that libstdc++'s headers do not
carry. On Ubuntu 26.04 and later:

```
sudo apt install cmake ninja-build python3 clang lld libc++-dev libc++abi-dev libunwind-dev libsdl3-dev
```

All builds also read the Win32 and DirectX headers from llvm-mingw at build time, so extract any 20261020 release of
it (github.com/mstorsjo/llvm-mingw) at `RA2_LLVM_MINGW` or under `toolchains/`; the Linux release the project's own
Ubuntu packages name, `llvm-mingw-20261020-ucrt-ubuntu-22.04-x86_64`, is the one to pick. Nothing of it is copied into
the tree or linked into the game. SDL3 comes from the system package (3.2 or later; 3.4.2 is what is tested).

```
./build.sh linux                      # build/linux/ra2-native
RA2_DATA_DIR=<your game folder> ./build/linux/ra2-native --data-dir "$RA2_DATA_DIR"
```

The game reads the same folder the other targets read (`docs/PLAYING.md`), and `BINKW32.DLL` in it is needed for the
movies. Without it the game still runs and the movies play black, which the log says.

**Yuri's Revenge on Linux** has no `build.sh` target yet; configure a second build folder and build its own binary.
The same compiler, libc++ and llvm-mingw are needed, and the targets are `yr-native` (Yuri's Revenge alone) and
`yr-engine` (its engine module for the combined app). Ubuntu's clang packages are **versioned** (`clang-21`), and
`build.sh` picks whichever of `clang++`, `clang++-21`, `clang++-20`, `clang++-19` exists; name the same one here:

```
cmake -S . -B build/linux-one -G Ninja -DCMAKE_BUILD_TYPE=Release \
      -DRA2_NATIVE_YR=ON -DRA2_NATIVE_COMBINED=ON \
      -DCMAKE_C_COMPILER=clang-21 -DCMAKE_CXX_COMPILER=clang++-21 -DCMAKE_ASM_COMPILER=clang-21 \
      -DCMAKE_CXX_FLAGS=-stdlib=libc++ -DCMAKE_EXE_LINKER_FLAGS="-stdlib=libc++ -fuse-ld=lld"
cmake --build build/linux-one --target yr-native
./build/linux-one/yr-native --data-dir <your Yuri's Revenge folder>
```

**Yuri's Revenge needs Red Alert 2's files too.** It is an expansion: its data is split between its own `ra2md.mix`
and Red Alert 2's `ra2.mix`, and `Init_Bootstrap_Mixfiles` looks for `RA2.MIX` as well as `RA2MD.MIX` (the sub-mixes
`CONQMD.MIX`, `CONQUER.MIX`, `CAMEOMD.MIX` and `CAMEO.MIX` resolve inside those two). A folder holding only what is on
the Yuri's Revenge disc fails in two stages, neither of them clearly: with `ra2.mix` absent the game's screen layout
dereferences a null surface while loading its art and the process dies with no message at all; with `ra2.mix` present
but the rest of Red Alert 2's data missing it reaches "Failed to initialize. Please reinstall." Install both games
into **one** folder, as the 2001 installer did, and point `--data-dir` at it. On Linux the two directories can simply
be merged (hard links are enough); the reference layout is a single directory holding both games' files.

One behaviour to know when running it without a desktop, from a script, or over a remote session: the game's own
startup movie pauses itself while its window does not have input focus, so a run whose window never gets focus waits
at the movie indefinitely. Set `RA2_NATIVE_IGNORE_FOCUS=1` for an automated run. Every test in `tests/` does.

## Running from a build folder

```
RA2_DATA_DIR=<your game folder> ra2/tools/ra2_run.sh --bin build/mac/ra2-native menu 60    # to the main menu
RA2_DATA_DIR=<your game folder> ./build/linux/ra2-native --run-to=menu --run-seconds=60     # the same on Linux
RA2_DATA_DIR=<your game folder> ra2/tools/ra2_ios.sh run <simulator udid> 90                # the Simulator app
RA2_DATA_DIR=<your game folder> ra2/tools/ra2_ios.sh run-imported <simulator udid>          # the device's import path
```

The game never writes to your installation: a test run writes to `--write-dir`; the app keeps its own files in
`~/Library/Application Support/RA2Native` (Mac), its container (iOS), `%APPDATA%\RA2Native` (Windows) or
`~/.local/share/RA2Native` (Linux).

## Checks

```
ctest --test-dir build/mac -L static                       # hygiene (no game needed)
ctest --test-dir build/mac -R ra2-native-original-layouts  # save-format field maps (no game needed)
cmake -S . -B build/mac -DRB_DATA_DIR=<your game folder> && ctest --test-dir build/mac -L ra2-quick
```

The same commands work against `build/linux`, which registers the same tests for the Linux binary except the
`ra2-wine` rows. Of the played checks, `ra2-main-lan-pair` has been run there and passes; the rest have not, so treat
a failure in one of those as a finding to record rather than a regression: see `.ai/core-log.md`.

The played checks (labels `ra2-quick`, `ra2-main`, `ra2-campaign`, `ra2-campaign-won`, `ra2-resaves`, `ra2-chain`; `ra2-ios` with
`-DRB_IOS_UDID=<simulator>`) run the game through its real menus with scripted input and skip (77) without your
game. Frame identity against the decompilation's src-based port (`ra2-identity`, and the differential gate `ra2-gate`:
campaign missions, skirmish set-ups, order scripts, saves both ways; `ra2/tests/ra2_gate.py`) is added only with
`-DRB_IDENTITY_SRC=<its ra2-native>`. What is not the same code as that port, by game area: `docs/differences.md`;
the user's own bug reports checked here: `docs/regressions.md`. `ra2-campaign-won` replays campaign missions won through the step server (the game paused and advanced by ticks for a
scripted or agent player, `ra2/tools/ra2_step.py`, `ra2/glue/stepserver_native.inc`): the recorded inputs and ticks in
`ra2/tests/campaign/`, the win and score screen as the pass. An AddressSanitizer build (`-DRA2_NATIVE_ASAN=ON`, in its own build folder) adds `ra2-asan`: two of those replays,
which must also run with no AddressSanitizer report. A float-cast-overflow build (`-DRA2_NATIVE_UBSAN_FLOAT=ON`, its own folder) adds `ra2-ubsan` (every won replay) and `yr-ubsan` (the YR mission soaks and won replays), which must run with no out-of-range floating-to-integer conversion reported. Yuri's Revenge and the combined app (configure with `-DRA2_NATIVE_YR=ON -DRA2_NATIVE_COMBINED=ON`, as `./build.sh mac-one`
does) add `yr-native-*` (YR alone, all automated runs rather than played: skirmishes, saves in gamemd.exe's format, the start of both campaigns, the enhancements, LAN) and
`one-game-*` (the toggle both ways, saves after a swap, the menus' backdrop); `-DRA2_ONE_IOS_SIM=ON` adds `one-game-ios-*`
(label `one-ios`: the iOS app in the "RA2 Duo Validation" Simulator; any Simulator name works). They read the same installation, which needs
Yuri's Revenge installed. `python3 tools/check_tree.py --game-exe <your game.exe>` also proves that no
piece of the executable's code or resources is in the tree.

## History

The port began on 2026-11-23 as a trial on redalert2-decomp's `ports-on-rebuild` branch (lanes P1 to
P11): the native ports moved from the decompilation's `src/` tree onto its rebuild tree, checked frame for frame
against the src-based port that had been played until then. It moved to this repository at lane P11 and is now the
port; the src-based port (the old port) matters here only for history and for the optional identity checks
(`RB_IDENTITY_SRC`). `docs/ra2-port-notes.md` is that branch's record, kept as written under a short preface.

The Linux target was added on 2026-12-08 (`platform/linux`, `port/src/os_linux.cpp`, and ELF branches in the link
tools), and first reached the main menu with the original 1.006 `game.exe` the same day. Yuri's Revenge followed on
the same day: it needed its own Linux branches in `yr/` (the COFF label function, the LP64 header rewrites, the ELF
initialiser section, the alias spelling) and, in this port, six functions `ra2-decomp` declares and never defines
(`yr/glue/yr_twins.cpp`, each body read out of `gamemd.exe` or the RA2 twin). `.ai/core-log.md` records both cycles.

## Updating the rebuild

`tools/update_rebuild.sh <redalert2-decomp checkout> <commit>` re-vendors `vendor/ra2-rebuild` and rewrites its
`PIN`. Fixups that no longer match stop the configure; fix them, build, and run the played checks before
committing the new pin.

## Licence

GPL-3.0-or-later (`LICENSE`). The vendored rebuild keeps its own notices and `LICENSE.md` (the GPL plus Electronic
Arts' section 7 terms, which grant no right to EA's trademarks). Red Alert 2 is Electronic Arts' game; this
project is not affiliated with or endorsed by Electronic Arts.
