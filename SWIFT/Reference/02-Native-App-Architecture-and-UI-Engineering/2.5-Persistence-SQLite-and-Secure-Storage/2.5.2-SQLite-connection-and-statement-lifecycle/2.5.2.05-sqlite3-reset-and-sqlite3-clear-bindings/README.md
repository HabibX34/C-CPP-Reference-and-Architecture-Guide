# 2.5.2.05 sqlite3_reset and sqlite3_clear_bindings

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int sqlite3_reset(sqlite3_stmt*); int sqlite3_clear_bindings(sqlite3_stmt*)
```

**Core definition:** Reset restarts a prepared statement without clearing its bound parameters; clear_bindings removes them.

**Parameters return values and failures:** Check reset status and explicitly rebind all intended inputs. Stale bindings can silently reuse a prior request's values.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

