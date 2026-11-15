//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03] IPC and Event Multiplexing
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Anonymous Pipes

//! ================================================================
//! [2.03.01] CreatePipe
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI CreatePipe(PHANDLE readPipe, PHANDLE writePipe, LPSECURITY_ATTRIBUTES attributes, DWORD size);
///
//! Core Definition
/// Creates the two endpoints of an anonymous pipe. The size hint does not establish a protocol or
/// an exact capacity guarantee.
//! Parameters and Return Value
/// Provide output handles, optional inheritance attributes and a size hint. Close unused endpoints
/// in parent and child.
/// Returns BOOL. Anonymous pipe reads and writes in this example are synchronous.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [2.03.02] SetHandleInformation
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI SetHandleInformation(HANDLE object, DWORD mask, DWORD flags);
///
//! Core Definition
/// Updates selected handle flags, including inheritance. It changes the handle entry in the
/// caller's process.
//! Parameters and Return Value
/// Pass the handle and mask. Clear HANDLE_FLAG_INHERIT on parent-only endpoints.
/// Returns BOOL. Configure before launching a child.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [2.03.03] pipe
/// Header / Library  <unistd.h>, <fcntl.h> · POSIX libc
///
//! Signature / Prototype
/// int pipe(int fildes[2]);
///
//! Core Definition
/// Creates a byte stream with read and write descriptors. EOF becomes observable when all write
/// descriptors are closed.
//! Parameters and Return Value
/// Provide a two-int array. Configure close-on-exec before any concurrent spawn, or use a platform
/// atomic acquisition API where available.
/// Returns 0 or -1 with errno. The array contains read then write descriptors on success.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.04] dup2
/// Header / Library  <unistd.h>, <fcntl.h> · POSIX libc
///
//! Signature / Prototype
/// int dup2(int fildes, int fildes2);
///
//! Core Definition
/// Makes a target descriptor reference the same open file description. If needed it closes the
/// target as part of the duplication.
//! Parameters and Return Value
/// Pass a valid source and intended target descriptor. Handle the equal-descriptor case and target
/// FD_CLOEXEC policy explicitly.
/// Returns the target descriptor or -1 with errno. Shared file status flags and offsets follow the
/// open description.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.05] fcntl
/// Header / Library  <unistd.h>, <fcntl.h> · POSIX libc
///
//! Signature / Prototype
/// int fcntl(int fildes, int cmd, ...);
///
//! Core Definition
/// Queries or changes descriptor flags, file-status flags, locks or duplicated descriptors
/// depending on the command.
//! Parameters and Return Value
/// Supply the command-specific argument type. F_SETFD changes descriptor flags. F_SETFL changes
/// status flags on the open description.
/// Return type is int, with command-specific successful values and -1 with errno on failure.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! Named Pipes

//! ================================================================
//! [2.03.06] CreateNamedPipeW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// HANDLE WINAPI CreateNamedPipeW(LPCWSTR name, DWORD openMode, DWORD pipeMode, DWORD maxInstances, DWORD outSize, DWORD inSize, DWORD timeout, LPSECURITY_ATTRIBUTES attributes);
///
//! Core Definition
/// Creates a server-side named pipe instance. Mode configures access, buffering, transmission type
/// and connection behavior.
//! Parameters and Return Value
/// Use a local pipe name, an access policy and the correct overlapped flag. Limit remote access or
/// add authentication as required.
/// Returns a handle or INVALID_HANDLE_VALUE.
//# Complete example  Guide/Examples/win_ipc/main.cpp

//! ================================================================
//! [2.03.07] ConnectNamedPipe
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI ConnectNamedPipe(HANDLE pipe, LPOVERLAPPED overlapped);
///
//! Core Definition
/// Accepts a client for a named pipe instance. A client can connect between server creation and
/// this call.
//! Parameters and Return Value
/// Pass a valid server instance. Supply persistent OVERLAPPED storage for an overlapped handle.
/// Handle ERROR_IO_PENDING and ERROR_PIPE_CONNECTED as distinct success paths. Other errors need
/// diagnosis.
//# Complete example  Guide/Examples/win_ipc/main.cpp

//! ================================================================
//! [2.03.08] mkfifo
/// Header / Library  <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// int mkfifo(const char* path, mode_t mode);
///
//! Core Definition
/// Creates a named FIFO filesystem entry. Byte transfer happens through descriptors opened
/// afterward.
//! Parameters and Return Value
/// Pass the pathname and permission bits subject to umask. Opening one end can wait for its peer.
/// Returns 0 or -1 with errno. Remove the filesystem entry when the service owns its lifetime.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! Local Sockets

