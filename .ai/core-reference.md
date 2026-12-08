# REDALERT2-MODERN TECHNICAL REFERENCE

> **Project:** redalert2-modern
> **Purpose:** The authoritative lookup for externally defined facts this project depends on: the original Red Alert 2 installation and its supported executables, the game's data files, the Win32 and DirectX contracts the port implements, the object and link formats the build emits, the behaviour of the compilers and C libraries it builds with, and the host platform contracts it runs on.
> **Authority:** Per `.ai/core.md`, consult this file before looking anything up online, and open the record behind any fact before acting on it. A record is authoritative to the extent of its `status` and cited `sources`. When a better or newer source is found online, add or revise a record and notify the user.

This file records what an outside source (an executable, a disc image, a vendor tool, a compiler, a C library, an operating system, an external repository) says, plus observations on this project's own machines that confirm or refute it. It does not record project history, build results, or discussion; those belong in `core-log.md`. It does not record project design choices unless an external fact forces them.

Some records are negative results — facts about what a toolchain or format *cannot* do. They are recorded because each cost a session to establish and each would otherwise be re-litigated: see OBJ-003, OBJ-004, TOOL-001 and TOOL-003.

---

## 1. AI operating rules

```yaml
schema_version: 1

record_kinds:
  - GAME        # the original Red Alert 2 installation: executables, builds, patch, disc layout
  - DATA        # the game's data files and what the port reads out of them
  - VIDEO       # Bink video: the container, the decoder tables, and the playback contract
  - WIN32       # the Win32 / DirectDraw / DirectSound / Winsock / OLE contract the port implements
  - OBJ         # the object and link formats the build emits: ELF, Mach-O, COFF
  - TOOL        # compiler, standard library, C library and header behaviour
  - HOST        # SDL3 and the host platforms the game runs on
  - LIC         # licences, notices and attribution obligations

statuses:
  VERIFIED:   "Primary source cited AND confirmed on this project's own hardware, tools or files."
  SOURCED:    "Primary source cited; not yet confirmed on this project's own hardware or tools."
  INFERRED:   "Derived from secondary sources, reverse inspection, or consistent observation; no primary source. Flag before relying on it."

rules:
  - "One fact or one tightly coupled fact group per record."
  - "Every record cites at least one source with enough detail to re-check it: repository path plus commit, file, symbol, hash, or tool version."
  - "Separate what the source says (statement) from what it means for this project (consequence)."
  - "Diagnostic or implementation limits chosen by this project are never recorded as standard, compiler or device limits."
  - "A record holds what is true now. When a fact changes or proves wrong, edit the record in place: revise statement and consequence, update verified_date and sources, and end verification with 'Revised <date> (core-log entry N): <what changed>'. Git and core-log.md keep the history; this file does not."
  - "Before acting on a record, check that the code paths and symbols it cites still exist; fix the record in the same cycle if they do not."
  - "Never reuse a record_id. When a record is folded into another, or split, move its id to the retired-id table in section 8 with the record that now holds its facts, after checking that every fact still true has been carried across."
  - "An INFERRED record must say how it was inferred, in verification."
  - "A negative result is a fact. Record what a tool or format cannot do with the same rigour as what it can, and say how many attempts established it."
  - "When an online lookup was needed because this file had no answer, add the finding here with the existing syntax, then notify the user if the source is newer or more valid than a record already here."
  - "Use technical names (LD_PRELOAD, DT_INIT_ARRAY, STB_WEAK, LP64, LLP64, MSTest). Conversational names are not used in this file."
```

---

## 2. Topic catalog

Topic IDs are the `record_id` prefix. An entry reserves a name; it does not claim coverage.

```yaml
- topic_id: GAME
  name: "The original Red Alert 2 installation"
  description: "The supported game.exe and gamemd.exe builds, the official patches, and the layout of the retail discs."

- topic_id: DATA
  name: "The game's data files"
  description: "The MIX archives and INI files the port reads at run time, their container format, and which files a start needs."

- topic_id: VIDEO
  name: "Bink video"
  description: "The Bink 1 container, the decoder tables the port reads from BINKW32.DLL, and the playback pacing the game's own code imposes."

- topic_id: WIN32
  name: "The Win32 and DirectX contract"
  description: "The Windows API surface the recovered code calls and the port implements: window messages, DirectDraw surfaces, DirectSound, Winsock, OLE storage, and the VC6 C runtime."

- topic_id: OBJ
  name: "Object and link formats"
  description: "ELF, Mach-O and COFF: what each can express, and the mechanisms this build uses to reproduce VC6's link behaviour in each."

- topic_id: TOOL
  name: "Toolchain and C library behaviour"
  description: "clang, libc++, lld, glibc and the mingw-w64 headers: version-specific behaviour that affects whether this build compiles, links, or runs."

- topic_id: HOST
  name: "Host platforms"
  description: "SDL3 and the desktop and mobile platforms the game runs on: window focus, input, and the app-lifecycle contracts the host honours."

- topic_id: LIC
  name: "Licences and attribution"
  description: "The licences the rebuild tree, the vendored decompilations and this project carry, and what they oblige."
```

