//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01] Filesystem and Durable Storage
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Path and Metadata

//! ================================================================
//! [2.01.01] std::filesystem::path
/// Header / Library  <filesystem> · C++20 standard library
///
//! Signature / Prototype
/// class path;
/// template<class Source> path(const Source& source, format fmt = auto_format);
///
//! Core Definition
/// Stores a pathname in the platform's native representation and provides lexical component
/// operations. Construction does not open the path.
//! Parameters and Return Value
/// Supply a supported source type and optional format. Use a wide native string or an explicitly
/// encoded boundary on Windows.
/// Path parsing and conversion can throw. Lexical normalization does not resolve symlinks or
/// establish containment.
//# Complete example  Guide/Examples/stdlib_fs/main.cpp

//! ================================================================
//! [2.01.02] std::filesystem::status
/// Header / Library  <filesystem> · C++20 standard library
///
//! Signature / Prototype
/// file_status status(const path& p);
/// file_status status(const path& p, error_code& ec) noexcept;
///
//! Core Definition
/// Obtains file type and permission information after following symlinks.
//! Parameters and Return Value
/// Pass the pathname and optionally a writable status code. Use symlink_status when inspecting the
/// link itself.
/// Returns file_status. Check the status type and ec. Metadata is a snapshot and may change before
/// use.
//# Complete example  Guide/Examples/stdlib_fs/main.cpp

//! ================================================================
//! [2.01.03] std::filesystem::file_size
/// Header / Library  <filesystem> · C++20 standard library
///
//! Signature / Prototype
/// uintmax_t file_size(const path& p);
/// uintmax_t file_size(const path& p, error_code& ec) noexcept;
///
//! Core Definition
/// Gets a regular file's logical size through filesystem metadata.
//! Parameters and Return Value
/// Pass a file pathname and optionally ec. Check size limits before allocating or casting.
/// Returns bytes on success. The ec overload returns uintmax_t(-1) on an error. Sparse storage can
/// consume fewer physical bytes.
//# Complete example  Guide/Examples/stdlib_fs/main.cpp

//! Directory Walk

//! ================================================================
//! [2.01.04] std::filesystem::directory_iterator
/// Header / Library  <filesystem> · C++20 standard library
///
//! Signature / Prototype
/// class directory_iterator;
/// explicit directory_iterator(const path& p);
/// directory_iterator(const path& p, error_code& ec);
///
//! Core Definition
/// Traverses immediate directory entries using an input iterator. Enumeration order depends on the
/// filesystem.
//! Parameters and Return Value
/// Pass a directory path and optionally ec. Use increment(ec) for error-code iteration.
/// A default-constructed iterator is the end marker. Entry visibility under concurrent changes is
/// unspecified.
//# Complete example  Guide/Examples/stdlib_fs/main.cpp

//! ================================================================
//! [2.01.05] std::filesystem::recursive_directory_iterator
/// Header / Library  <filesystem> · C++20 standard library
///
//! Signature / Prototype
/// class recursive_directory_iterator;
/// explicit recursive_directory_iterator(const path& p);
/// recursive_directory_iterator(const path& p, error_code& ec);
///
//! Core Definition
/// Walks nested directories. Default options avoid descending through directory symlinks.
//! Parameters and Return Value
/// Supply a root. Use explicit options and pruning when permissions, depth or symlinks matter.
/// Returns an iterator. Inspect iteration errors as well as construction errors. Following links
/// can introduce cycles.
//# Complete example  Guide/Examples/stdlib_fs/main.cpp

//! Directory Changes

//! ================================================================
//! [2.01.06] std::filesystem::create_directories
/// Header / Library  <filesystem> · C++20 standard library
///
//! Signature / Prototype
/// bool create_directories(const path& p);
/// bool create_directories(const path& p, error_code& ec);
///
//! Core Definition
/// Creates missing path components, potentially through multiple filesystem calls.
//! Parameters and Return Value
/// Pass the directory path. Treat a preexisting non-directory component as an error.
/// True indicates a directory was created. False can mean it already existed. Check ec or catch
/// filesystem_error.
//# Complete example  Guide/Examples/stdlib_fs/main.cpp

