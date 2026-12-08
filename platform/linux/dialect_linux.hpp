// SPDX-License-Identifier: GPL-3.0-or-later
// Forced include before port/include/ra2port/prelude.hpp for every recovered
// translation unit of the native x86_64 Linux build. It plays the part
// platform/win/dialect_win.hpp plays for the Windows build: the VC6 dialect meets
// the mingw-w64 headers AND a POSIX host's C library, and this file settles the
// collisions between them. (On the Mac those collisions do not arise: the SDK's
// headers do not react to _WIN32 or to the faked __GNUC__, and the x86-only blocks
// of winnt.h are compiled out because the target is arm64.)
#ifndef RA2_DIALECT_LINUX_HPP
#define RA2_DIALECT_LINUX_HPP
#if !defined(__linux__) || !defined(__x86_64__)
#error "dialect_linux.hpp is for the native x86_64 Linux build"
#endif

//  - glibc's sys/cdefs.h picks its extern-inline forms from __GNUC_STDC_INLINE__ (or
//    __GNUC_GNU_INLINE__). -fms-compatibility hides the __GNUC__ clang would define and
//    ra2_probe.py defines one instead (the mingw headers need to see "not gcc 7+"), so
//    glibc is told the GNU inline model explicitly; without it __extern_always_inline is
//    never defined and its <string.h>/<stdlib.h> overloads do not parse.
#define __GNUC_GNU_INLINE__ 1

//  - clang's own mm_malloc.h (reached from <x86intrin.h>, which winnt.h includes) reads
//    _WIN32 as "the MS CRT is here" and calls _aligned_malloc/_aligned_free. The port
//    implements those two VC6/MSVC CRT functions (port/src/crt.cpp); the mingw <malloc.h>
//    that the fake _WIN32 selects is glibc's, which declares neither.
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
void *_aligned_malloc(size_t size, size_t alignment);
void _aligned_free(void *block);
#ifdef __cplusplus
}
#endif

//  - winnt.h's x86 blocks (psdk_inc/intrin-impl.h) declare the 64-bit MSVC intrinsics with
//    __int64 (long long) and bittest them, while clang's own builtins — present because
//    -fms-extensions is on — take a 64-bit `long` on LP64. Types differ, so the two
//    declarations clash. The game never names any of them (nothing a VC6 target could emit
//    uses a 64-bit interlocked), and on the Mac the same blocks are compiled out by arch;
//    the __INTRINSIC_DEFINED_* guards (intrin-impl.h) leave them out here too.
#define __INTRINSIC_DEFINED__InterlockedAnd64
#define __INTRINSIC_DEFINED__InterlockedCompareExchange64
#define __INTRINSIC_DEFINED__InterlockedDecrement64
#define __INTRINSIC_DEFINED__InterlockedExchange64
#define __INTRINSIC_DEFINED__InterlockedExchangeAdd64
#define __INTRINSIC_DEFINED__InterlockedIncrement64
#define __INTRINSIC_DEFINED__InterlockedOr64
#define __INTRINSIC_DEFINED__InterlockedXor64
#define __INTRINSIC_DEFINED__bittest64
#define __INTRINSIC_DEFINED__bittestandcomplement64
#define __INTRINSIC_DEFINED__bittestandreset64
#define __INTRINSIC_DEFINED__bittestandset64
#define __INTRINSIC_DEFINED__interlockedbittestandreset64
#define __INTRINSIC_DEFINED__interlockedbittestandset64
#define __INTRINSIC_DEFINED__rotl64
#define __INTRINSIC_DEFINED__rotr64

//  - winsock.h's `select` takes ra2ws_fd_set, while the host's <sys/select.h> — pulled in by
//    glibc's <sys/types.h>, which the Mac's does not do — declares select with a host fd_set.
//    The one conflicting declaration is renamed (yr_sdk.py --lp64-host, winsock.h/winsock2.h):
//    the recovered tree never calls select (the port supplies it for Win32 callers through
//    wsock32.cpp), and a rename there would reach the game's own source.
#endif
