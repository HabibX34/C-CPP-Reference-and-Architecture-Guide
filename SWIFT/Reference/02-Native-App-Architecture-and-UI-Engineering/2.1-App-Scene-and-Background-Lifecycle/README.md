# 2.1 App Scene and Background Lifecycle

[Parent index](../README.md)

An Apple app is a process hosting scene lifetimes, not one global window. Construct durable dependencies at the composition root, keep per-window navigation and restoration state with the scene, and make subscriptions follow the component that owns them. A scene becoming inactive is different from the process terminating. Persist recoverable state incrementally rather than depending on a final shutdown callback.

SwiftUI task modifiers follow view identity. A task may be cancelled when identity changes or the view leaves the hierarchy; cancellation must reach the transport or worker and stale work must not commit after a newer request. ScenePhase is an observed lifecycle signal, not an ordered transaction across all windows. Reconnect work should be idempotent and guarded by generation tokens.

On iOS, register background handlers during launch, schedule only supported task kinds, and complete each delivered task once. A background grant is not a daemon lease. Expiration must cancel work and still resolve completion. Use file-based background URLSession transfers when that framework's lifecycle is appropriate. A short beginBackgroundTask grant merely finishes existing foreground work; it does not establish periodic execution.

On macOS, distribute signed helpers with explicit app ownership and use SMAppService for supported login-item/service registration. Trace launch phases with Logger and signposts: dependency construction, storage migration, first interactive frame and backend readiness should have separate measurements. Keep credentials and raw payloads out of logs.

**Verification:** Build the supplied Xcode project on both Apple targets. Open two windows on macOS, change focus, close one window during a load and verify that cancellation does not affect the other window's navigation.

- [2.1.1 Launch construction and dependency ownership](2.1.1-Launch-construction-and-dependency-ownersh/README.md)
- [2.1.2 Scene transitions and restoration](2.1.2-Scene-transitions-and-restoration/README.md)
- [2.1.3 Background work and suspension](2.1.3-Background-work-and-suspension/README.md)
- [2.1.4 Desktop helpers and launch observability](2.1.4-Desktop-helpers-and-launch-observability/README.md)
