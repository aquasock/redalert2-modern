// SPDX-License-Identifier: GPL-3.0-or-later
// Linux implementations of the host's operating-system services
// (platform/sdl/host_os.hpp; host_apple.mm is the macOS/iOS file,
// platform/win/host_win.cpp the Windows one). The only host file with Linux-only
// calls; no SDL here (callers pass SDL's window handles as void *).
//
// The Linux build is the desktop, terminal-started form of the game: there is no app
// bundle, no folder picker, no touch toolbar and no audio-session life cycle, so the
// functions that exist for the iPhone answer as macOS answers them (false, nothing),
// and the two that matter on a desktop — a fresh process for a crash report and for a
// relaunch — use fork/exec, which Linux has.
#include "../sdl/host_os.hpp"

#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ucontext.h>
#include <sys/wait.h>
#include <unistd.h>

#include <string>
#include <vector>

namespace {

// $XDG_DATA_HOME (default ~/.local/share) or $XDG_STATE_HOME (default ~/.local/state),
// with the app's own folder under it.
std::string xdg_dir(const char *variable, const char *home_suffix)
{
    const char *set = getenv(variable);
    if (set && *set) return std::string(set);
    const char *home = getenv("HOME");
    return std::string(home && *home ? home : ".") + home_suffix;
}

}  // namespace

namespace hostos {

std::string executable_path()
{
    char path[PATH_MAX];
    ssize_t n = readlink("/proc/self/exe", path, sizeof path - 1);
    if (n <= 0) return std::string();
    path[n] = 0;
    return std::string(path, (size_t)n);
}

// A desktop launch, not a terminal one (lane L1, as wormeyman's linux-native has it): an app
// started from a .desktop entry, a menu or a file manager has no terminal on standard input,
// while one typed at a shell has. So a desktop launch is the app: first-run setup asks for the
// game folder, the settings and the log file are the app's, and -- through main.cpp's
// pause_on_focus_loss = app -- the game pauses when the window loses the focus instead of
// running on unseen behind a frozen picture. RA2_NATIVE_FROM_TERMINAL=1 forces the terminal
// path for a launch that wants it whatever its input is; the checks need it deterministically,
// because a harness starting the game down a pipe has no tty either. A test run is exempt
// anyway (--run-to, --skirmish and --smoke-test are never app mode), so this only decides what
// a player's ordinary start does.
bool launched_as_app() { return !isatty(0) && getenv("RA2_NATIVE_FROM_TERMINAL") == nullptr; }

std::string settings_dir() { return xdg_dir("XDG_DATA_HOME", "/.local/share") + "/RA2Native"; }
std::string game_write_dir() { return settings_dir() + "/Game"; }
std::string log_dir() { return xdg_dir("XDG_STATE_HOME", "/.local/state") + "/RA2Native/logs"; }

// Runs this executable again as "--crash-report <log>" (as the Windows host does), from
// the fault handler: fork and exec are both async-signal-safe.
bool start_crash_report(const char *self, const char *log)
{
    if (!self || !*self) return false;
    pid_t pid = fork();
    if (pid < 0) return false;
    if (pid == 0) {
        execl(self, self, "--crash-report", (log && *log) ? log : "-", (char *)nullptr);
        _exit(127);
    }
    return true;
}
bool crash_report_at_next_start() { return false; }

bool relaunch(const char *self, const std::vector<std::string> &args)
{
    if (!self || !*self) return false;
    std::vector<std::string> argv_storage;
    argv_storage.push_back(self);
    argv_storage.push_back("--after-pid=" + std::to_string((long)getpid()));
    for (const std::string &a : args) argv_storage.push_back(a);
    std::vector<char *> argv;
    for (std::string &a : argv_storage) argv.push_back(&a[0]);
    argv.push_back(nullptr);
    pid_t pid = fork();
    if (pid < 0) return false;
    if (pid == 0) {
        execv(self, argv.data());
        _exit(127);
    }
    return true;
}
bool relaunch_supported() { return true; }

void wait_for_process(long pid)
{
    // Not our child (the new process is the forked one's), so waitpid cannot reap it:
    // poll until it is gone, as the Mac host does (10 s at most).
    for (int i = 0; i < 200 && pid > 0 && (kill((pid_t)pid, 0) == 0 || errno == EPERM); ++i) usleep(50000);
}

void reveal_file(const char *) {}   // nothing to open a file manager with, as on iOS

// The ucontext run_progress.cpp's signal handler passes: x86_64's gregs hold the
// faulting instruction's address.
bool fault_pc(void *context, uintptr_t *pc)
{
#if defined(__x86_64__)
    if (!context) return false;
    *pc = (uintptr_t)((const ucontext_t *)context)->uc_mcontext.gregs[REG_RIP];
    return true;
#else
    (void)context; (void)pc;
    return false;
#endif
}

// Test input through the system's own queue: not on Linux (SDL's events are used).
bool post_system_click(void *, double, double) { return false; }
bool post_system_keys(void *, const char *) { return false; }

// The game reads the installation where it is, as on the Mac and Windows.
bool imports_game_files() { return false; }
bool pick_import_folder(void *, void (*)(void *, const char *), void *) { return false; }
bool usable_rect(void *, Rect *) { return false; }
void watch_audio_interruptions(void (*)(bool)) {}
bool toolbar_create(void *, ToolbarItem const *, int, void (*)(int)) { return false; }
void toolbar_set(int, bool, const char *) {}
void toolbar_place(Rect) {}
bool toolbar_hit(double, double) { return false; }
void toolbar_show(bool) {}
void skip_button_create(void *, void (*)()) {}
void skip_button_show(bool) {}
void keys_button_create(void *, void (*)()) {}
void keys_button_show(bool) {}
void keys_button_set(bool) {}
void keys_button_place(Rect) {}
bool app_active() { return false; }
bool background_task_begin(const char *) { return false; }
void background_task_end() {}
bool background_task_expired() { return false; }
double background_time_remaining() { return -1; }
std::string device_report() { return ""; }
void exclude_from_backup(const char *) {}

}  // namespace hostos
