//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.27] DurableFileWriter — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Descriptors own kernel references. Retry interrupted I/O where appropriate, handle
/// short transfers and synchronize the staged file before publishing its name. A successful
/// rename alone does not promise crash durability.
/// Expected result: The staged file becomes record.bin with bytes R001. Use a fresh private
/// fixture directory.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/posix_files/main.cpp
/// Platform: Linux and macOS · local filesystem
/// Build target: guide_2_01_27

#include <cerrno>
#include <fcntl.h>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <sys/stat.h>
#include <system_error>
#include <unistd.h>
#include <utility>

[[noreturn]] void fail(const char *operation) {
    const int value = errno;
    throw std::system_error(value, std::generic_category(), operation);
}

struct Fd {
    int value;
    explicit Fd(int fd) : value(fd) {
        if (fd < 0)
            /// [2.01.12] open: Creates an open file description and returns a descriptor referencing it.
            /// Creation can apply the process umask.
            fail("open");
    }
    Fd(const Fd &) = delete;
    ~Fd() {
        if (value >= 0)
            /// [2.01.16] close: Releases a descriptor number. Other descriptors referencing the same open
            /// description can keep it alive.
            ::close(value);
    }
    void checked_close() {
        if (::close(std::exchange(value, -1)) < 0)
            fail("close");
    }
};

void write_all(int fd, std::string_view data) {
    while (!data.empty()) {
        /// [2.01.15] write: Transfers bytes from the caller and advances the open description's offset as
        /// applicable. Pipes can exert backpressure.
        const auto n = ::write(fd, data.data(), data.size());
        if (n < 0 && errno == EINTR)
            continue;
        if (n < 0)
            fail("write");
        if (n == 0)
            throw std::runtime_error("write made no progress");
        data.remove_prefix(static_cast<std::size_t>(n));
    }
}

void sync(int fd) {
    /// [2.01.09] fsync: Requests synchronization of file data and relevant metadata to the storage
    /// layer. A directory entry can require a separate directory sync where supported.
    while (::fsync(fd) < 0) {
        if (errno != EINTR)
            fail("fsync");
    }
}

/// [2.01.26] SymlinkRaceGuard: Uses a trusted root descriptor and opens a validated child
/// component without following its final symlink. It inspects the actual opened object.
struct SymlinkRaceGuard {
    Fd root;
    explicit SymlinkRaceGuard(const char *dir)
        : root(::open(dir, O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW)) {}
    Fd leaf(std::string_view name, int flags, mode_t mode = 0600) const {
        if (name.empty() || name == "." || name == ".." || name.find('/') != name.npos ||
            name.find('\0') != name.npos)
            throw std::invalid_argument("invalid leaf");
        const std::string path(name);
        /// [2.01.13] openat: Resolves a relative pathname against a directory descriptor. A trusted
        /// directory handle stays bound to the opened object across renames.
        return Fd(::openat(root.value, path.c_str(), flags | O_CLOEXEC | O_NOFOLLOW, mode));
    }
};

//# [2.01.27] DurableFileWriter: Stages data in a sibling file, checks writes and file sync,
//# renames it and requests directory sync.
struct DurableFileWriter {
    const SymlinkRaceGuard &guard;
    void publish(std::string_view data) const {
        auto stage = guard.leaf("stage.tmp", O_RDWR | O_CREAT | O_EXCL);
        bool published = false;
        try {
            write_all(stage.value, data);
            ssize_t changed;
            do {
                /// [2.01.18] pwrite: Writes at a specified offset while leaving the shared seek position alone.
                /// Linux O_APPEND can override the expected offset behavior.
                changed = ::pwrite(stage.value, "R", 1, 0);
            } while (changed < 0 && errno == EINTR);
            if (changed < 0)
                fail("pwrite");
            if (changed != 1)
                throw std::runtime_error("short patch");
            /// [2.01.19] lseek: Changes the file offset associated with the open description. Duplicated
            /// descriptors can observe the same position.
            if (::lseek(stage.value, 0, SEEK_CUR) != static_cast<off_t>(data.size()))
                throw std::runtime_error("unexpected shared offset");
            sync(stage.value);
            stage.checked_close();
            if (::renameat(guard.root.value, "stage.tmp", guard.root.value, "record.bin") < 0)
                fail("renameat");
            published = true;
            sync(guard.root.value);
        } catch (...) {
            if (!published)
                ::unlinkat(guard.root.value, "stage.tmp", 0);
            throw;
        }
    }
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) try {
    if (argc != 2)
        return 2;
    SymlinkRaceGuard guard(argv[1]);
    DurableFileWriter{guard}.publish("X001");
    auto file = guard.leaf("record.bin", O_RDONLY | O_NONBLOCK);
    struct stat info{};
    /// [2.01.20] fstat: Reads metadata from the opened object, avoiding a second path lookup.
    if (::fstat(file.value, &info) < 0)
        fail("fstat");
    if (!S_ISREG(info.st_mode) || info.st_size != 4)
        return 1;
    char first{}, sequential{};
    ssize_t n;
    do {
        /// [2.01.17] pread: Reads at a specified offset without changing the shared seek position.
        n = ::pread(file.value, &first, 1, 3);
    } while (n < 0 && errno == EINTR);
    if (n != 1)
        return 1;
    do {
        /// [2.01.14] read: Reads into caller-owned storage and advances a seekable file's shared offset.
        /// Short reads are valid.
        n = ::read(file.value, &sequential, 1);
    } while (n < 0 && errno == EINTR);
    if (n != 1)
        return 1;
    file.checked_close();
    return first == '1' && sequential == 'R' ? 0 : 1;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