//! ================================================================
//! [2.01.07] std::filesystem::remove
/// Header / Library  <filesystem> · C++20 standard library
///
//! Signature / Prototype
/// bool remove(const path& p);
/// bool remove(const path& p, error_code& ec) noexcept;
///
//! Core Definition
/// Removes a file, link or empty directory entry. A symlink removal acts on the link.
//! Parameters and Return Value
/// Pass the entry path. Coordinate with other users when deletion races matter.
/// True means an entry was removed. Missing entries can return false without error. Inspect ec.
//# Complete example  Guide/Examples/stdlib_fs/main.cpp

//! Atomic Replacement

//! ================================================================
//! [2.01.08] std::filesystem::rename
/// Header / Library  <filesystem> · C++20 standard library
///
//! Signature / Prototype
/// void rename(const path& old_p, const path& new_p);
/// void rename(const path& old_p, const path& new_p, error_code& ec) noexcept;
///
//! Core Definition
/// Changes a namespace entry with POSIX-like rename semantics. A single-filesystem rename can
/// provide atomic name visibility.
//! Parameters and Return Value
/// Pass source and destination paths. Keep staged replacements on the destination filesystem.
/// Returns void. Failure is reported through ec or filesystem_error. Crash durability needs
/// additional steps.
//# Complete example  Guide/Examples/stdlib_fs/main.cpp

//! ================================================================
//! [2.01.09] fsync
/// Header / Library  <unistd.h>, <fcntl.h> and <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// int fsync(int fildes);
///
//! Core Definition
/// Requests synchronization of file data and relevant metadata to the storage layer. A directory
/// entry can require a separate directory sync where supported.
//! Parameters and Return Value
/// Pass a valid descriptor and account for the filesystem's guarantees. macOS can provide a
/// stronger device flush through F_FULLFSYNC where supported.
/// Returns 0 or -1 with errno. A post-rename sync error leaves the visible update potentially
/// committed.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! ================================================================
//! [2.01.10] FlushFileBuffers
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI FlushFileBuffers(HANDLE hFile);
///
//! Core Definition
/// Flushes buffered information for a handle according to its underlying object. File flushing can
/// block and is distinct from replacing the directory entry.
//! Parameters and Return Value
/// Pass an appropriate writable file handle. Call before publishing a staged file.
/// Returns nonzero on success. Capture GetLastError after failure.
//# Complete example  Guide/Examples/win_files/main.cpp

//! ================================================================
//! [2.01.11] ReplaceFileW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI ReplaceFileW(LPCWSTR replaced, LPCWSTR replacement, LPCWSTR backup, DWORD flags, LPVOID exclude, LPVOID reserved);
///
//! Core Definition
/// Replaces an existing file with another and applies the documented metadata and backup policy.
//! Parameters and Return Value
/// Use wide paths and distinct sibling files on the same volume. Pass null for the two reserved
/// pointers.
/// Returns BOOL. Reconcile the target, staged and backup paths for documented partial failure
/// cases.
//# Complete example  Guide/Examples/win_files/main.cpp

//! POSIX File Descriptors

