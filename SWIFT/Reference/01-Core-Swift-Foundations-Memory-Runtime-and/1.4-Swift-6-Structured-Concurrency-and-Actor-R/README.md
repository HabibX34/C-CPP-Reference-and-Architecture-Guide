# 1.4 Swift 6 Structured Concurrency and Actor Runtime

[Parent index](../README.md)

An async function is transformed into resumable work with continuation state for values live across suspension. Suspension returns execution capacity to the executor; it does not block a dedicated thread until the callee completes. A task may resume on another thread. Actor isolation describes serialized access to actor state, not permanent thread affinity, and an actor is not a mutex held for an entire async method.

An await is a reentrancy boundary. Read a generation or version, perform external work, then revalidate before committing. Two well-isolated operations can still violate an application invariant when an intervening actor call changes state. Model reservations, cancellation and idempotency explicitly. MainActor confines UI state; it is not a place to run compression, synchronous socket I/O or a blocking wait for a child process.

Structured child tasks cannot outlive their enclosing scope. Failure or cancellation still requires children to finish cooperatively before the scope returns. Bounded admission limits task allocation as well as external resource use: seed a fixed number of children and admit one replacement for each completion. Task.detached creates an unstructured task without the caller's actor context or task-local inheritance; whoever creates it must own cancellation and observation of its result.

Sendable describes values safe to transfer between isolation domains. @unchecked Sendable is an audited assertion, not a lock. Protect every field participating in a shared invariant, including cancellation and teardown flags. Continuations must resume exactly once on every terminal path. A lock-protected completion gate handles completion-before-installation and duplicate callbacks, and always resumes outside its lock. AsyncStream buffering is bounded storage policy rather than producer backpressure; inspect yield results or use an explicit demand channel.

**Verification:** Run Concurrency.swift in Swift 6 language mode. Verify stable input order despite child completion order, immediate completion before continuation registration, duplicate completion suppression and a newest-two stream. Run TSan separately from ASan.

- [1.4.1 Tasks suspension and cancellation](1.4.1-Tasks-suspension-and-cancellation/README.md)
- [1.4.2 Structured child task lifetimes](1.4.2-Structured-child-task-lifetimes/README.md)
- [1.4.3 Actors executors and reentrancy](1.4.3-Actors-executors-and-reentrancy/README.md)
- [1.4.4 Sendability and compiler configuration](1.4.4-Sendability-and-compiler-configuration/README.md)
- [1.4.5 Continuations and asynchronous sequences](1.4.5-Continuations-and-asynchronous-sequences/README.md)
- [1.4.6 Runtime limits and verification](1.4.6-Runtime-limits-and-verification/README.md)
