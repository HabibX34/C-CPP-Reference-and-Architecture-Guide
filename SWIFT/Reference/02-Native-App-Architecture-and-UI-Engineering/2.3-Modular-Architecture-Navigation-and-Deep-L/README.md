# 2.3 Modular Architecture Navigation and Deep Links

[Parent index](../README.md)

Separate domain values from transport DTOs, persistence objects and View types. Domain interfaces should describe operations and domain failures without leaking URLSession, SQLite statement handles or a ModelContext. The composition root chooses implementations. A view model owns presentation state and cancellable effects; a navigation coordinator owns routes for one scene.

Use an enum for routes and stable model IDs for destinations. NavigationPath is useful for heterogeneous stacks but serialized restoration remains a versioned schema. Keep secrets, live object pointers and transient credentials out of routes. Sheet identity should refer to the item being presented, not a boolean that loses the associated item during asynchronous updates.

A deep link is hostile input. Parse URL components, enforce scheme/host/path allowlists, reject unexpected credentials and ambiguous duplicate parameters, validate IDs and enforce authorization again in the destination's use case. A universal-link association proves domain association, not permission to open every record. Authentication can defer a validated route, but the resumed action must still check the current user and resource scope.

Restore through a schema version and migration layer; drop obsolete routes safely when the referenced model no longer exists. Module tests should ensure the domain does not import UI or infrastructure modules. Preview fixtures should construct deterministic state without touching a production keychain, service endpoint or persistent store.

**Verification:** Feed malformed hosts, invalid UUIDs, percent-encoded separators, duplicate parameters and unauthorized record IDs to the route parser. Round-trip a versioned route fixture and verify safe fallback for an unknown version.

- [2.3.1 Package and dependency boundaries](2.3.1-Package-and-dependency-boundaries/README.md)
- [2.3.2 Typed navigation and presentation](2.3.2-Typed-navigation-and-presentation/README.md)
- [2.3.3 External routes and authentication redirects](2.3.3-External-routes-and-authentication-redirec/README.md)
- [2.3.4 Restoration and architectural tests](2.3.4-Restoration-and-architectural-tests/README.md)
