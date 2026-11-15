//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.14] posix_spawn_file_actions_addclose — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: File actions construct the child's descriptor table before exec. Close unused pipe
/// ends in both processes or EOF will never arrive. argv is an argument vector, with no shell
/// expansion.
/// Expected result: cat receives OK followed by EOF. Parent output draining ends and the child is
/// reaped.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/posix_spawn_pipes/main.cpp
/// Platform: Linux and macOS
/// Build target: guide_3_01_14

#include <cerrno>
#include <csignal>
#include <fcntl.h>
#include <iostream>
#include <poll.h>
#include <spawn.h>
#include <stdexcept>
#include <string>
#include <sys/wait.h>
#include <system_error>
#include <unistd.h>
#include <utility>
#include <vector>

extern char **environ;
void check(int code, const char *call) {
    if (code)
        throw std::system_error(code, std::generic_category(), call);
}
struct Fd {
    int n = -1;
    Fd() = default;
    Fd(const Fd &) = delete;
    ~Fd() {
        reset();
    }
    void reset() {
        if (n >= 0)
            close(std::exchange(n, -1));
    }
};
struct Pipe {
    Fd read, write;
    Pipe() {
        int ends[2]{};
        if (pipe(ends) < 0)
            check(errno, "pipe");
        read.n = ends[0];
        write.n = ends[1];
        for (const int n : ends) {
            if (n < 3)
                throw std::runtime_error("standard descriptor missing");
            if (fcntl(n, F_SETFD, FD_CLOEXEC) < 0)
                check(errno, "fcntl");
        }
    }
};
struct Actions {
    posix_spawn_file_actions_t value;
    Actions() {
        /// [3.01.12] posix_spawn_file_actions_init: Initializes a mutable collection of actions the child
        /// applies before exec.
        check(posix_spawn_file_actions_init(&value), "init actions");
    }
    Actions(const Actions &) = delete;
    ~Actions() {
        /// [3.01.15] posix_spawn_file_actions_destroy: Releases resources belonging to the action object.
        /// It does not close the original descriptors owned by the parent.
        posix_spawn_file_actions_destroy(&value);
    }
    void dup(int from, int to) {
        /// [3.01.13] posix_spawn_file_actions_adddup2: Records an ordered descriptor duplication,
        /// typically onto standard input, output or error.
        check(posix_spawn_file_actions_adddup2(&value, from, to), "adddup2");
    }
    void close(int fd) {
        //# [3.01.14] posix_spawn_file_actions_addclose: Records a child-side close. Closing unused writer
        //# descriptors is required for deterministic EOF in the reader.
        check(posix_spawn_file_actions_addclose(&value, fd), "addclose");
    }
};
/// [3.01.23] PosixArgvPolicy: Builds the mutable pointer array accepted by posix_spawn from owned
/// string arguments. Direct invocation bypasses shell interpretation.
struct PosixArgvPolicy {
    static std::vector<char *> make(std::vector<std::string> &args) {
        if (args.empty() || args[0].empty())
            throw std::invalid_argument("argv[0]");
        std::vector<char *> result;
        for (auto &arg : args) {
            if (arg.find('\0') != std::string::npos)
                throw std::invalid_argument("argv NUL");
            result.push_back(arg.data());
        }
        result.push_back(nullptr);
        return result;
    }
};
struct Child {
    pid_t pid;
    int reap() {
        int status{};
        pid_t got;
        do {
            got = waitpid(pid, &status, 0);
        } while (got < 0 && errno == EINTR);
        if (got < 0)
            check(errno, "waitpid");
        pid = -1;
        return status;
    }
    ~Child() {
        if (pid <= 0)
            return;
        kill(pid, SIGKILL);
        while (waitpid(pid, nullptr, 0) < 0 && errno == EINTR) {
        }
    }
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() try {
    /// A standalone console process. Keep this process-global setting out of libraries.
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
        check(errno, "signal");
    Pipe in, out;
    Actions actions;
    actions.dup(in.read.n, STDIN_FILENO);
    actions.dup(out.write.n, STDOUT_FILENO);
    for (int fd : {in.read.n, in.write.n, out.read.n, out.write.n})
        actions.close(fd);
    std::vector<std::string> arguments{"/bin/cat"};
    const auto argv = PosixArgvPolicy::make(arguments);
    pid_t pid{};
    check(posix_spawn(&pid, argv[0], &actions.value, nullptr, argv.data(), environ), "posix_spawn");
    Child child{pid};
    in.read.reset();
    out.write.reset();
    /// This fixture fits in an empty pipe. Larger requests need simultaneous feed and drain.
    if (write(in.write.n, "OK\n", 3) != 3)
        throw std::runtime_error("pipe write");
    in.write.reset();
    std::string result;
    for (;;) {
        pollfd p{out.read.n, POLLIN, 0};
        const int ready = poll(&p, 1, 1000);
        if (ready < 0 && errno == EINTR)
            continue;
        if (ready < 0)
            check(errno, "poll");
        if (ready == 0)
            throw std::runtime_error("pipe timed out");
        char bytes[32];
        const auto n = read(out.read.n, bytes, sizeof bytes);
        if (n < 0 && errno == EINTR)
            continue;
        if (n < 0)
            check(errno, "read");
        if (n == 0)
            break;
        if (result.size() + static_cast<std::size_t>(n) > 128)
            throw std::length_error("capture");
        result.append(bytes, static_cast<std::size_t>(n));
    }
    const auto status = child.reap();
    return WIFEXITED(status) && WEXITSTATUS(status) == 0 && result == "OK\n" ? 0 : 1;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
