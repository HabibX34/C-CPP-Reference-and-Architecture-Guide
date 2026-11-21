# 4.2 Unix Sockets FIFOs Shared Memory and XPC

[Parent index](../README.md)

Choose IPC by deployment boundary and required ownership. An in-process C ABI avoids another process entirely. Unix-domain sockets offer byte streams and peer credentials without TCP routing; FIFOs provide named byte streams with asymmetric open/EOF behavior; shared memory offers direct access to bytes but needs a separate synchronization and lifetime protocol. On macOS, XPC provides a structured signed-service boundary where its deployment model fits. Native iOS uses supported services or embedded code rather than arbitrary child daemons.

A pathname socket must fit sockaddr_un.sun_path in bytes, including termination. Darwin also uses sun_len. Put endpoints in an owned protected directory, verify the path before removing it and unlink only resources this instance created. Permissions complement peer-credential validation; a path in /tmp alone does not authenticate the peer. App-group storage requires the actual matching entitlement on every participant.

FIFO open can block waiting for a peer; O_NONBLOCK changes that contract. A reader can observe EOF when all writers close. Multiple writers have atomicity guarantees only for suitably small writes and the platform's PIPE_BUF contract. An arbitrary multi-megabyte write is not one atomic message, so use framing and serialize producers. SIGPIPE is a process-wide policy issue for pipes; establish it intentionally rather than temporarily changing it around one write in a multithreaded process.

Shared mapping creation owns a namespace entry, descriptor and mapping separately. ftruncate sets extent before mmap; MAP_FAILED is not null; closing the descriptor does not unmap; unlinking the name does not revoke existing mappings. A mapped C++ std::atomic is not automatically a portable cross-process ABI. Use a documented process-shared primitive and recorded architecture/ABI assumptions, or keep the shared region immutable and exchange ownership messages through a socket.

**Verification:** Run ipc.c in a disposable directory/namespace. Check cleanup on each injected failure, FIFO peer ordering and shared-memory extent validation. The fixture tests mapping ownership only; it does not claim cross-process atomic portability.

- [4.2.1 Unix domain socket endpoints](4.2.1-Unix-domain-socket-endpoints/README.md)
- [4.2.2 Named pipes and FIFO semantics](4.2.2-Named-pipes-and-FIFO-semantics/README.md)
- [4.2.3 Shared memory mapping lifecycle](4.2.3-Shared-memory-mapping-lifecycle/README.md)
- [4.2.4 App sandbox and supported service boundaries](4.2.4-App-sandbox-and-supported-service-boundari/README.md)
