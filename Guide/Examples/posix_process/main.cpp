//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Native POSIX launch group and worker lifecycle
//! ============================================================================
/// Target  Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The shell receives its environment, a native thread is joined, and the owned sleep group is
/// signaled and reaped.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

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
        result = waitpid(child, &status, 0);
    } while (result < 0 && errno == EINTR);
    if (result < 0)
        check(errno, "waitpid");
    return status;
}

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

int main() try {
    check(setenv("CCREF_CHILD_DEMO", "ready", 1) == 0 ? 0 : errno, "setenv");
    const char *env = getenv("CCREF_CHILD_DEMO");
    if (!env || std::string_view(env) != "ready")
        return 1;

    struct sigaction action{};
    action.sa_handler = harmless_signal;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGUSR1, &action, nullptr) < 0)
        check(errno, "sigaction");

    int value = 0;
    pthread_t thread;
    check(pthread_create(&thread, nullptr, worker, &value), "pthread_create");
    void *result = nullptr;
    check(pthread_join(thread, &result), "pthread_join");
    if (result != &value || value != 17)
        return 1;

    char command[] = "/bin/sh", flag[] = "-c";
    char script[] = "test \"$CCREF_CHILD_DEMO\" = ready";
    char *const argv[]{command, flag, script, nullptr};
    pid_t child{};
    check(posix_spawn(&child, command, nullptr, nullptr, argv, environ), "spawn");
    int status = reap(child);
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
        return 1;

    char sh[] = "sh";
    char *const searched[]{sh, flag, script, nullptr};
    check(posix_spawnp(&child, sh, nullptr, nullptr, searched, environ), "spawnp");
    status = reap(child);
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
        return 1;

    child = fork();
    if (child < 0)
        check(errno, "fork");
    if (child == 0) {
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
    const int signal_error = kill(-child, SIGTERM) < 0 ? errno : 0;
    status = reap(child);
    check(signal_error, "kill group");
    return WIFSIGNALED(status) && WTERMSIG(status) == SIGTERM ? 0 : 1;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
