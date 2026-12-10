# Playing RA2

<!-- SPDX-License-Identifier: GPL-3.0-or-later -->

RA2 runs Red Alert 2 and Yuri's Revenge natively on the Mac, on Windows, on Linux and on iPhone/iPad. RA2 includes no
game data. It reads the files of a copy of the game you own. This guide covers getting a supported copy, pointing RA2
at it on each platform, and opening the downloads, which are not signed by Apple or Microsoft. The release is a
**preview**: read the known issues at the end.

RA2 is an unofficial, fan-made port. It is not affiliated with, endorsed by, or sponsored by Electronic Arts Inc.
"Command & Conquer" and "Red Alert" are trademarks of Electronic Arts Inc.

## 1. Get a supported copy of the game

RA2 needs the files of the **Windows** version of Red Alert 2. Yuri's Revenge, the expansion, is optional. RA2 checks
the game's `game.exe`, and `gamemd.exe` for Yuri's Revenge, and accepts only the builds below. It reads their tables
and dialogs at fixed places, and any other build would give wrong data.

| Your copy | Status |
| --- | --- |
| **Steam**: *Command & Conquer: The Ultimate Collection* (Red Alert 2 and Yuri's Revenge) | supported |
| **EA app** (formerly Origin): *The Ultimate Collection* | works: checked on a real install (Red Alert 2 1.006 signed game.exe and Yuri's Revenge 1.001 gamemd.exe, both read like the retail builds; the Windows build played both games there). |
| **Retail CD**, English, patched to **1.006** (Yuri's Revenge: patched to **1.001**) | supported |
| Retail CD, English, **not patched** (1.000 or 1.001) | refused until you install the official 1.006 patch (next section) |
| *The First Decade* collection | not checked; probably refused |
| Retail CDs in other languages (German, French, Korean, Chinese, ...) | refused: their translated dialogs make a different build |
| The 2001 Mac version of Red Alert 2 | not usable: RA2 reads the Windows game's files |

Steam and the EA app install the game only on Windows. On a Mac or an iPhone you copy the installed folder from a
Windows PC (see sections 3 and 4). The usual install folders are:

- Steam: `C:\Program Files (x86)\Steam\steamapps\common\Command & Conquer Red Alert II`
- EA app: `C:\Program Files\EA Games\Command and Conquer Red Alert II` (older Origin installs: `C:\Program Files (x86)\Origin Games\Command and Conquer Red Alert II`)
- Retail CD: `C:\Westwood\RA2`, or the folder you chose at install

The folder you give RA2 is the one that holds `ra2.mix` and `game.exe`. If you have Yuri's Revenge, it also holds
`ra2md.mix` and `gamemd.exe`. Copy the **whole folder**: RA2 picks out the files it needs. `BINKW32.DLL` from that
folder is needed for the movies, and on iPhone/iPad the import does not go ahead without it.

## 2. Disc copies: apply the 1.006 patch

A Red Alert 2 CD installs version 1.000 or 1.001. RA2 refuses those builds, and its message asks you to install the
official 1.006 patch. To do that:

1. Install the game from the CD on a Windows PC as usual.
2. Run Westwood's official **Red Alert 2 1.006 patch** (English) on that installation. If you have Yuri's Revenge,
   also run its official **1.001 patch**. These patches were published by Westwood and EA and are still widely
   mirrored. RA2 does not include or download them.
3. Use the patched folder, as in sections 3 and 4.

Patches or "no-CD" executables made by third parties may change the data RA2 reads. RA2 then refuses the file, and
the message gives the reason. Use the official patch.

### Assembling the folder by hand from the two discs

If you copy the files off the discs yourself instead of running Westwood's installer, **both discs contribute** and
the install is incomplete without them. A Red Alert 2 retail set is two discs, Allied and Soviet, and the second
one is not optional enrichment: it carries part of the campaigns and part of the movies.

From the Allied disc:

- `INSTALL/game.exe` (patch it as above), `INSTALL/BINKW32.DLL`
- `ra2.mix` and `language.mix`, extracted from `INSTALL/Game1.CAB` (an MSZip cabinet)
- `maps01.mix`, `movies01.mix`, `multi.mix`, `theme.mix`, `wdt.mix` at the disc root

From the Soviet disc:

- `maps02.mix` and `movies02.mix` at the disc root

Both mixes are needed. `multi.mix`, `theme.mix` and `wdt.mix` appear on both discs with the same contents, so either
copy does. Names are read without regard to case, so the disc's lower-case names and the installer's upper-case
ones both work.

**What goes wrong without `maps02.mix`:** the first mission of each campaign plays normally and can be won, and then
the game reports it cannot read the next scenario and returns to the main menu, where the campaign cannot be resumed.
Nothing in that message names the cause. The Soviet missions from the second onward are in `maps02.mix`; `maps01.mix`
carries the Allied campaign and the first Soviet mission. Confirmed on Linux with the twelve-mission chain check,
which passes with the file present and stops after mission one without it. `movies02.mix` is the Soviet disc's other
half and holds films of its own; take it with `maps02.mix` so the campaigns' cinematics have video.

## 3. Mac and Windows: choose the game folder

On Linux the folder is given on the command line instead; see section 7.

1. Start RA2. The first time, a message asks for the game folder. Click **Choose Folder...**.
2. Pick the folder that holds `ra2.mix` and `game.exe`, as in section 1.
   - Mac: copy that folder from a Windows PC to anywhere on the Mac (for example `~/Games/Red Alert 2`) or to an
     external drive, then pick it. A network share also works, but loading is slower.
   - Windows: pick the install folder itself.
3. RA2 checks the folder and `game.exe`. If something is missing or the build is not supported, it says so and
   offers to choose again.
4. The game starts at its main menu. To switch games, use the **Play Yuri's Revenge** / **Play Red Alert 2** button
   at the bottom left of the main menu.

RA2 never changes the game folder. Its own files are kept here:

| | Settings and saved games | Log |
| --- | --- | --- |
| Mac | `~/Library/Application Support/RA2Native` | `~/Library/Logs/RA2Native` |
| Windows | `%APPDATA%\RA2Native` | `%LOCALAPPDATA%\RA2Native\Logs` |
| Linux | `~/.local/share/RA2Native` | `~/.local/state/RA2Native/logs` |

To choose another game folder later, quit RA2, delete the `settings` file in that folder and start RA2 again.

## 4. iPhone and iPad: copy the game files

On iPhone and iPad, RA2 imports the game files once into its own storage. That is about 1 GB for Red Alert 2 and
about 1 GB more for Yuri's Revenge, so leave about 3 GB free. First put the game folder (section 1) somewhere the
Files app can see:

- **From a Mac, with Finder:** connect the iPhone with a cable, select it in Finder's sidebar and open the **Files**
  tab. Drag the game folder onto **RA2**. The folder then appears in the Files app under *On My iPhone › RA2*.
- **iCloud Drive:** copy the folder into iCloud Drive from a Mac or PC and wait until it has uploaded.
- **A shared folder:** in the Files app, use *Browse › ⋯ › Connect to Server* to reach a Mac or PC that shares the
  folder (SMB).
- **A USB drive** connected to the iPhone/iPad also works.

Then start RA2, tap **Choose Folder...**, go to the game folder and tap **Open**. RA2 copies what it needs and checks
it. If something is missing, it names the missing files. You can add Yuri's Revenge later in the same way. Once the
import is done, you may delete the copy you made in *On My iPhone › RA2* to free the space. RA2 keeps its own copy.

Saved games and `RA2.INI` are in *On My iPhone › RA2 › Game*, so you can move saves between the Mac and the iPhone.

### Installing the unsigned .ipa (sideloading)

A step-by-step guide (Sideloadly or AltStore, first launch, renewals every 7 days, troubleshooting) is in
[INSTALL-iOS.md](INSTALL-iOS.md). In short:

The iOS download, `RA2-ios-unsigned.ipa`, is not signed. Apple allows such apps only once you sign them with your own
Apple ID. A free Apple ID is enough. You need **iOS 17 or later**.

1. On a Mac or PC, install a sideloading tool that signs with your Apple ID, such as Sideloadly or AltStore.
2. Connect the iPhone/iPad, open `RA2-ios-unsigned.ipa` in the tool, and sign in with your Apple ID when it asks.
   The tool signs the app for your device and installs it.
3. On the device, turn on **Settings › Privacy & Security › Developer Mode** if it asks (the device restarts). Then
   trust your Apple ID under **Settings › General › VPN & Device Management**.
4. With a **free** Apple ID the signature lasts **7 days**. After that RA2 will not open until you sign and install
   it again with the same tool and Apple ID. A free Apple ID can have at most three such apps at a time. Re-install
   over the existing app; do not delete it first. Deleting the app deletes its imported files and saved games.

## 5. Opening RA2 on the Mac

RA2 needs a Mac with Apple silicon (M1 or later) and **macOS 13 Ventura or later**. It is not notarised by Apple. To
open it the first time:

1. Unzip `RA2-mac.zip` and move **RA2.app** to Applications. Double-click it.
2. macOS says it cannot verify the app. Click **Done**.
3. Open **System Settings › Privacy & Security**. Scroll down to the message about RA2 being blocked, click
   **Open Anyway**, and confirm with your password.

You only need to do this once. On macOS 15 and later, Control-click › Open no longer skips this check. (Advanced:
`xattr -dr com.apple.quarantine /Applications/RA2.app` in Terminal does the same.) The first time you open a LAN
game with the firewall on, macOS asks whether RA2 may accept incoming connections. Choose **Allow**.

## 6. Opening RA2 on Windows

RA2 needs 64-bit **Windows 10 or later**.

1. Extract all of `RA2-windows-x64.zip`. Do not run it from inside the zip. Keep `RA2.exe`, the two
   `*-engine.dll` files and `SDL3.dll` together in the `RA2` folder.
2. Double-click `RA2.exe`. Windows SmartScreen may say "Windows protected your PC", because the program is not
   signed. Click **More info**, then **Run anyway**.
3. If Windows Firewall asks about network access the first time you open a LAN game, allow it on private networks.

## 7. Opening RA2 on Linux

RA2 needs 64-bit **Linux on x86_64**. It is not packaged and not distributed as a binary yet: it is built from
source, which needs clang with libc++, lld, CMake, Ninja and Python 3, plus SDL3 3.2 or later. On Ubuntu 26.04 and
later:

```
sudo apt install cmake ninja-build python3 clang lld libc++-dev libc++abi-dev libunwind-dev libsdl3-dev
```

All builds also read Win32 and DirectX headers from llvm-mingw at build time. Extract any 20261020 release of
llvm-mingw (github.com/mstorsjo/llvm-mingw) under `toolchains/`, or set `RA2_LLVM_MINGW` to its folder. Then:

```
./build.sh linux
./build/linux/ra2-native --data-dir "<your game folder>"
```

The game folder is the same one section 1 describes, and `BINKW32.DLL` in it is needed for the movies. The game
keeps its settings and saves under `~/.local/share/RA2Native` and never writes into your installation.

There is no first-start prompt on Linux yet: the folder must be given with `--data-dir` every time, and started with
no folder the program exits without a message. There is also no installer, no desktop entry and no packaged build, so
this is the least proven of the four targets: see the Linux row of the status table in the repository README.

### Yuri's Revenge on Linux

Yuri's Revenge builds and runs on Linux as its own program. `./build.sh linux` builds Red Alert 2 only, so configure
a second build folder and build the target `yr-native`. Ubuntu's clang packages are versioned (`clang-21`), and
`build.sh` uses whichever of `clang++`, `clang++-21`, `clang++-20` or `clang++-19` is installed; name the same one
here:

```
cmake -S . -B build/linux-one -G Ninja -DCMAKE_BUILD_TYPE=Release \
      -DRA2_NATIVE_YR=ON -DRA2_NATIVE_COMBINED=ON \
      -DCMAKE_C_COMPILER=clang-21 -DCMAKE_CXX_COMPILER=clang++-21 -DCMAKE_ASM_COMPILER=clang-21 \
      -DCMAKE_CXX_FLAGS=-stdlib=libc++ -DCMAKE_EXE_LINKER_FLAGS="-stdlib=libc++ -fuse-ld=lld"
cmake --build build/linux-one --target ra2yr-native ra2-engine yr-engine
./build/linux-one/ra2yr-native --data-dir "<your game folder>"
```

`ra2yr-native` is both games in one program, as on the Mac and Windows: it opens Red Alert 2 and its menu switches to
Yuri's Revenge (`--game=yr` starts there directly). It must stay beside `ra2-engine.so` and `yr-engine.so`, which it
loads. Building `yr-native` alone, as an earlier revision of this section said, still works and gives Yuri's Revenge
on its own.

**Yuri's Revenge needs Red Alert 2's files in the same folder.** It is an expansion: its data is split between its
own `ra2md.mix` and Red Alert 2's `ra2.mix`, and it looks for `RA2.MIX` as well as `RA2MD.MIX`, with several of its
sub-archives (`CONQMD.MIX`, `CONQUER.MIX`, `CAMEOMD.MIX`, `CAMEO.MIX`) held inside those two. A folder holding only
what comes on the Yuri's Revenge disc fails in a way that does not name the cause: with `ra2.mix` missing, the game
dereferences a null surface while loading its art and the process dies with no message at all; with `ra2.mix` added
but the rest of Red Alert 2's files still missing, it reaches "Failed to initialize. Please reinstall." Copy both
games into **one** folder, as the 2001 installer did, and give that folder to `--data-dir`. On Linux the two
directories can simply be merged; hard links are enough.

## 8. Known issues in this preview

- **No internet play.** Westwood Online is gone, and its button is disabled. The packet router and NAT are not
  supported either.
- **LAN play** works between several copies on one Mac in tests. Games between separate machines, and between the
  Mac, Windows and iPhone/iPad versions, have not been checked yet. On iPhone/iPad, finding LAN games may not work
  with a free sideloading signature, because Apple's multicast permission cannot be granted that way.
- **Some parts of the game still run reconstructed code** that is not yet the original's exact logic, so behaviour
  can differ in small ways. Areas include reinforcements, the drop-ship screen, the score screen, AI base placement,
  some weapon and explosion damage, and infantry steps. Yuri's Revenge has more of these than Red Alert 2.
- **Campaigns:** all 24 Red Alert 2 missions have been won in automated replays. For Yuri's Revenge, 9 of 14 have:
  Allied 1, 3, 4 and 5, and Soviet 1, 2, 3, 6 and 7. The other five have not been proven yet. They are not known to
  be broken.
- **Yuri's Revenge is more of a preview than Red Alert 2,** for the reasons above.
- **The two games keep their own display settings.** Switching from one to the other from the main menu does not
  carry a resolution across: each game reads and writes its own file (Red Alert 2's `RA2.INI`, Yuri's Revenge's
  `RA2MD.INI`), as the originals do, so Red Alert 2 can open at 1920x1080 while Yuri's Revenge opens at its own
  size. Set each game's resolution in that game's own Options, and expect Yuri's Revenge's menus to stay 800x600
  whatever resolution it is set to.
- **Movies** need `BINKW32.DLL` in the game folder. Without it they play black on Mac, Windows and Linux.
- **Windows** was tested under Wine and once on a real PC. High-DPI screens and fullscreen have had little testing.
- **Linux** has been played through the intro movie and a skirmish, with sound, and at 1920x1080. Yuri's Revenge has
  been played there through its main menu, an MCV deploy, unit orders, and its first Allied campaign mission through
  to completion, with a save made at the end. Saves, Red Alert 2's and Yuri's Revenge's alike, are written on Linux in
  the original's OLE compound-file format and load back on Linux. LAN games work between two copies on one Linux
  machine (checked: 5,200 frames with no per-frame difference); between separate machines they are untested, as they
  are on the Mac. Saves have not been exchanged with the Mac or Windows versions in either direction, so a save made
  here has not been shown to open there, and the Enhancements page is untested.
  Widescreen needs `RA2_NATIVE_WIDESCREEN=1`
  in the environment, and Alt+Return toggles fullscreen even though the on-screen hint still names the Mac keys. Its
  startup movie pauses while its window lacks input focus, so a run started from a script or over a remote session
  should set `RA2_NATIVE_IGNORE_FOCUS=1`; a window you click is fine. The tested desktop is **X11**: under a Wayland
  compositor (reported on Plasma) a **locked screen** stalls the game at start-up with no frames drawn, because the
  compositor stops drawing for a locked session — unlock and start it again. Nothing else has been tried on Wayland.
- **iPhone/iPad:** the first start needs about 2 GB of game files copied onto the device. After you quit to the menu
  with Exit Game, the screen may stay black. Close and reopen the app.
- **Mac:** on very long loads the pointer may show the spinning wheel for a moment. A game folder on a slow network
  share makes loading slow.
- Bugs found by players that no test reaches yet are listed in the source repository (`docs/regressions.md`).

If the game stops with an error, a message names the part that failed and offers to show the log (paths in
section 3). Please include the log when you report a problem at https://github.com/meastes/redalert2-modern/issues.
