//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Descriptor relative file access and durable publish
//! ============================================================================
/// Target  Linux and macOS · local filesystem
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The staged file becomes record.bin with bytes R001. Use a fresh private fixture directory.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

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
            fail("open");
    }
    Fd(const Fd &) = delete;
    ~Fd() {
        if (value >= 0)
            ::close(value);
    }
    void checked_close() {
        if (::close(std::exchange(value, -1)) < 0)
            fail("close");
    }
};

void write_all(int fd, std::string_view data) {
    while (!data.empty()) {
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
    while (::fsync(fd) < 0) {
        if (errno != EINTR)
            fail("fsync");
    }
}

struct SymlinkRaceGuard {
    Fd root;
    explicit SymlinkRaceGuard(const char *dir)
        : root(::open(dir, O_RDONLY | O_DIRECTORY | O_CLOEXEC | O_NOFOLLOW)) {}
    Fd leaf(std::string_view name, int flags, mode_t mode = 0600) const {
        if (name.empty() || name == "." || name == ".." || name.find('/') != name.npos ||
            name.find('\0') != name.npos)
            throw std::invalid_argument("invalid leaf");
        const std::string path(name);
        return Fd(::openat(root.value, path.c_str(), flags | O_CLOEXEC | O_NOFOLLOW, mode));
    }
};

struct DurableFileWriter {
    const SymlinkRaceGuard &guard;
    void publish(std::string_view data) const {
        auto stage = guard.leaf("stage.tmp", O_RDWR | O_CREAT | O_EXCL);
        bool published = false;
        try {
            write_all(stage.value, data);
            ssize_t changed;
            do {
                changed = ::pwrite(stage.value, "R", 1, 0);
            } while (changed < 0 && errno == EINTR);
            if (changed < 0)
                fail("pwrite");
            if (changed != 1)
                throw std::runtime_error("short patch");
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

int main(int argc, char **argv) try {
    if (argc != 2)
        return 2;
    SymlinkRaceGuard guard(argv[1]);
    DurableFileWriter{guard}.publish("X001");
    auto file = guard.leaf("record.bin", O_RDONLY | O_NONBLOCK);
    struct stat info{};
    if (::fstat(file.value, &info) < 0)
        fail("fstat");
    if (!S_ISREG(info.st_mode) || info.st_size != 4)
        return 1;
    char first{}, sequential{};
    ssize_t n;
    do {
        n = ::pread(file.value, &first, 1, 3);
    } while (n < 0 && errno == EINTR);
    if (n != 1)
        return 1;
    do {
        n = ::read(file.value, &sequential, 1);
    } while (n < 0 && errno == EINTR);
    if (n != 1)
        return 1;
    file.checked_close();
    return first == '1' && sequential == 'R' ? 0 : 1;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
