// SPDX-License-Identifier: GPL-3.0-or-later
// Linux (glibc, x86_64) implementations of the port's operating-system services
// (port/src/os.hpp; os_apple.cpp is the macOS/iOS file, platform/win/os_win.cpp the
// Windows one). Native Linux build.
//
// One interface is glibc-specific: pthread_gettid_np (glibc 2.30+) is how a thread's
// kernel id is read from another thread, which is what GetCurrentThreadId and
// CreateThread's id output need. Everything else is POSIX plus /proc.
#if defined(__linux__)
#include "os.hpp"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statfs.h>
#include <sys/statvfs.h>
#include <sys/ucontext.h>
#include <unistd.h>

#include <string>
#include <vector>

namespace ra2port {
namespace os {

uint64_t monotonic_ns()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}

uint64_t thread_id()
{
    return (uint64_t)pthread_gettid_np(pthread_self());
}

uint64_t thread_id(pthread_t thread)
{
    return (uint64_t)pthread_gettid_np(thread);
}

FileTimes file_times(const struct stat &st)
{
    // Linux keeps no creation time in struct stat: st_ctim is the inode's change
    // time, the closest thing available without the path (statx's btime). The game
    // compares the other two; kernel32.cpp reports this one as ftCreationTime.
    FileTimes t;
    t.accessed = st.st_atim;
    t.modified = st.st_mtim;
    t.created = st.st_ctim;
    return t;
}

namespace {

std::string unescape_mount(const char *s)
{
    std::string out;
    for (const char *p = s; *p; ++p) {
        if (p[0] == '\\' && p[1] >= '0' && p[1] <= '7' && p[2] >= '0' && p[2] <= '7' && p[3] >= '0' && p[3] <= '7') {
            out += (char)((p[1] - '0') * 64 + (p[2] - '0') * 8 + (p[3] - '0'));
            p += 3;
        } else {
            out += *p;
        }
    }
    return out;
}

}  // namespace

// The mount point, file-system type and serial of the volume holding path, and its
// free and total bytes: the longest mount point in /proc/self/mountinfo that is a
// prefix of the resolved path, its type, statfs's file-system id, statvfs's sizes.
bool volume(const char *path, Volume *out)
{
    char real[PATH_MAX];
    if (!realpath(path, real) && !getcwd(real, sizeof real)) return false;
    struct statvfs sv;
    if (statvfs(real, &sv) != 0) return false;
    uint32_t serial = 0;
    struct statfs sf;
    if (statfs(real, &sf) == 0) serial = (uint32_t)sf.f_fsid.__val[0] ^ (uint32_t)sf.f_fsid.__val[1];

    std::string mount_point;
    std::string type;
    FILE *f = fopen("/proc/self/mountinfo", "r");
    if (f) {
        char line[4096];
        while (fgets(line, sizeof line, f)) {
            // mountinfo: id parent major:minor root mountpoint options [optional fields...] - type source superopts
            std::vector<std::string> tok;
            for (char *s = strtok(line, " \n"); s; s = strtok(nullptr, " \n")) tok.push_back(s);
            if (tok.size() < 6 || tok[4].empty()) continue;
            size_t dash = 0;
            while (dash < tok.size() && tok[dash] != "-") ++dash;
            if (dash + 1 >= tok.size()) continue;
            std::string mp = unescape_mount(tok[4].c_str());
            if (mp.size() < mount_point.size() || mp.size() > strlen(real)) continue;
            if (strncmp(real, mp.c_str(), mp.size()) != 0) continue;
            if (real[mp.size()] != 0 && real[mp.size()] != '/' && mp != "/") continue;
            mount_point = mp;
            type = tok[dash + 1];
        }
        fclose(f);
    }
    if (mount_point.empty()) mount_point = "/";
    out->mount_point = mount_point;
    out->serial = serial;
    out->type = type.empty() ? std::string("ext") : type;
    out->free_bytes = (uint64_t)sv.f_bavail * sv.f_frsize;
    out->total_bytes = (uint64_t)sv.f_blocks * sv.f_frsize;
    return true;
}

uint64_t physical_memory()
{
    long pages = sysconf(_SC_PHYS_PAGES), size = sysconf(_SC_PAGESIZE);
    if (pages <= 0 || size <= 0) return 0;
    return (uint64_t)pages * (uint64_t)size;
}

// The ucontext the signal handler gets (run_progress.cpp sigaction): x86_64's gregs
// hold the faulting instruction. There is no link register, so lr is the pc; the
// frame walk then follows rbp's saved-frame chain, as on the Windows build.
bool fault_registers(void *context, uintptr_t *pc, uintptr_t *lr, uintptr_t *fp)
{
#if defined(__x86_64__)
    if (!context) return false;
    const ucontext_t *uc = (const ucontext_t *)context;
    *pc = (uintptr_t)uc->uc_mcontext.gregs[REG_RIP];
    *lr = (uintptr_t)uc->uc_mcontext.gregs[REG_RIP];
    *fp = (uintptr_t)uc->uc_mcontext.gregs[REG_RBP];
    return true;
#else
    (void)context; (void)pc; (void)lr; (void)fp;
    return false;
#endif
}

}  // namespace os
}  // namespace ra2port
#endif
