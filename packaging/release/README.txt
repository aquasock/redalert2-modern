RA2 (preview)
=============

RA2 is a native port of Red Alert 2 and Yuri's Revenge for the Mac (Apple silicon), Windows (64-bit), Linux
(x86_64) and iPhone/iPad, built from the games' decompiled and rebuilt source. This is a PREVIEW: see "Known issues"
below.

  RA2 is an unofficial, fan-made port. It is not affiliated with, endorsed by, or sponsored by Electronic Arts Inc.
  "Command & Conquer" and "Red Alert" are trademarks of Electronic Arts Inc.

  No game data is included: RA2 contains no game files, art, audio, video, maps or text from the games. To play you
  need your own legally obtained copy of Red Alert 2 (Yuri's Revenge is optional): the retail release patched to
  version 1.006, or the Steam / EA app "Command & Conquer: The Ultimate Collection" version. RA2 reads the files
  from your installation and never changes them.

  RA2 is free software under the GNU General Public License, version 3 or later. The licences, the third-party
  notices (THIRD_PARTY.md) and the exact source commits (SOURCE.txt) are in the "licenses" folder that comes with
  every download. Source code: https://github.com/meastes/redalert2-modern

On Linux, unpack the tarball and run:
  RA2/ra2yr-native --data-dir "<your Red Alert 2 folder>"
It opens Red Alert 2; Yuri's Revenge is in the same program's main menu (the switch above the buttons), or start it
directly with --game=yr. It needs a 64-bit x86 Linux with glibc 2.43 or later and SDL3 (Ubuntu 26.04 or later;
"sudo apt install libsdl3-0"). Yuri's Revenge reads Red Alert 2's files from the same folder, so both games install
into one folder and the one program is given that one path. The .desktop file and icon under RA2/share can be copied
into ~/.local/share for a menu entry, and ra2yr-native must stay beside its two engine files.

The player guide follows.

