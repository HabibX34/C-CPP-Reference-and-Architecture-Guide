# 2.2 Declarative UI State and Observation

[Parent index](../README.md)

A View value is a short-lived description. Stable identity determines which state storage survives recomputation. Observation records properties read while evaluating body and invalidates dependent readers when those properties change; it does not grant actor isolation. Keep mutable UI models MainActor-isolated and pass immutable Sendable snapshots from background computation.

State owns a model for the view identity; Bindable exposes writable projections into an observable model; Environment supplies dependencies without making their lifetime global. An environment lookup must have a corresponding ancestor injection. Avoid reconstructing models inside body or binding a row to an unstable array position while the collection is changing.

Represent loading as explicit states and use a monotonically changing request generation to reject stale completions after await. Cancellation is a terminal control signal, not a generic error banner. Keep transport effects outside pure state reduction so tests can exercise transitions without waiting on real networking. ObservationIgnored excludes bookkeeping from dependency tracking but does not make it thread-safe.

Animations associate changes with transactions. Do not store transient renderer resources in body-local values or use EquatableView to conceal inconsistent state. Measure invalidation counts and frame hitches with realistic collection identities. The compatibility ObservableObject path uses publisher-driven invalidation and has different dependency granularity; it should not be interleaved accidentally with multiple owners of the same model.

**Verification:** Exercise load, cancellation, stale completion and failed load transitions. Change one observable field and count affected views with Instruments rather than asserting that every mutation redraws the whole hierarchy.

- [2.2.1 Observable model ownership](2.2.1-Observable-model-ownership/README.md)
- [2.2.2 Identity invalidation and transactions](2.2.2-Identity-invalidation-and-transactions/README.md)
- [2.2.3 Actor isolated app state](2.2.3-Actor-isolated-app-state/README.md)
- [2.2.4 Compatibility and state testing](2.2.4-Compatibility-and-state-testing/README.md)
