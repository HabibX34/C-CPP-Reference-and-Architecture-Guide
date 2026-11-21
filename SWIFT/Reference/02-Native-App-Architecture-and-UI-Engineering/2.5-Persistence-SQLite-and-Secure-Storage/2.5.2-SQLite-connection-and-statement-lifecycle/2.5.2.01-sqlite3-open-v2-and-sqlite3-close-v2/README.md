# 2.5.2.01 sqlite3_open_v2 and sqlite3_close_v2

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int sqlite3_open_v2(const char*, sqlite3**, int, const char*); int sqlite3_close_v2(sqlite3*)
```

**Core definition:** Opening can return a handle even on failure; close_v2 releases it after dependent statements are finalized.

**Parameters return values and failures:** Check status and close failed-open handles. Serializing Swift ownership is still needed even with SQLite's mutex configuration.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

