# 1.2 ARC Internals and Object Lifetimes

[Parent index](../README.md)

ARC inserts ownership operations where Swift reference lifetimes require them. A copy of a strong reference extends ownership; releasing the final strong owner starts destruction. Optimizations can remove or move retains and releases, so lexical source order is not an instruction trace. Use withExtendedLifetime around the actual dependent operation when a lifetime must be extended. deinit is synchronous and must not become an implicit place to await network shutdown.

A strong cycle makes every local reference count look valid while the graph is unreachable. Break the ownership graph intentionally: the parent owns the child, and the child observes the parent weakly; subscriptions have explicit cancellation. A weak access produces an optional strong value for use if the object is still alive. A safe unowned access requires a proof that the owner outlives every access and traps if that proof is wrong. unowned(unsafe) removes that runtime check and can dereference freed storage.

Runtime object headers, metadata and inline count fields are implementation details, not an application ABI. Study the tagged swift-6.0-RELEASE runtime sources listed in the source register, alongside optimized SIL and generated assembly. Side tables support operations such as weak references when needed; do not hard-code bit positions or assume the exact same header for Objective-C objects, native objects, immortal objects and every deployment runtime.

At a C callback boundary the raw pointer carries no Swift ownership information. passRetained transfers one +1 ownership claim; release or takeRetainedValue must balance it exactly once after native code is quiescent. passUnretained is a borrow: the owning Swift object must outlive all native callbacks. Stop and join the native worker before releasing its context. Swift ARC cannot infer that native code is still using an opaque address.

**Verification:** Run ARC.swift. The weak parent becomes nil after destruction; the callback balances one retained transfer. Inspect the memory graph for a deliberately introduced cycle in a separate disposable build, then restore the weak edge.

- [1.2.1 Strong ownership and destruction](1.2.1-Strong-ownership-and-destruction/README.md)
- [1.2.2 Weak and unowned references](1.2.2-Weak-and-unowned-references/README.md)
- [1.2.3 Runtime representation and diagnostics](1.2.3-Runtime-representation-and-diagnostics/README.md)
- [1.2.4 Unmanaged and Core Foundation ownership](1.2.4-Unmanaged-and-Core-Foundation-ownership/README.md)
