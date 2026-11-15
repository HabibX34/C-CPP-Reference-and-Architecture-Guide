//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! System Programming and OS Internals
//! ============================================================================
/// Architecture notes and reading order
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Resource Ownership and Durability
/// Separate pathname resolution, opening and ownership. A pathname can change between validation
/// and opening. Use a directory descriptor with component-wise openat and fstat where a POSIX
/// boundary must constrain traversal. On Windows, define reparse-point handling and sharing mode at
/// CreateFileW. A file handle, socket, mapping view, registry key and loader reference each have
/// their own release operation.
///
/// Publish a replacement by staging in the destination directory, checking all writes, flushing the
/// staged file and atomically replacing the name where supported. On Linux, a successful file sync
/// does not persist the directory entry by itself. On macOS, distinguish normal fsync from a
/// stronger F_FULLFSYNC request on supporting storage. On Windows, distinguish FlushFileBuffers
/// from ReplaceFileW and account for its documented partial outcomes. Record whether publication
/// happened before a later durability error so retries cannot silently replay a completed
/// operation.
///

//! Process and IPC Boundaries
/// Use structured arguments, distinct process and stream results, and an explicit policy for
/// environment inheritance. On POSIX, only async-signal-safe calls belong between fork and exec in
/// a multithreaded child. A spawn error is returned directly by posix_spawn. A successful spawn
/// creates a child that must be reaped. A Windows process handle and thread handle need separate
/// ownership, and a Job can supervise descendants.
///
/// TCP and Unix stream sockets provide bytes. Encode length, type and request correlation with a
/// maximum frame size before allocating. Treat readiness as permission to attempt I/O.
/// Completion-based APIs report a finished operation and require operation storage to stay alive
/// through dequeue, even after cancellation. With shared memory, put synchronization, schema
/// version and process-crash recovery in the protocol.
///

//! Library Packaging
/// Keep library search roots trusted. Use an explicit Win32 path and controlled dependency flags.
/// On ELF audit DT_RUNPATH and on Mach-O audit install names and @rpath. Version the exported C
/// table and document ownership of each returned pointer. Unload only after calls, callbacks,
/// objects and borrowed data are quiescent.
///
/// Microsoft CreateProcessW and handle rules
/// https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-createprocessw
/// Microsoft ReplaceFileW failure states
/// https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-replacefilew
/// Linux man-pages posix_spawn
/// https://man7.org/linux/man-pages/man3/posix_spawn.3.html
/// Linux man-pages epoll
/// https://man7.org/linux/man-pages/man7/epoll.7.html
/// Apple kqueue and kevent
/// https://developer.apple.com/library/archive/documentation/System/Conceptual/ManPages_iPhoneOS/man2/kqueue.2.html
