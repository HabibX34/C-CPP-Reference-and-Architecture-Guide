//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.23] FramedMessageChannel — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: The pipe-only test exercises readiness without requiring a Unix socket. The full
/// mode adds Unix sockets and shared memory. epoll is Linux-specific; kqueue is the macOS/BSD
/// path. Each object is unlinked or closed by its owner.
/// Expected result: The complete mode checks FIFO, socket frames and shared memory. Pipe-only
/// checks fcntl, dup2 and poll with epoll or kqueue. Linux execution reached the socket test,
/// which was restricted in the verification environment.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/posix_ipc/main.cpp
/// Platform: Linux and macOS · short scratch path
/// Build target: guide_2_03_23

#include <array>
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <fcntl.h>
#include <filesystem>
#include <iostream>
#include <poll.h>
#include <stdexcept>
#include <string>
#include <string_view>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <system_error>
#include <unistd.h>
#if defined(__linux__)
#include <sys/epoll.h>
#elif defined(__APPLE__)
#include <sys/event.h>
#endif

[[noreturn]] void os_error(const char *call) {
    const int code = errno;
    throw std::system_error(code, std::generic_category(), call);
}
struct Fd {
    int n;
    explicit Fd(int fd, const char *operation = "descriptor") : n(fd) {
        if (fd < 0)
            os_error(operation);
    }
    Fd(const Fd &) = delete;
    ~Fd() {
        close(n);
    }
};
void cloexec(int fd) {
    /// [2.03.05] fcntl: Queries or changes descriptor flags, file-status flags, locks or duplicated
    /// descriptors depending on the command.
    if (fcntl(fd, F_SETFD, FD_CLOEXEC) < 0)
        os_error("fcntl");
}
void nonblocking_ready(int fd) {
    pollfd p{fd, POLLIN, 0};
    /// [2.03.22] poll: Waits for readiness across a descriptor array. Readiness allows attempting an
    /// operation without assuming a whole frame will fit.
    const int r = poll(&p, 1, 1000);
    if (r < 0)
        os_error("poll");
    if (r != 1 || !(p.revents & POLLIN))
        throw std::runtime_error("readiness");
#if defined(__linux__)
    /// [2.03.24] epoll_create1: Creates an epoll instance whose interest list persists across waits.
    Fd queue(epoll_create1(EPOLL_CLOEXEC), "epoll_create1");
    epoll_event event{};
    event.events = EPOLLIN;
    event.data.fd = fd;
    /// [2.03.25] epoll_ctl: Adds, modifies or deletes an interest. User data identifies the
    /// registration when readiness is reported.
    if (epoll_ctl(queue.n, EPOLL_CTL_ADD, fd, &event) < 0)
        os_error("epoll_ctl");
    /// [2.03.26] epoll_wait: Copies ready events out of an epoll instance. A returned event can
    /// outlive a logical registration if application state races.
    if (epoll_wait(queue.n, &event, 1, 1000) != 1 || event.data.fd != fd)
        throw std::runtime_error("epoll readiness");
#elif defined(__APPLE__)
    /// [2.03.27] kqueue: Creates a kernel event queue descriptor. Filters represent readiness and
    /// other event sources.
    Fd queue(kqueue());
    cloexec(queue.n);
    /// [2.03.28] kevent: Applies registration changes and retrieves available events. Filter-specific
    /// data and EV_ERROR can report per-change outcomes.
    struct kevent change{}, event{};
    EV_SET(&change, fd, EVFILT_READ, EV_ADD, 0, 0, nullptr);
    const timespec deadline{1, 0};
    if (kevent(queue.n, &change, 1, &event, 1, &deadline) != 1 || (event.flags & EV_ERROR) ||
        event.ident != static_cast<uintptr_t>(fd))
        throw std::runtime_error("kqueue readiness");
#endif
}