---

## 3. Active routing

| Question | Consult first | Fast records |
|---|---|---|
| Which `game.exe` builds does this port accept, and how does it recognise them? | GAME | GAME-001 |
| What does a retail Red Alert 2 disc actually contain, and what must be patched? | GAME | GAME-002, GAME-003 |
| Why does the 1.006 patch refuse to run, and what does it require? | GAME | GAME-003 |
| Which files must be in the data folder before the game starts? | DATA | DATA-001 |
| Why does the intro play silently and black without `BINKW32.DLL`? | VIDEO | VIDEO-001 |
| Why does a test run hang on the startup movie? | HOST | HOST-001 |
| Why can `basic_string<unsigned short>` not be instantiated? | TOOL | TOOL-003 |
| Why does a renamed `.init_array` no longer run at load? | OBJ | OBJ-002 |
| Why do `__start_`/`__stop_` symbols not resolve for a section? | OBJ | OBJ-001 |
| How does the Linux build get ld64's `-alias_list` behaviour? | OBJ | OBJ-004 |
| Why are duplicated definitions not a link error? | OBJ | OBJ-003 |
| Why does the x86_64 Linux build reject the mingw-w64 64-bit intrinsics? | TOOL | TOOL-001 |
| Why does `__extern_always_inline` come out undefined with `-fms-compatibility`? | TOOL | TOOL-004 |
| Is x86_64 Linux's data model the same as arm64 macOS's? | TOOL | TOOL-005 |
| Which Ubuntu packages and versions build the Linux target? | TOOL | TOOL-006 |
| What may this project redistribute, and under what terms? | LIC | LIC-001 |

---

## 4. Fast lookup index

```yaml
GAME-001: "target game.exe is 4,485,392 B, SHA-256 e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f, image base 0x400000, four sections .text/.rdata/.data/.rsrc; recognised by whole hash or by per-section hashes (.rdata d1f7a2a2..., .data 0c95ff98..., .rsrc 2ff34f0c...)"
GAME-002: "retail English discs: game.exe and BINKW32.DLL in INSTALL/, ra2.mix and language.mix inside INSTALL/Game1.CAB (MSZip), maps01/movies01/multi/theme/wdt.mix at the disc root; the unpatched disc game.exe is 4,387,088 B, SHA-256 135a57a0... and is refused"
GAME-003: "the official 1.006 patch is an RTPatch 5.20 payload wrapped in a Win32 launcher; it requires HKLM\Software\Westwood\Red Alert 2 with InstallPath and Version, and a 32-bit process reads that key under Wow6432Node in a win64 wine prefix"
DATA-001: "a start reads ra2.ini, language.mix, ra2.mix, maps01.mix, multi.mix, theme.mix, movies01.mix, wdt.mix and game.exe; BINKW32.DLL is needed only for movie video"
VIDEO-001: "Bink 1: the port's decoder needs fixed tables read from the installed BINKW32.DLL (bink_video.cpp); without it frames decode black and the movie still paces correctly"
HOST-001: "BinkHandle::Draw_Frame calls BinkPause when !GameInFocus, so a headless or unfocused window stalls the startup movie forever; every test sets RA2_NATIVE_IGNORE_FOCUS=1"
OBJ-001: "ld/lld synthesise __start_<name>/__stop_<name> only when <name> is a valid C identifier; a section named .rb_initarr gets no such symbols, one named ra2_initarr does"
OBJ-002: "ld.so runs DT_INIT_ARRAY, built by lld from input sections named .init_array; renaming the section in the object's section-name string table removes it from that array and the linker keeps it in link order as an ordinary section"
OBJ-003: "two strong definitions of one symbol are a link error in ELF; STB_WEAK on all but one selects the strong one, and --allow-multiple-definition keeps the first in link order"
OBJ-004: "ELF has no ld64 -alias_list; --defsym=alias=target (one per line in a response file passed as -Wl,@file) binds the alias, works under PIE, and produces no TEXTREL"
TOOL-001: "on an x86_64 target clang declares the MSVC intrinsics as builtins taking a 64-bit long, which conflicts with mingw-w64's __int64 declarations and with _rotl64/_rotr64 in winnt.h"
TOOL-002: "clang's mm_malloc.h selects _aligned_malloc/_aligned_free whenever _WIN32 is defined, so a POSIX host that fakes _WIN32 must also provide those two symbols"
TOOL-003: "libc++ 21 specialises char_traits only for char, wchar_t, char8_t, char16_t and char32_t; basic_string<unsigned short> fails to instantiate, so a 16-bit wchar_t alias needs its own traits class"
TOOL-004: "glibc defines __extern_always_inline from __GNUC_STDC_INLINE__ or __GNUC_GNU_INLINE__; faking __GNUC__ alone (as -fms-compatibility forces) leaves it undefined"
TOOL-005: "x86_64 SysV Linux and arm64 macOS are both LP64 (long 8, pointer 8); Win64 is LLP64 (long 4, pointer 8), which is why the Windows build keeps long at 32 bits and the Linux build does not"
TOOL-006: "Ubuntu 26.04 carries clang 21.1.8, libc++/libc++abi/libunwind 21.1.8, lld 21.1.8 and SDL3 3.4.2; the versioned names are clang++-21, ld.lld-21, llvm-nm-21, and pthread_gettid_np needs __USE_GNU"
LIC-001: "the rebuild tree is GPL-3.0-or-later with Electronic Arts' section 7 terms; this project's own code is GPL-3.0-or-later; no game file may be redistributed"
```

