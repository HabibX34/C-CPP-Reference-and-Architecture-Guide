# 4.1 Local C and C++ Microserver Design

[Parent index](../README.md)

A local listener still has an attack surface: every local process able to reach its socket can attempt requests. Bind explicitly to 127.0.0.1, let the kernel choose an ephemeral port, generate a per-launch capability with the operating system's cryptographic random API and deliver port plus capability through the parent's private readiness pipe. Do not put the capability in a globally readable file, command-line argument or URL. Validate Host and Origin policy as well as bearer authorization.

The complete C++20 server has a single owner for each descriptor, a bounded connection table, nonblocking sockets, close-on-exec flags, per-connection input/output limits and readiness dispatch through epoll on Linux or kqueue on Darwin. Readiness is permission to attempt I/O, not a count of complete messages. recv can return fewer bytes, zero for EOF, EINTR or EAGAIN. send can accept only a prefix; retain the unsent suffix and request writable interest only while output remains.

HTTP parsing rejects ambiguous framing. This service deliberately accepts GET requests with no request body, rejects Transfer-Encoding and nonzero Content-Length, rejects duplicate headers, and closes ordinary HTTP connections after one response. Its WebSocket route implements masking checks, canonical extended lengths, fragmented text/binary messages, interleaved controls, UTF-8 validation and close rules. The SHA-1 operation exists solely because RFC 6455 mandates it for Sec-WebSocket-Accept; capability authentication uses OS randomness, not SHA-1.

The event loop must remain bounded under slow clients. Apply absolute header deadlines, idle timeouts, fair per-iteration read budgets and maximum pending output. Retirement stops admission and drains already queued output for a bounded grace interval before closing remaining descriptors. A single-threaded loop simplifies connection-state ownership but does not remove parsing, resource-exhaustion or lifecycle bugs.

**Verification:** Build server.cpp with warnings enabled. The supplied Python harness validates unauthorized/authorized HTTP, duplicate headers, RFC handshake bytes, masking, ping/pong, fragmented UTF-8 and binary echo, close behavior and bounded malformed input.

- [4.1.1 Socket construction and loopback binding](4.1.1-Socket-construction-and-loopback-binding/README.md)
- [4.1.2 Kernel readiness and bounded connection state](4.1.2-Kernel-readiness-and-bounded-connection-st/README.md)
- [4.1.3 HTTP parsing and WebSocket upgrade](4.1.3-HTTP-parsing-and-WebSocket-upgrade/README.md)
- [4.1.4 Discovery authorization and Swift access](4.1.4-Discovery-authorization-and-Swift-access/README.md)