//! ================================================================
//! [2.03.09] socket
/// Header / Library  <sys/socket.h> and <sys/un.h> · POSIX sockets
///
//! Signature / Prototype
/// int socket(int domain, int type, int protocol);
///
//! Core Definition
/// Creates an endpoint with the requested address family and transport semantics.
//! Parameters and Return Value
/// Use AF_UNIX and SOCK_STREAM for the local example. Select close-on-exec and blocking policy
/// before sharing.
/// Returns a descriptor or -1 with errno.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.10] bind
/// Header / Library  <sys/socket.h> and <sys/un.h> · POSIX sockets
///
//! Signature / Prototype
/// int bind(int socket, const struct sockaddr* address, socklen_t address_len);
///
//! Core Definition
/// Associates a local address with a socket. A pathname Unix socket creates a directory entry.
//! Parameters and Return Value
/// Supply the correct address family, address length and a controlled pathname. Avoid unlinking
/// arbitrary preexisting entries.
/// Returns 0 or -1 with errno, including address-in-use.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.11] listen
/// Header / Library  <sys/socket.h> and <sys/un.h> · POSIX sockets
///
//! Signature / Prototype
/// int listen(int socket, int backlog);
///
//! Core Definition
/// Makes a connection-oriented socket passive and establishes a backlog hint.
//! Parameters and Return Value
/// Pass a bound socket and backlog appropriate to the application. Queue limits depend on the OS.
/// Returns 0 or -1 with errno.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.12] accept
/// Header / Library  <sys/socket.h> and <sys/un.h> · POSIX sockets
///
//! Signature / Prototype
/// int accept(int socket, struct sockaddr* address, socklen_t* address_len);
///
//! Core Definition
/// Removes a pending connection and returns a separate connected descriptor. The listening
/// descriptor remains available.
//! Parameters and Return Value
/// Pass optional peer-address outputs or both null. Configure accepted descriptor flags on the
/// target platform.
/// Returns a connected descriptor or -1 with errno. Nonblocking readiness may be stale.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.13] connect
/// Header / Library  <sys/socket.h> and <sys/un.h> · POSIX sockets
///
//! Signature / Prototype
/// int connect(int socket, const struct sockaddr* address, socklen_t address_len);
///
//! Core Definition
/// Initiates a connection to the supplied address. A nonblocking connection can finish
/// asynchronously.
//! Parameters and Return Value
/// Supply a compatible socket and address. For pending completion, check SO_ERROR after readiness.
/// Returns 0 or -1 with errno. EINPROGRESS indicates a nonblocking attempt is pending.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.14] send
/// Header / Library  <sys/socket.h> and <sys/un.h> · POSIX sockets
///
//! Signature / Prototype
/// ssize_t send(int socket, const void* buffer, size_t length, int flags);
///
//! Core Definition
/// Writes bytes to a connected socket. A stream does not preserve message boundaries.
//! Parameters and Return Value
/// Pass a bounded buffer and flags. On a closed peer, use the platform's SIGPIPE policy and report
/// EPIPE.
/// Returns bytes accepted or -1 with errno. Loop for a complete frame.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.15] recv
/// Header / Library  <sys/socket.h> and <sys/un.h> · POSIX sockets
///
//! Signature / Prototype
/// ssize_t recv(int socket, void* buffer, size_t length, int flags);
///
//! Core Definition
/// Receives bytes or a datagram depending on the socket type. Stream reads can return part of a
/// frame.
//! Parameters and Return Value
/// Pass writable storage and flags. Reconstruct message boundaries explicitly on streams.
/// Returns bytes, 0 for orderly stream shutdown with a positive request size, or -1 with errno.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! Shared Memory and Mappings

//! ================================================================
//! [2.03.16] CreateFileMappingW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// HANDLE WINAPI CreateFileMappingW(HANDLE file, LPSECURITY_ATTRIBUTES attributes, DWORD protect, DWORD maxHigh, DWORD maxLow, LPCWSTR name);
///
//! Core Definition
/// Creates a mapping object backed by a file or the paging file. A mapping handle and a mapped view
/// have distinct lifetimes.
//! Parameters and Return Value
/// Pass file or INVALID_HANDLE_VALUE for pagefile-backed storage, protection and size. Select a
/// naming and access policy for IPC.
/// Returns a handle or null. Named objects can already exist, with an existing size.
//# Complete example  Guide/Examples/win_ipc/main.cpp

