# 5.3 Native Callbacks Worker Threads and Swift Async Bridges

[Parent index](../README.md)

A C function pointer cannot capture Swift lexical state. Pass a noncapturing trampoline and a void* context; the context contains an explicit retained Swift box whose lifetime is independent of the calling stack. The native worker borrows that context until guide_worker_destroy returns after join. It never invokes foreign code under its internal mutex and refuses destruction from its own callback thread.

Registration is a race, not one indivisible line. A worker may callback before start returns, a task may cancel before a handle is installed, and a terminal callback may race cancellation. WorkerLease records cancellation and registration separately. Cleanup is scheduled only after registration has resolved, including a failed start. The blocking queue requests stop, joins the native thread and releases exactly one retained context. close() async awaits that cleanup, providing deterministic teardown beyond merely calling AsyncStream.finish.

Only owned Sendable payloads cross from the callback thread into Swift async consumers. AsyncThrowingStream's bounded-oldest buffer reports overflow; this lossless sequence turns a dropped value into an error and closes the native lease. A telemetry design may choose newest-state coalescing, but it must say so explicitly. UI state updates occur through a MainActor sink, never directly inside the C callback.

Exactly-once continuations require the same terminal gate discipline as streaming cleanup. Store an early result until registration, arbitrate cancellation and completion under a lock, and resume after unlocking. Test immediate completion, cancellation before/after installation, duplicate completion and callback quiescence. @unchecked Sendable documents the synchronized pointer wrapper, not the raw pointer's inherent transfer safety.

**Verification:** The C++ harness starts zero-count and active workers, cancels and joins them, then proves callback counts stop changing after destroy. The Swift demo closes the subscription explicitly on success and failure before releasing its engine.

- [5.3.1 C callbacks and context ownership](5.3.1-C-callbacks-and-context-ownership/README.md)
- [5.3.2 Exactly once continuation completion](5.3.2-Exactly-once-continuation-completion/README.md)
- [5.3.3 Streaming callbacks and actor hops](5.3.3-Streaming-callbacks-and-actor-hops/README.md)
- [5.3.4 Teardown ordering and verification](5.3.4-Teardown-ordering-and-verification/README.md)
