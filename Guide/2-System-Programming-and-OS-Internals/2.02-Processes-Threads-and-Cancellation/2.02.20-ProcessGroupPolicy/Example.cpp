//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02.20] ProcessGroupPolicy — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: The shell receives its environment, a native thread is joined, and the owned sleep
/// group is signaled and reaped.
/// Expected result: The shell receives its environment, a native thread is joined, and the owned
/// sleep group is signaled and reaped.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/posix_process/main.cpp
/// Platform: Linux and macOS
/// Build target: guide_2_02_20

#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <iostream>
#include <pthread.h>
#include <spawn.h>
#include <stdexcept>
#include <string_view>
#include <sys/wait.h>
#include <system_error>
#include <unistd.h>

extern char **environ;

void check(int error, const char *operation) {
    if (error)
        throw std::system_error(error, std::generic_category(), operation);
}

int reap(pid_t child) {
    int status{};
    pid_t result;
    do {
        /// [2.02.08] waitpid: Waits for or polls a child's state and can reap a terminated child. The
        /// status word encodes exit or signal information.
        result = waitpid(child, &status, 0);
    } while (result < 0 && errno == EINTR);
    if (result < 0)
        check(errno, "waitpid");
    return status;
}

//# [2.02.20] ProcessGroupPolicy: Creates a child-owned process group before execution so shutdown
//# can address related processes by group. Descendants can deliberately leave the group.
struct ProcessGroupPolicy {
    posix_spawnattr_t attr;
    ProcessGroupPolicy() {
        check(posix_spawnattr_init(&attr), "posix_spawnattr_init");
        try {
            check(posix_spawnattr_setpgroup(&attr, 0), "setpgroup");
            check(posix_spawnattr_setflags(&attr, POSIX_SPAWN_SETPGROUP), "setflags");
        } catch (...) {
            posix_spawnattr_destroy(&attr);
            throw;
        }
    }
    ProcessGroupPolicy(const ProcessGroupPolicy &) = delete;
    ~ProcessGroupPolicy() {
        posix_spawnattr_destroy(&attr);
    }
};

void *worker(void *data) noexcept {
    *static_cast<int *>(data) = 17;
    return data;
}
void harmless_signal(int) noexcept {}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() try {
    /// [2.02.16] setenv: Copies a value into the process environment. Unlike putenv, it does not
    /// borrow the caller's input buffer.
    check(setenv("CCREF_CHILD_DEMO", "ready", 1) == 0 ? 0 : errno, "setenv");
    /// [2.02.15] getenv: Returns a borrowed string in the process environment. Later environment
    /// mutation can invalidate the result.
    const char *env = getenv("CCREF_CHILD_DEMO");
    if (!env || std::string_view(env) != "ready")
        return 1;

    /// [2.02.17] sigaction: Installs or queries a signal disposition with explicit masking and flags.
    struct sigaction action{};
    action.sa_handler = harmless_signal;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGUSR1, &action, nullptr) < 0)
        check(errno, "sigaction");

    int value = 0;
    pthread_t thread;
    /// [2.02.11] pthread_create: Starts a native thread in the process. The thread can run before the
    /// creator continues.
    check(pthread_create(&thread, nullptr, worker, &value), "pthread_create");
    void *result = nullptr;
    /// [2.02.12] pthread_join: Waits for a joinable thread and collects its result. Successful join
    /// synchronizes with thread completion.
    check(pthread_join(thread, &result), "pthread_join");
    if (result != &value || value != 17)
        return 1;

    char command[] = "/bin/sh", flag[] = "-c";
    char script[] = "test \"$CCREF_CHILD_DEMO\" = ready";
    char *const argv[]{command, flag, script, nullptr};
    pid_t child{};
    /// [2.02.02] posix_spawn: Starts a program with specified descriptor and attribute actions. It
    /// reduces child-side code in a multithreaded launcher.
    check(posix_spawn(&child, command, nullptr, nullptr, argv, environ), "spawn");
    int status = reap(child);
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
        return 1;

    char sh[] = "sh";
    char *const searched[]{sh, flag, script, nullptr};
    /// [2.02.03] posix_spawnp: Like posix_spawn, with an executable search when the file operand has
    /// no slash.
    check(posix_spawnp(&child, sh, nullptr, nullptr, searched, environ), "spawnp");
    status = reap(child);
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
        return 1;

    /// [2.02.04] fork: Creates a child with inherited process state and descriptor references. In a
    /// multithreaded process the child begins with only the calling thread.
    child = fork();
    if (child < 0)
        check(errno, "fork");
    if (child == 0) {
        /// [2.02.05] execve: Replaces the calling process image. Descriptors survive unless configured
        /// close-on-exec or otherwise affected by exec.
        execve(command, argv, environ);
        _exit(127);
    }
    status = reap(child);
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
        return 1;

    ProcessGroupPolicy group;
    char sleep[] = "/bin/sleep", seconds[] = "15";
    char *const sleeper[]{sleep, seconds, nullptr};
    check(posix_spawn(&child, sleep, nullptr, &group.attr, sleeper, environ), "spawn");
    /// [2.02.09] kill: Requests signal delivery to a process or process group. A negative group
    /// operand selects the group according to POSIX rules.
    const int signal_error = kill(-child, SIGTERM) < 0 ? errno : 0;
    status = reap(child);
    check(signal_error, "kill group");
    return WIFSIGNALED(status) && WTERMSIG(status) == SIGTERM ? 0 : 1;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