//! ================================================================
//! [2.03.17] MapViewOfFile
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// LPVOID WINAPI MapViewOfFile(HANDLE mapping, DWORD access, DWORD offsetHigh, DWORD offsetLow, SIZE_T bytesToMap);
///
//! Core Definition
/// Maps a view of the object into process virtual address space. Offset alignment follows the
/// system allocation granularity.
//! Parameters and Return Value
/// Pass mapping, access, aligned offset and length or documented zero-length mode. Synchronize
/// shared access separately.
/// Returns the base address or null. Unmap the original base with UnmapViewOfFile.
//# Complete example  Guide/Examples/win_ipc/main.cpp

//! ================================================================
//! [2.03.18] UnmapViewOfFile
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI UnmapViewOfFile(LPCVOID baseAddress);
///
//! Core Definition
/// Removes a view from this process. Other processes and mapping handles can keep the backing
/// object alive.
//! Parameters and Return Value
/// Pass the exact base returned by the mapping call. Stop using all aliases first.
/// Returns BOOL. Unmapping is distinct from an explicit persistence guarantee.
//# Complete example  Guide/Examples/win_ipc/main.cpp

//! ================================================================
//! [2.03.19] shm_open
/// Header / Library  <sys/mman.h> and <fcntl.h> · POSIX libc
///
//! Signature / Prototype
/// int shm_open(const char* name, int oflag, mode_t mode);
///
//! Core Definition
/// Opens or creates a POSIX shared-memory object. New objects generally need sizing with ftruncate
/// before mapping.
//! Parameters and Return Value
/// Use a valid slash-prefixed name, access flags and permissions. Use exclusive creation when
/// establishing ownership.
/// Returns a descriptor or -1 with errno. shm_unlink removes the name while existing references can
/// survive.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.20] mmap
/// Header / Library  <sys/mman.h> and <fcntl.h> · POSIX libc
///
//! Signature / Prototype
/// void* mmap(void* addr, size_t len, int prot, int flags, int fd, off_t off);
///
//! Core Definition
/// Maps a file or other memory object at page granularity. MAP_SHARED changes can be visible to
/// other mappings.
//! Parameters and Return Value
/// Supply positive length, valid protection and flags and an aligned offset. Size backing files
/// before access.
/// Returns an address or MAP_FAILED with errno. Access beyond the backing object can fault.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.21] munmap
/// Header / Library  <sys/mman.h> and <fcntl.h> · POSIX libc
///
//! Signature / Prototype
/// int munmap(void* addr, size_t len);
///
//! Core Definition
/// Removes virtual mappings over the specified range. Aliases into unmapped pages become invalid.
//! Parameters and Return Value
/// Pass a page-aligned base and valid length. Quiesce readers before unmapping.
/// Returns 0 or -1 with errno.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! Portable Readiness

//! ================================================================
//! [2.03.22] poll
/// Header / Library  <sys/mman.h> and <fcntl.h> · POSIX libc
///
//! Signature / Prototype
/// int poll(struct pollfd fds[], nfds_t nfds, int timeout);
///
//! Core Definition
/// Waits for readiness across a descriptor array. Readiness allows attempting an operation without
/// assuming a whole frame will fit.
//! Parameters and Return Value
/// Pass requested events, count and timeout in milliseconds. Inspect revents, including hangup and
/// error flags.
/// Returns the number of entries with reported events, 0 for timeout, or -1 with errno.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.23] FramedMessageChannel
/// Header / Library  <sys/mman.h> and <fcntl.h> · POSIX libc
///
//! Signature / Prototype
/// struct FramedMessageChannel;
///
//! Core Definition
/// Encodes a bounded big-endian length prefix followed by raw payload. It loops over partial socket
/// transfers.
//! Parameters and Return Value
/// Pass a connected stream and a payload within the declared size cap. Use one owner per message
/// direction or serialize writers.
/// Returns a complete payload or throws for truncated, oversized or failed frames.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! Linux Readiness