//# [2.03.23] FramedMessageChannel: Encodes a bounded big-endian length prefix followed by raw
//# payload. It loops over partial socket transfers.
struct FramedMessageChannel {
    /// [2.03.09] socket: Creates an endpoint with the requested address family and transport
    /// semantics.
    int socket;
    static constexpr std::size_t limit = 65536;
    void send_all(std::string_view bytes) const {
        while (!bytes.empty()) {
#ifdef MSG_NOSIGNAL
            constexpr int flags = MSG_NOSIGNAL;
#else
            constexpr int flags = 0;
#endif
            /// [2.03.14] send: Writes bytes to a connected socket. A stream does not preserve message
            /// boundaries.
            const auto n = ::send(socket, bytes.data(), bytes.size(), flags);
            if (n < 0 && errno == EINTR)
                continue;
            if (n < 0)
                os_error("send");
            if (!n)
                throw std::runtime_error("send made no progress");
            bytes.remove_prefix(static_cast<std::size_t>(n));
        }
    }
    void receive_all(char *data, std::size_t size) const {
        while (size) {
            /// [2.03.15] recv: Receives bytes or a datagram depending on the socket type. Stream reads can
            /// return part of a frame.
            const auto n = ::recv(socket, data, size, 0);
            if (n < 0 && errno == EINTR)
                continue;
            if (n < 0)
                os_error("recv");
            if (!n)
                throw std::runtime_error("truncated frame");
            data += n;
            size -= static_cast<std::size_t>(n);
        }
    }
    void send(std::string_view message) const {
        if (message.size() > limit)
            throw std::length_error("frame");
        const auto n = static_cast<std::uint32_t>(message.size());
        const unsigned char prefix[4]{
            static_cast<unsigned char>(n >> 24), static_cast<unsigned char>(n >> 16),
            static_cast<unsigned char>(n >> 8), static_cast<unsigned char>(n)};
        send_all({reinterpret_cast<const char *>(prefix), sizeof prefix});
        send_all(message);
    }
    std::string receive() const {
        unsigned char header[4]{};
        receive_all(reinterpret_cast<char *>(header), sizeof header);
        std::size_t n = 0;
        for (unsigned b : header)
            n = n * 256 + b;
        if (n > limit)
            throw std::length_error("frame");
        std::string message(n, '\0');
        receive_all(message.data(), message.size());
        return message;
    }
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) try {
    if ((argc != 2 && argc != 3) || !std::filesystem::create_directory(argv[1]))
        return 2;
    const std::string_view mode = argc == 3 ? argv[2] : "";
    /// [2.03.03] pipe: Creates a byte stream with read and write descriptors. EOF becomes observable
    /// when all write descriptors are closed.
    if (!mode.empty() && mode != "pipe-only" && mode != "skip-shm")
        return 2;
    const std::string root = argv[1];
    int ends[2];
    if (pipe(ends) < 0)
        os_error("pipe");
    Fd reader(ends[0]), writer(ends[1]);
    cloexec(reader.n);
    cloexec(writer.n);
    Fd duplicate(fcntl(reader.n, F_DUPFD_CLOEXEC, 3), "F_DUPFD_CLOEXEC");
    /// [2.03.04] dup2: Makes a target descriptor reference the same open file description. If needed
    /// it closes the target as part of the duplication.
    if (dup2(reader.n, duplicate.n) < 0)
        os_error("dup2");
    cloexec(duplicate.n);
    if (write(writer.n, "p", 1) != 1)
        os_error("pipe write");
    nonblocking_ready(duplicate.n);
    char byte{};
    if (read(duplicate.n, &byte, 1) != 1 || byte != 'p')
        return 1;

    const std::string fifo = root + "/fifo";
    /// [2.03.08] mkfifo: Creates a named FIFO filesystem entry. Byte transfer happens through
    /// descriptors opened afterward.
    if (mkfifo(fifo.c_str(), 0600) < 0)
        os_error("mkfifo");
    Fd fifo_reader(open(fifo.c_str(), O_RDONLY | O_NONBLOCK | O_CLOEXEC));
    Fd fifo_writer(open(fifo.c_str(), O_WRONLY | O_NONBLOCK | O_CLOEXEC));
    if (write(fifo_writer.n, "f", 1) != 1 || read(fifo_reader.n, &byte, 1) != 1 || byte != 'f')
        return 1;
    if (unlink(fifo.c_str()) < 0)
        os_error("unlink FIFO");

    if (mode == "pipe-only")
        return 0;
    const std::string path = root + "/socket";
    sockaddr_un address{};
    address.sun_family = AF_UNIX;
#ifdef __APPLE__
    address.sun_len = sizeof address;
#endif
    if (path.size() >= sizeof address.sun_path)
        throw std::length_error("socket path");
    std::memcpy(address.sun_path, path.c_str(), path.size() + 1);
    Fd server(socket(AF_UNIX, SOCK_STREAM, 0), "server socket");
    Fd client(socket(AF_UNIX, SOCK_STREAM, 0), "client socket");
    cloexec(server.n);
    cloexec(client.n);
#ifdef SO_NOSIGPIPE
    int one = 1;
    if (setsockopt(client.n, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof one) < 0)
        os_error("setsockopt");
#endif
    auto *addr = reinterpret_cast<const sockaddr *>(&address);
    /// [2.03.10] bind: Associates a local address with a socket. A pathname Unix socket creates a
    /// directory entry.
    if (bind(server.n, addr, sizeof address) < 0)
        os_error("bind");
    /// [2.03.11] listen: Makes a connection-oriented socket passive and establishes a backlog hint.
    if (listen(server.n, 2) < 0)
        os_error("listen");
    /// [2.03.13] connect: Initiates a connection to the supplied address. A nonblocking connection
    /// can finish asynchronously.
    if (connect(client.n, addr, sizeof address) < 0)
        os_error("connect");
    /// [2.03.12] accept: Removes a pending connection and returns a separate connected descriptor.
    /// The listening descriptor remains available.
    Fd peer(accept(server.n, nullptr, nullptr), "accept");
    cloexec(peer.n);
    FramedMessageChannel{client.n}.send("hello");
    if (FramedMessageChannel{peer.n}.receive() != "hello")
        return 1;
    if (unlink(path.c_str()) < 0)
        os_error("unlink socket");

    if (mode == "skip-shm")
        return 0;
    const std::string name = "/ccref-" + std::to_string(getpid());
    /// [2.03.19] shm_open: Opens or creates a POSIX shared-memory object. New objects generally need
    /// sizing with ftruncate before mapping.
    Fd shared(shm_open(name.c_str(), O_CREAT | O_EXCL | O_RDWR, 0600), "shm_open");
    if (shm_unlink(name.c_str()) < 0)
        os_error("shm_unlink");
    if (ftruncate(shared.n, 4096) < 0)
        os_error("ftruncate");
    /// [2.03.20] mmap: Maps a file or other memory object at page granularity. MAP_SHARED changes can
    /// be visible to other mappings.
    void *view = mmap(nullptr, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, shared.n, 0);
    if (view == MAP_FAILED)
        os_error("mmap");
    std::memcpy(view, "ok", 2);
    const bool valid = std::memcmp(view, "ok", 2) == 0;
    /// [2.03.21] munmap: Removes virtual mappings over the specified range. Aliases into unmapped
    /// pages become invalid.
    if (munmap(view, 4096) < 0)
        os_error("munmap");
    return valid ? 0 : 1;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