---

## 5. Records

Records are grouped in the order of the topic catalog, and numbered within each topic.

```yaml
- record_id: GAME-001
  kind: GAME
  topic_id: GAME
  title: "The accepted target is the base 1.006 game.exe, 4,485,392 bytes, identified by hash and by section"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "Red Alert 2 1.006's game.exe is 4,485,392 bytes with SHA-256 e6418111c2c36081a1795fb000e0927beea1630170b334c5013d12102602e70f. It is a PE32 image with image base 0x400000 and exactly four sections: .text at RVA 0x1000 (virtual size 0x3985cd, raw 0x399000), .rdata at 0x39a000 (0x2ec36), .data at 0x3c9000 (0x3639c4) and .rsrc at 0x72d000 (virtual 0x15fb8, raw offset 0x431000, raw size 0x16000). Section hashes: .rdata d1f7a2a28320f0b075c8188410f331396308ed19c6bdeac8e5f9bd7900c7bd6e, .data 0c95ff98b80c378d6eb26c6cad478591046a69e9a14fec15aee72e7a07e6c746, .rsrc 2ff34f0c7d65f9d8a896d99920a66064b6f31bd7a28032c521dc3ee356723d85. The Steam build (5,077,312 bytes) keeps the target's section table with a larger .rsrc (0xa3d2c) and identical dialogs at other addresses, and differs in .rdata and .data in a few bytes."
  consequence: "The port reads the original's stored data (globals in .rdata and .data, dialogs and strings in .rsrc) at the target's addresses and never reads or runs its code, so a build qualifies when its section table matches and its .rdata, .data and .rsrc hashes match; the code section may differ. port/include/ra2port/game_builds.hpp carries these numbers and is the single place a new supported build is added. Anything else is refused with the supported list."
  sources:
    - "port/include/ra2port/game_builds.hpp: kTargetSize, kTargetSha256, kTargetSections, kSteamSections, kTargetImageBase"
    - "The user's patched installation, /home/vash/Games/RedAlert2/game.exe, hashed in this session"
  verification: "sha256sum of the installed game.exe matched kTargetSha256 exactly (4,485,392 bytes), and the run that reached the main menu read 66 initialised globals from it with no pointer left outside its data. The section figures are read from the header of that same file."

- record_id: GAME-002
  kind: GAME
  topic_id: GAME
  title: "The retail English discs carry game.exe and BINKW32.DLL in INSTALL/, the two large MIX archives inside Game1.CAB, and the rest at the disc root"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "The two English retail discs (Allied and Soviet) each hold INSTALL/game.exe (4,387,088 bytes, SHA-256 135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743, the unpatched 1.000 build), INSTALL/BINKW32.DLL (286,208 bytes), INSTALL/Game1.CAB (158,758,291 bytes), and maps01.mix, movies01.mix, multi.mix, theme.mix and wdt.mix at the disc root. Game1.CAB is an MSZip cabinet containing ra2.mix (281,074,192 bytes) and language.mix (53,105,368 bytes) as stored entries. The Soviet disc also carries maps02.mix and movies02.mix."
  consequence: "A data folder can be assembled without running Westwood's installer: extract Game1.CAB, copy the root MIX files and BINKW32.DLL, then apply the official patch to game.exe (GAME-003). The discs ship the unpatched build, which the port refuses, so patching is mandatory and not optional for a disc copy. BINKW32.DLL must be copied because the port reads the movie decoder tables from it (VIDEO-001); the installer places it in the game folder, so an installed copy has it."
  sources:
    - "7z listing of the user's /home/vash/Downloads/RA2/Allied Disk.iso and Soviet Disk.iso, 2026-12-08"
    - "7z listing of INSTALL/Game1.CAB as extracted from the Allied disc"
    - "sha256sum and stat of the extracted INSTALL/game.exe"
  verification: "Both discs listed and extracted in this session; Game1.CAB decompressed to the two MIX files, and the assembled folder started the game to the main menu once patched."

- record_id: GAME-003
  kind: GAME
  topic_id: GAME
  title: "Westwood's 1.006 patch is an RTPatch 5.20 payload that requires the game's registry key, which is Wow6432Node-relocated in a 64-bit prefix"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "RA21006EN.EXE (2,943,038 bytes, MD5 43c5a0a6d05179efba12cd161d1f42c7) is a Win32 launcher around a Pocket Soft RTPatch 5.20 update, not an archive. Before applying anything it reads HKLM\SOFTWARE\Westwood\Red Alert 2, requiring both InstallPath and Version; when either is missing it reports 'Missing or Invalid Registry/INI entry' and stops. It is a 32-bit executable, so in a wine prefix whose architecture is win64 the key it reads is HKLM\Software\Wow6432Node\Westwood\Red Alert 2, and a value written to the non-relocated path is invisible to it. With InstallPath pointing at the installation and Version = 1.000, it patches game.exe in place and its remaining 'old file does not exist' dialog refers to later files in its list (ra2.exe, mph.exe) that a disc-extracted folder does not have."
  consequence: "Patching a hand-assembled folder under Wine needs the registry key written at the Wow6432Node path in a win64 prefix, or a win32 prefix. The patch's own success is decided by the resulting game.exe, not by its dialogs: a patched file is 4,485,392 bytes and hashes to GAME-001's target. The user's Windows installation path is the documented route (docs/PLAYING.md section 2) and remains the supported one; this records what the patch requires so the manual route can be reproduced."
  sources:
    - "strings and binary inspection of RA21006EN.EXE as downloaded from archive.org item command-conquer-red-alert-2-game-patch-version-1.006"
    - "wine reg add/reg query against prefix /home/vash/.wine-ra2patch and the patch's runtime behaviour"
    - "sha256sum of the patched game.exe"
  verification: "Three runs established it: without the key the patch refused at once; with the key at the non-relocated path it still refused; with the key at Wow6432Node it patched game.exe to 4,485,392 bytes and SHA-256 e6418111..., which is GAME-001's target."

- record_id: DATA-001
  kind: DATA
  topic_id: DATA
  title: "A start opens nine files, and only the movie needs BINKW32.DLL"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "A native start with the data folder as its working set opens ra2.ini, LANGUAGE.MIX, RA2.MIX, maps01.mix, MULTI.MIX, THEME.MIX, MOVIES01.MIX and movies01.mix, plus game.exe itself, and creates six DirectDraw surfaces (64x64, two 640x480, 472x480, 168x480, and a second 640x480) at 16 bpp before the main menu dialog appears. The MIX archives are opened case-insensitively, so a folder holding both the disc's lower-case names and the installer's upper-case names works. Absent BINKW32.DLL the port logs 'Bink video: no BINKW32.DLL in <folder>: movies play without video' and continues; nothing else fails."
  consequence: "A data folder needs the MIX archives, ra2.ini, game.exe and BINKW32.DLL for a complete experience, and the port reports which of these it could not use rather than failing silently. A test harness that asserts on the file list must expect the two cases of each MIX name; a strict comparison against the installer's upper-case names alone would fail on a disc-extracted folder."
  sources:
    - "run-to: summary lines from a native start against /home/vash/Games/RedAlert2, 2026-12-08"
  verification: "Observed in every native run this session; the file list and the surface list are printed by the port's own progress log at the end of a --run-to run."

- record_id: VIDEO-001
  kind: VIDEO
  topic_id: VIDEO
  title: "The port's Bink decoder needs fixed tables from BINKW32.DLL; without them frames decode to black but pace correctly"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "Bink 1 video needs fixed tables the public format description does not give. The port reads them from the BINKW32.DLL in the user's game folder (port/src/bink_video.cpp). Without that DLL, BinkCopyToBuffer writes a black frame and the movie still advances on its header's clock. The startup movie is 129 frames, 640x480, 15 fps with FrameRateDiv 1, so it runs about 8.6 seconds."
  consequence: "BINKW32.DLL is a data-folder requirement for visible movies, not for starting the game. A run with the DLL present and the window focused shows the Westwood splash and reaches the menu in about 13.9 s; a run without it still reaches the menu. The user's ruling recorded in the source keeps the DLL read as the default; the alternative is a clean-room decoder for the tables, which is not done."
  sources:
    - "port/src/bink.cpp and port/src/bink_video.cpp header comments, including the default since Scout1161 and the user's ruling"
    - "BinkHandle fields read at run time: Frames 129, width 640, height 480, rate 15, divisor 1"
  verification: "Read from the movie handle under a debugger during a native start, and the same run with BINKW32.DLL present rendered the Westwood splash on screen while a run without it did not."

- record_id: HOST-001
  kind: HOST
  topic_id: HOST
  title: "The game's own movie loop pauses while the window lacks focus, so headless runs must set RA2_NATIVE_IGNORE_FOCUS=1"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "BinkHandle::Draw_Frame calls BinkPause(handle, 1) and clears its Playing flag whenever GameInFocus is false, and BinkHandle::Play sleeps 33 ms per pass while Playing is false without advancing the frame. An X session that never gives the SDL window input focus therefore leaves the startup movie paused indefinitely, one frame into 129, and the run never reaches the menu."
  consequence: "Any automated run on a host that cannot grant focus must set RA2_NATIVE_IGNORE_FOCUS=1; every test in tests/ that runs the game does. A run that appears to hang at the startup movie with no trap and no fault is this condition until proven otherwise, and the check is whether the log contains 'Pause bink movie' or whether BinkWait reports frame 1 continuously. This is game behaviour the port preserves, not a port defect."
  sources:
    - "vendor/ra2-rebuild/src/bfiofile2.cpp: BinkHandle::Draw_Frame's !GameInFocus branch and BinkHandle::Play's !Playing Sleep(33)"
    - "tests/shell_paths.py, tests/mission_soak.py, tests/lan_pair.py and others: RA2_NATIVE_IGNORE_FOCUS='1' in the test environment"
  verification: "Established by eliminating alternatives: with real Bink decoding and no focus the run stalled at 'present' in one of three attempts and then three of three once BINKW32.DLL was added; with RA2_NATIVE_IGNORE_FOCUS=1 it reached the menu in three of three attempts at about 13.87 s with zero pauses and no 'Pause bink movie' line."

- record_id: OBJ-001
  kind: OBJ
  topic_id: OBJ
  title: "ld and lld synthesise __start_/__stop_ only for a section whose name is a C identifier"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "For a section named <name>, the ELF linker defines __start_<name> and __stop_<name> only when <name> is a valid C identifier. A section renamed to rb_initarr gets both symbols; a section renamed to .rb_initarr gets neither and a reference to them fails to link with 'undefined symbol: __start_rb_initarr'. The section's own `.rela.` companion is named by the linker from the original name and is not renamed with it."
  consequence: "yr/tools/defer_initializers.py renames .init_array to ra2_initarr — dotless for this reason, and exactly eleven characters like .init_array so the section-name string table entry can be overwritten in place without moving any header offset (OBJ-002). ra2/glue/rb_host_glue.cpp iterates the range between the two symbols."
  sources:
    - "ELF gABI section-naming convention as implemented by GNU ld and lld's linker-script PROVIDE rules"
    - "Two scratch links in this session: a section named rb_initarr defined __start_/__stop_ and iterated two initialisers in order, and the same object renamed .rb_initarr failed to link"
  verification: "Both forms built and run in this session; the dotless form printed its two static initialisers in link order and the dotted form failed at link time."

- record_id: OBJ-002
  kind: OBJ
  topic_id: OBJ
  title: "DT_INIT_ARRAY is assembled from input sections named .init_array, so renaming the section defers its initialisers"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "lld builds a shared object's or executable's DT_INIT_ARRAY from input sections named .init_array, and ld.so runs those pointers before the program's entry point. Renaming the section in each object's section-name string table — an overwrite of the 12-byte entry .init_array followed by NUL, with no change to any section header or offset — removes those pointers from DT_INIT_ARRAY and the linker keeps the section in link order as an ordinary PROGBITS section with its relocations intact."
  consequence: "The recovered units' static initialisers must run after the port has loaded the original's globals from game.exe, not at load time, so they are deferred this way and replayed by ra2_native_original_records(). Mach-O needs the same treatment with a different mechanism (renaming __DATA,__mod_init_func and clearing its S_MOD_INIT_FUNC_POINTERS type), and COFF with another (.ctors to a grouped .rbini$m section)."
  sources:
    - "lld and glibc's dynamic-linker handling of DT_INIT_ARRAY / DT_INIT_ARRAYSZ"
    - "yr/tools/defer_initializers.py: defer_elf(), and the reason each section is renamed in place"
  verification: "Verified in three steps this session: a scratch object with a static initialiser printed its constructor when linked normally; after the in-place rename it no longer ran at load; and after being walked through __start_/__stop_ the same initialisers ran in link order. The real build defers 269 sections across 444 objects and prints '269 static initialisers run after the original data'."

- record_id: OBJ-003
  kind: OBJ
  topic_id: OBJ
  title: "ELF rejects two strong definitions of one symbol; STB_WEAK or --allow-multiple-definition selects which survives"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "Two strong global definitions of the same name in different ELF objects fail at link time with 'multiple definition of'. Marking every definition after the first as STB_WEAK in the object's .symtab (changing st_info's binding nibble, leaving the type nibble alone) makes the linker keep the strong definition wherever it appears in link order. Passing --allow-multiple-definition instead makes the linker keep the first definition in link order and discard the rest."
  consequence: "VC6 kept one COMDAT copy of a function that several recovered units each define, so the native link must do the same or it will not link at all. tools/weaken_duplicates.py sets STB_WEAK on the later copies in link order, which reproduces VC6's outcome without relying on a linker flag; the Windows build does the same through COFF and Mach-O through N_WEAK_DEF. The current tree needs 52 such weakenings."
  sources:
    - "tools/weaken_duplicates.py: weaken_elf() and the accepted nm line shapes"
    - "ELF gABI st_info layout: binding in the high nibble, type in the low nibble"
  verification: "Tested in a scratch link both ways before wiring it in: duplicate strong definitions failed, and both STB_WEAK on the later copy and --allow-multiple-definition linked and returned the first definition's value. The real build reports '52 repeated definitions weakened'."

- record_id: OBJ-004
  kind: OBJ
  topic_id: OBJ
  title: "ELF has no ld64 alias list; --defsym binds an alias, works under PIE, and needs no TEXTREL"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "ld64's -alias_list has no ELF equivalent; a name can instead be defined at another symbol's value with --defsym=alias=target, which lld and GNU ld both accept one per line from a response file given as -Wl,@file. The alias then resolves both for direct calls and for a call through a function pointer in a PIE, and the result carries no DT_TEXTREL. An assembler .set in a separate object does not work for this: it resolves only within its own object and leaves the reference undefined at link time."
  consequence: "The rebuild names one original function under two names in different units, and the recovered code calls the name that is undefined, so those pairs must be aliased. tools/link_closure.py --target linux writes the alias rows as --defsym options into alias_defs.rsp and the Linux link passes that file; the Mach-O and COFF builds keep -alias_list and -alternatename respectively. The alias tool must read the ELF name spelling or it silently produces nothing, which is how the first Linux link made 614 symbols unrecovered instead of 63."
  sources:
    - "GNU ld and lld --defsym documentation; lld's response-file handling"
    - "tools/link_closure.py: elf_system_exports(), the --alias-defs writer, and the MANGLED spelling switch"
    - "ra2/ra2.cmake: the Linux branch's -Wl,@alias_defs.rsp"
  verification: "Tested in a scratch link for function and data aliases, and again under -pie with the alias called through a pointer, with readelf -d reporting no TEXTREL. The real build resolves 33 symbols through 32 alias rows."

- record_id: TOOL-001
  kind: TOOL
  topic_id: TOOL
  title: "On an x86_64 target clang declares the MSVC intrinsics as builtins taking a 64-bit long, which conflicts with the Win32 headers' __int64"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "With -fms-extensions, clang on an x86_64 target makes the 64-bit MSVC intrinsics real builtins whose parameters are `long` (64 bits on LP64). mingw-w64's psdk_inc/intrin-impl.h declares the same names with __int64 (long long), so the declarations conflict even though both types are 64 bits wide: 'conflicting types for _InterlockedAnd64', '_bittest64', '_interlockedbittestandset64', _rotl64 and _rotr64 among them. On an arm64-apple target the same header text compiles because winnt.h's x86_64 block is compiled out by architecture, which is why this does not surface on the Mac build."
  consequence: "The Linux build excludes the intrinsics intrin-impl.h would define by predefining its __INTRINSIC_DEFINED_* guards (platform/linux/dialect_linux.hpp), and yr_sdk.py --lp64-host rewrites winnt.h's own _rotl64/_rotr64 declarations to `unsigned long`. Nothing the recovered tree can emit calls a 64-bit interlocked or rotate, so excluding them removes nothing it uses; that was checked by searching every generated unit for the names before choosing this."
  sources:
    - "clang's BuiltinsX86 / MS intrinsics tables: the 64-bit forms take long on LP64 targets"
    - "build/*/gen/mingw/psdk_inc/intrin-impl.h and gen/mingw/winnt.h as yr_sdk.py writes them"
    - "scratch compiles in this session: the declaration conflicted on x86_64-linux and not on arm64-apple"
  verification: "Established by a minimal two-line test compiled for both targets, then confirmed by 16 distinct conflicting symbols in the real translation unit and zero in a search of the generated units for the names."

- record_id: TOOL-002
  kind: TOOL
  topic_id: TOOL
  title: "clang's mm_malloc.h calls _aligned_malloc whenever _WIN32 is defined"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "clang's mm_malloc.h, reached from <x86intrin.h>, includes <malloc.h> and calls _aligned_malloc/_aligned_free when _WIN32 is defined, and posix_memalign otherwise. The recovered units' dialect defines _WIN32 so the Win32 headers take their Windows branches, which makes clang's own intrinsics header expect those two MSVC CRT functions; glibc's <malloc.h> declares neither."
  consequence: "The Linux build implements both under their MSVC names in port/src/crt.cpp (a malloc block with the base pointer stored one word before the aligned address, so the free needs nothing else) and declares them in platform/linux/dialect_linux.hpp before any system header is included. A different layout would work as long as the pair is consistent, since nothing else in the tree calls them."
  sources:
    - "/usr/lib/llvm-21/lib/clang/21/include/mm_malloc.h: the __MINGW32__ / _WIN32 / else branches"
    - "port/src/crt.cpp: the _aligned_malloc/_aligned_free pair, guarded to __linux__"
    - "platform/linux/dialect_linux.hpp: the extern \"C\" declarations"
  verification: "The first Linux build failed at mm_malloc.h with '_aligned_malloc undeclared'; after the pair was implemented and declared the same objects compiled with no further change."

- record_id: TOOL-003
  kind: TOOL
  topic_id: TOOL
  title: "libc++ 21 does not specialise char_traits for unsigned short, so a 16-bit wchar_t alias needs its own traits"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "libc++ 21 specialises std::char_traits only for char, wchar_t, char8_t, char16_t and char32_t. With -Xclang -fno-wchar and a typedef of wchar_t to unsigned short — the VC6 dialect this build uses — basic_string<unsigned short> has no traits and fails with 'implicit instantiation of undefined template std::char_traits<unsigned short>' at string:803 and string_view:310. The older libc++ that shipped with the Mac toolchain evidently still accepted the instantiation, which is why the Mac build never met this."
  consequence: "port/src/storage.cpp, the only file that builds a basic_string from the port's 16-bit WCHAR, declares a wchar_traits delegating to char_traits<char16_t> (the same unsigned 16-bit code unit) and uses basic_string<WCHAR, wchar_traits>. A future file that needs the same thing should reuse that traits class rather than repeat it; a project-wide specialisation of std::char_traits<unsigned short> was rejected because it would change behaviour for every translation unit."
  sources:
    - "/usr/lib/llvm-21/include/c++/v1/__string/char_traits.h: the specialisations present"
    - "port/src/storage.cpp: wchar_traits"
    - "port/include/ra2port/win32_port.hpp: typedef uint16_t WCHAR"
  verification: "Reproduced with a four-line test (-fno-wchar plus a typedef and a wstring) that failed identically, and the real build stopped at storage.cpp:64 on the same instantiation until the traits class was added."

- record_id: TOOL-004
  kind: TOOL
  topic_id: TOOL
  title: "glibc's __extern_always_inline depends on __GNUC_GNU_INLINE__ or __GNUC_STDC_INLINE__, not on __GNUC__ alone"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "glibc's sys/cdefs.h defines __extern_always_inline from __GNUC_STDC_INLINE__ or __GNUC_GNU_INLINE__. -fms-compatibility suppresses the __GNUC__ clang would otherwise define, and this build defines __GNUC__=4 itself so the mingw headers take their gcc-3 path; with __GNUC__ present but no inline-model macro, glibc's <string.h> and <stdlib.h> overloads fail with 'unknown type name __extern_always_inline' and then a cascade of return-type errors."
  consequence: "platform/linux/dialect_linux.hpp defines __GNUC_GNU_INLINE__ before any system header. Defining __GNUC_STDC_INLINE__ instead also fixes the inline problem but makes the mingw headers' __has_builtin tests select clang builtins that conflict (TOOL-001), so the GNU model is the one that works. Removing the fake __GNUC__ instead is not an option: the mingw headers then emit dozens of intrinsic conflicts of their own."
  sources:
    - "/usr/include/x86_64-linux-gnu/sys/cdefs.h: the __extern_always_inline definition and its guards"
    - "platform/linux/dialect_linux.hpp: the __GNUC_GNU_INLINE__ define and its comment"
    - "ra2/tools/ra2_probe.py: -D__GNUC_MINOR__=2 -D__GNUC__=4 in the units' flags"
  verification: "Four flag combinations were compiled against the same unit: baseline (both inline macros absent) gave the __extern_always_inline errors, adding __GNUC_GNU_INLINE__ cleared them, and dropping the fake __GNUC__ or adding __GNUC_STDC_INLINE__ instead each produced a different set of intrinsic conflicts."

- record_id: TOOL-005
  kind: TOOL
  topic_id: TOOL
  title: "x86_64 SysV Linux is LP64 like arm64 macOS; Win64 is LLP64"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "On x86_64 SysV Linux, long and pointers are 8 bytes and wchar_t is 4 bytes; on arm64 macOS the same. On x86_64 Windows long is 4 bytes and pointers are 8. The recovered code needs VC6's 32-bit long on every target, which the prelude provides by rewriting long to RA2_LONG; what differs is whether the headers' own long is already 32 bits."
  consequence: "The Linux target reuses the Mac's LP64 class layouts, so port/view_layouts.json and the arm64 padding sizes apply unchanged and the layout tool needs only a new triple (linux64) whose LONG is 8. The Windows build is the one that needs a dialect header to keep long at 32 bits in the Win32 headers (yr_prelude.h's RA2_LONG long); the Linux build does not, which is why yr_sdk.py's long rewrite stays on for Linux exactly as it does for the Mac."
  sources:
    - "clang -dM output for x86_64-pc-linux-gnu: __SIZEOF_LONG__ 8, __SIZEOF_POINTER__ 8, __SIZEOF_WCHAR_T__ 4"
    - "tools/original_layouts.py: TRIPLES, LONG and the linux64 entry"
    - "platform/win/dialect_win.hpp and yr/sdk/yr_prelude.h: the Windows LLP64 handling"
  verification: "Both models confirmed from the preprocessor in this session, and the Linux build's 95 .bss storages and its save-layout field maps were generated with the arm64 sizes and produced a working binary."

- record_id: TOOL-006
  kind: TOOL
  topic_id: TOOL
  title: "Ubuntu 26.04 provides the Linux toolchain as versioned packages"
  status: VERIFIED
  verified_date: 2026-12-08
  statement: "Ubuntu 26.04 (resolute) carries clang 21.1.8, libc++-21-dev, libc++abi-21-dev, libunwind-21-dev, lld-21, llvm-21-tools and libsdl3-dev 3.4.2. The binaries are versioned (clang-21, clang++-21, ld.lld-21, llvm-nm-21, llvm-cxxfilt-21, lld-21) with unversioned symlinks only when the meta-packages are installed. pthread_gettid_np is declared in <pthread.h> under __USE_GNU, and glibc's <sys/types.h> declares off64_t, so a build that supplies its own off64_t typedef conflicts."
  consequence: "build.sh's linux target picks clang++, clang++-21, clang++-20 or clang++-19 in that order and derives the C compiler name from it, because on this distribution only the versioned names exist. port/src/os_linux.cpp uses pthread_gettid_np for the thread id, which is the only glibc interface that answers another thread's kernel tid. yr/sdk/yr_prelude.h skips its off64_t typedef under __linux__ because glibc has already declared it."
  sources:
    - "apt-cache policy and dpkg -l on this machine: the versions quoted"
    - "/usr/include/pthread.h: pthread_gettid_np under __USE_GNU"
    - "/usr/include/x86_64-linux-gnu/sys/types.h: off64_t"
  verification: "Installed and interrogated in this session; the first Linux build failed on the off64_t duplicate typedef and on clang++ being absent, both of which the notes above record."

- record_id: LIC-001
  kind: LIC
  topic_id: LIC
  title: "The rebuild tree and this project are GPL-3.0-or-later, and no game file may be redistributed"
  status: SOURCED
  verified_date: 2026-12-08
  statement: "redalert2-decomp's rebuild tree is GPL-3.0-or-later and its sources in src/, include/ and asm/ additionally carry Electronic Arts' section 7 terms on material derived from EA's source releases. This project is GPL-3.0-or-later, and vendor/ra2-decomp and vendor/tibsun keep their own licences and attribution. No part of Red Alert 2 — executable, MIX archive, movie, map, table or save — may be redistributed, and the tree contains none."
  consequence: "Every file added for the Linux target carries an SPDX line (tools/check_tree.py enforces it), and the vendored trees are checked against their PINs on every hygiene run. A distributed Linux binary inherits the same obligations as the Mac and Windows ones: source availability and the notices the packaging step collects. Game data is read from the player's own installation at run time and never copied into the repository or the build output."
  sources:
    - "vendor/ra2-rebuild/LICENSE.md and PIN"
    - "LICENSE at the repository root; THIRD_PARTY.md"
    - "tools/check_tree.py: the SPDX and game-file checks"
  verification: "tools/check_tree.py --game-exe reported clean over 2,909 files with 2,549 vendored files matching their PIN, and it sampled 3,452 pieces of the user's game.exe with none appearing in the tree."
```