//! ================================================================
//! [2.03.24] epoll_create1
/// Header / Library  <sys/epoll.h> · Linux
///
//! Signature / Prototype
/// int epoll_create1(int flags);
///
//! Core Definition
/// Creates an epoll instance whose interest list persists across waits.
//! Parameters and Return Value
/// Use EPOLL_CLOEXEC for an event descriptor that should not survive exec.
/// Returns a descriptor or -1 with errno.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.25] epoll_ctl
/// Header / Library  <sys/epoll.h> · Linux
///
//! Signature / Prototype
/// int epoll_ctl(int epfd, int op, int fd, struct epoll_event* event);
///
//! Core Definition
/// Adds, modifies or deletes an interest. User data identifies the registration when readiness is
/// reported.
//! Parameters and Return Value
/// Pass an epoll descriptor, operation, target descriptor and event data where required. Choose
/// level or edge behavior intentionally.
/// Returns 0 or -1 with errno. Edge-triggered use needs nonblocking drain and rearm rules.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.26] epoll_wait
/// Header / Library  <sys/epoll.h> · Linux
///
//! Signature / Prototype
/// int epoll_wait(int epfd, struct epoll_event* events, int maxevents, int timeout);
///
//! Core Definition
/// Copies ready events out of an epoll instance. A returned event can outlive a logical
/// registration if application state races.
//! Parameters and Return Value
/// Pass writable event storage, a positive maximum and millisecond timeout. Track generation or
/// ownership for reused identifiers.
/// Returns the count, 0 for timeout, or -1 with errno.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! macOS Readiness

//! ================================================================
//! [2.03.27] kqueue
/// Header / Library  <sys/event.h> · macOS and BSD
///
//! Signature / Prototype
/// int kqueue(void);
///
//! Core Definition
/// Creates a kernel event queue descriptor. Filters represent readiness and other event sources.
//! Parameters and Return Value
/// Takes no arguments. Set close-on-exec if the descriptor must stay private to the process.
/// Returns a descriptor or -1 with errno.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! ================================================================
//! [2.03.28] kevent
/// Header / Library  <sys/event.h> · macOS and BSD
///
//! Signature / Prototype
/// int kevent(int kq, const struct kevent* changes, int nchanges, struct kevent* events, int nevents, const struct timespec* timeout);
///
//! Core Definition
/// Applies registration changes and retrieves available events. Filter-specific data and EV_ERROR
/// can report per-change outcomes.
//! Parameters and Return Value
/// Pass arrays with correct counts and optional timeout. Keep udata valid or use stable IDs.
/// Returns the event count, 0 for timeout, or -1 with errno. Inspect EV_ERROR in returned events.
//# Complete example  Guide/Examples/posix_ipc/main.cpp

//! Windows Completion

//! ================================================================
//! [2.03.29] CreateIoCompletionPort
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// HANDLE WINAPI CreateIoCompletionPort(HANDLE file, HANDLE existing, ULONG_PTR key, DWORD concurrency);
///
//! Core Definition
/// Creates an IOCP or associates an overlapped handle with an existing port. Completion packets
/// carry the key and operation pointer.
//! Parameters and Return Value
/// Supply an overlapped handle or INVALID_HANDLE_VALUE for creation without association. Choose
/// concurrency and key deliberately.
/// Returns a port handle or null. Keep association and operation state valid until packets are
/// drained.
//# Complete example  Guide/Examples/win_ipc/main.cpp

//! ================================================================
//! [2.03.30] GetQueuedCompletionStatus
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI GetQueuedCompletionStatus(HANDLE port, LPDWORD bytes, PULONG_PTR key, LPOVERLAPPED* operation, DWORD milliseconds);
///
//! Core Definition
/// Dequeues a completion or waits for a timeout. Failure with a nonnull operation identifies a
/// completed operation that failed.
//! Parameters and Return Value
/// Pass a port, writable outputs and a timeout. Discriminate a failed operation from absence of a
/// packet.
/// Returns BOOL. Capture GetLastError immediately and retain OVERLAPPED ownership through dequeue.
//# Complete example  Guide/Examples/win_ipc/main.cpp

//! ================================================================
//! [2.03.31] CancelIoEx
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI CancelIoEx(HANDLE file, LPOVERLAPPED operation);
///
//! Core Definition
/// Requests cancellation of matching pending operations. Completion can still succeed if the
/// operation finishes first.
//! Parameters and Return Value
/// Pass a handle and optionally one operation pointer. Continue draining completion afterward.
/// Returns BOOL. ERROR_NOT_FOUND can mean no matching operation remains. Cancelled completions can
/// carry ERROR_OPERATION_ABORTED.
//# Complete example  Guide/Examples/win_ipc/main.cpp