//! ================================================================
//! [2.01.12] open
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// int open(const char* path, int oflag, ...);
///
//! Core Definition
/// Creates an open file description and returns a descriptor referencing it. Creation can apply the
/// process umask.
//! Parameters and Return Value
/// Provide flags and pass a mode when O_CREAT requires it. Set O_CLOEXEC at acquisition when
/// available.
/// Returns a nonnegative descriptor or -1 with errno. A descriptor of 0 is valid.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! ================================================================
//! [2.01.13] openat
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// int openat(int fd, const char* path, int oflag, ...);
///
//! Core Definition
/// Resolves a relative pathname against a directory descriptor. A trusted directory handle stays
/// bound to the opened object across renames.
//! Parameters and Return Value
/// Supply a directory descriptor, relative path, flags and a mode for creation. Enforce component
/// and symlink policy separately.
/// Returns a descriptor or -1 with errno. Absolute paths bypass the supplied directory descriptor.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! ================================================================
//! [2.01.14] read
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// ssize_t read(int fildes, void* buf, size_t nbyte);
///
//! Core Definition
/// Reads into caller-owned storage and advances a seekable file's shared offset. Short reads are
/// valid.
//! Parameters and Return Value
/// Provide a valid descriptor and writable buffer. Retry EINTR only as part of a controlled
/// operation.
/// Positive bytes read, 0 for EOF on ordinary files, or -1 with errno. Nonblocking descriptors can
/// report EAGAIN.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! ================================================================
//! [2.01.15] write
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// ssize_t write(int fildes, const void* buf, size_t nbyte);
///
//! Core Definition
/// Transfers bytes from the caller and advances the open description's offset as applicable. Pipes
/// can exert backpressure.
//! Parameters and Return Value
/// Pass a bounded readable range. Handle short writes and account for SIGPIPE or EPIPE on a closed
/// pipe.
/// Returns transferred bytes or -1 with errno. A positive partial result must be retained when
/// retrying.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! ================================================================
//! [2.01.16] close
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// int close(int fildes);
///
//! Core Definition
/// Releases a descriptor number. Other descriptors referencing the same open description can keep
/// it alive.
//! Parameters and Return Value
/// Pass one owned descriptor. In a threaded process, coordinate ownership and account for
/// target-specific EINTR close semantics.
/// Returns 0 or -1 with errno. On Linux a failed close generally releases the number. Blind retry
/// can close a reused descriptor.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! POSIX Positioned I/O and Metadata

//! ================================================================
//! [2.01.17] pread
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// ssize_t pread(int fildes, void* buf, size_t nbyte, off_t offset);
///
//! Core Definition
/// Reads at a specified offset without changing the shared seek position.
//! Parameters and Return Value
/// Pass a seekable descriptor, writable region, bounded byte count and valid offset.
/// Returns bytes, 0 at EOF, or -1 with errno. Handle short reads.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! ================================================================
//! [2.01.18] pwrite
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// ssize_t pwrite(int fildes, const void* buf, size_t nbyte, off_t offset);
///
//! Core Definition
/// Writes at a specified offset while leaving the shared seek position alone. Linux O_APPEND can
/// override the expected offset behavior.
//! Parameters and Return Value
/// Use a seekable writable descriptor without O_APPEND for positional writes. Validate offset
/// arithmetic.
/// Returns the written count or -1 with errno. Handle a partial transfer.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! ================================================================
//! [2.01.19] lseek
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// off_t lseek(int fildes, off_t offset, int whence);
///
//! Core Definition
/// Changes the file offset associated with the open description. Duplicated descriptors can observe
/// the same position.
//! Parameters and Return Value
/// Supply an offset and SEEK_SET, SEEK_CUR or SEEK_END as applicable. Pipes do not support seeking.
/// Returns the resulting offset or off_t(-1) with errno. Seeking beyond EOF can precede sparse
/// writes.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! ================================================================
//! [2.01.20] fstat
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · POSIX libc
///
//! Signature / Prototype
/// int fstat(int fildes, struct stat* buf);
///
//! Core Definition
/// Reads metadata from the opened object, avoiding a second path lookup.
//! Parameters and Return Value
/// Pass the open descriptor and writable stat storage. Use S_ISREG before accepting a
/// regular-file-only input.
/// Returns 0 or -1 with errno. The metadata can change after the call.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! Win32 File Handles

