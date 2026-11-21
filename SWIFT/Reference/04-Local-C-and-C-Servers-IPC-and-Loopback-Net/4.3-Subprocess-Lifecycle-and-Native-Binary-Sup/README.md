# 4.3 Subprocess Lifecycle and Native Binary Supervision

[Parent index](../README.md)

The macOS host owns a child process as a lease: executable identity, arguments, environment, working directory, readiness, output readers and cancellation all belong to one supervisor. Spawn the executable directly with an argument vector. Shell invocation adds quoting and injection semantics and is unnecessary for a native helper. Resolve an embedded signed helper from the app bundle and record its expected relative path and architecture.

Configure pipes and install the termination observer before launch. The child can exit immediately, so a completion gate must store an early terminal status until the async waiter is installed. Launch can fail before any process exists; that path must close every pipe endpoint and must not await an exit callback that will never arrive. Avoid a synchronous waitUntilExit on an executor or UI thread.

Cancellation before launch marks a pending stop; cancellation after launch requests termination and starts a bounded escalation path. Keep the process identity and lifetime owned while deciding whether escalation is still necessary, so a stale PID is not signalled after the child has been reaped. The sample supervises one child, not an arbitrary descendant process tree; process-group policy is a separate native launcher responsibility.

Readiness is distinct from successful spawn. Require an authenticated handshake and a startup deadline before publishing a backend as usable. A child that starts and repeatedly crashes needs capped exponential restart and a circuit-breaker state, not an infinite launch loop. On iOS embed the C/C++ engine behind the FFI layer or connect to an independently managed remote service. Packaging another executable does not grant an iOS app permission to spawn it.

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

- [4.3.1 Foundation process construction](4.3.1-Foundation-process-construction/README.md)
- [4.3.2 Termination supervision and cancellation](4.3.2-Termination-supervision-and-cancellation/README.md)
- [4.3.3 Readiness and application ownership](4.3.3-Readiness-and-application-ownership/README.md)
- [4.3.4 Alternative process APIs and verification](4.3.4-Alternative-process-APIs-and-verification/README.md)