---

## 6. Record template

```yaml
- record_id: <TOPIC>-<NNN>
  kind: GAME | DATA | VIDEO | WIN32 | OBJ | TOOL | HOST | LIC
  topic_id: <TOPIC>
  title: "Short noun phrase"
  status: VERIFIED | SOURCED | INFERRED
  verified_date: YYYY-MM-DD
  statement: "What the source says, with exact values and units"
  consequence: "What it means for this project, or where it is implemented"
  sources:
    - "Document, executable, repository or tool, revision/commit/path/symbol/hash, URL"
  verification: "How and when it was confirmed, or why it is not yet confirmed; then any 'Revised <date> (core-log entry N): ...' notes"
```

---

## 7. Maintenance boundary

- Keep external facts, their sources, and their verification status here.
- Keep build results, failures, rationale and chronology in `core-log.md`; cite a log entry number in `verification` instead of repeating it.
- Do not add speculative records for topics that have not been looked up. An unanswered question stays out of this file until a source answers it.
- Keep this file current rather than historical: when a record's source is replaced by a newer document or tool version, or its fact changes, revise the record in place and let git and `core-log.md` carry the history (section 1).
- A record may only be VERIFIED when the fact was confirmed on this project's own hardware, tools or files. A fact read from a document and not tried is SOURCED. A conclusion reached by eliminating alternatives without a document is INFERRED, and must say so in `verification`.
- Records for the Win32 and DirectDraw contract are added only when a specific API's behaviour costs time or is implemented in a way a reader would otherwise doubt; the port's own source comments carry the per-function reasoning.
- A `core-syntax.md` audit is required whenever this file changes, per `.ai/core.md`.

```yaml
last_reviewed: 2026-12-08
```

---

## 8. Retired record ids

These ids are no longer records. Each one's facts that are still true were carried into the record named, so code, documents and log entries that cite a retired id should be read as citing that record. The summary is what the retired record said, kept so an old citation can be understood; it is not current fact. The full text is in git history.

| Retired id | Now in | What it said |
|---|---|---|
| None. | None. | None. |