//! ================================================================
//! [2.01.21] CreateFileW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// HANDLE WINAPI CreateFileW(LPCWSTR name, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES security, DWORD disposition, DWORD flags, HANDLE templateFile);
///
//! Core Definition
/// Opens or creates a Windows file or other supported named object. Share flags constrain competing
/// opens.
//! Parameters and Return Value
/// Use an explicit wide path, access, sharing, creation disposition and flags. Set
/// FILE_FLAG_OVERLAPPED only with compatible I/O handling.
/// Returns a handle or INVALID_HANDLE_VALUE. Some successful create dispositions also set a
/// documented last error.
//# Complete example  Guide/Examples/win_files/main.cpp

//! ================================================================
//! [2.01.22] ReadFile
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI ReadFile(HANDLE file, LPVOID buffer, DWORD bytesToRead, LPDWORD bytesRead, LPOVERLAPPED overlapped);
///
//! Core Definition
/// Transfers data from a handle. Overlapped operations can complete after the call returns.
//! Parameters and Return Value
/// Provide a buffer of at least bytesToRead and the correct mode-specific arguments. Keep
/// overlapped storage alive to completion.
/// Returns BOOL. ERROR_IO_PENDING is a pending completion for overlapped use. Interpret EOF
/// according to handle and mode.
//# Complete example  Guide/Examples/win_files/main.cpp

//! ================================================================
//! [2.01.23] WriteFile
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI WriteFile(HANDLE file, LPCVOID buffer, DWORD bytesToWrite, LPDWORD bytesWritten, LPOVERLAPPED overlapped);
///
//! Core Definition
/// Transfers bytes to a handle. Completion and durability are separate concerns.
//! Parameters and Return Value
/// Pass bounded bytes and mode-specific count or OVERLAPPED storage. Preserve buffer ownership
/// until completion.
/// Returns BOOL. Capture completed byte count and handle pending or failure correctly.
//# Complete example  Guide/Examples/win_files/main.cpp

//! ================================================================
//! [2.01.24] CloseHandle
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI CloseHandle(HANDLE hObject);
///
//! Core Definition
/// Releases one handle to a supported kernel object. The object can live until all references are
/// released.
//! Parameters and Return Value
/// Pass the correct owned handle. Registry keys, find handles and sockets use separate release
/// APIs.
/// Returns BOOL. Closing a handle while another thread waits on it can violate the wait contract.
//# Complete example  Guide/Examples/win_files/main.cpp

//! ================================================================
//! [2.01.25] GetLastError
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// DWORD WINAPI GetLastError(void);
///
//! Core Definition
/// Reads a per-thread Win32 error value. Other APIs can overwrite it on the same thread.
//! Parameters and Return Value
/// Call immediately after a function reports a documented failure or documented last-error success
/// case.
/// Returns a DWORD. Interpret it using the call's documented error convention.
//# Complete example  Guide/Examples/win_files/main.cpp

//! Path and Crash-Durability Policy

//! ================================================================
//! [2.01.26] SymlinkRaceGuard
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · guide implementation
///
//! Signature / Prototype
/// struct SymlinkRaceGuard;
///
//! Core Definition
/// Uses a trusted root descriptor and opens a validated child component without following its final
/// symlink. It inspects the actual opened object.
//! Parameters and Return Value
/// Accept a leaf name and flags. Reject separators, dot components and embedded nulls. Intermediate
/// paths need a component-by-component policy.
/// Returns an owning descriptor or raises an OS error. A malicious writer to the trusted directory
/// can still affect names.
//# Complete example  Guide/Examples/posix_files/main.cpp

//! ================================================================
//! [2.01.27] DurableFileWriter
/// Header / Library  <fcntl.h>, <unistd.h>, <sys/stat.h> · guide implementation
///
//! Signature / Prototype
/// struct DurableFileWriter;
///
//! Core Definition
/// Stages data in a sibling file, checks writes and file sync, renames it and requests directory
/// sync.
//! Parameters and Return Value
/// Provide the trusted root and payload. A unique staging name or exclusive creation protects
/// concurrent attempts.
/// Distinguish failure before publication from a durability error after the rename. Clean up only
/// files the operation owns.
//# Complete example  Guide/Examples/posix_files/main.cpp
