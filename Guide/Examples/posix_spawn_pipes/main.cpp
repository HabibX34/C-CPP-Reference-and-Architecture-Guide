//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Direct POSIX argv launch with redirected descriptors
//! ============================================================================
/// Target  Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// cat receives OK followed by EOF. Parent output draining ends and the child is reaped.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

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
        check(posix_spawn_file_actions_init(&value), "init actions");
    }
    Actions(const Actions &) = delete;
    ~Actions() {
        posix_spawn_file_actions_destroy(&value);
    }
    void dup(int from, int to) {
        check(posix_spawn_file_actions_adddup2(&value, from, to), "adddup2");
    }
    void close(int fd) {
        check(posix_spawn_file_actions_addclose(&value, fd), "addclose");
    }
};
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
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
