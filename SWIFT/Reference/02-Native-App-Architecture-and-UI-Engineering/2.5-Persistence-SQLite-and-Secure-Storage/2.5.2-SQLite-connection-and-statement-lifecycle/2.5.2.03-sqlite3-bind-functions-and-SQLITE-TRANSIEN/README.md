# 2.5.2.03 sqlite3_bind functions and SQLITE_TRANSIENT

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int sqlite3_bind_text(sqlite3_stmt*, int, const char*, int, void(*)(void*))
```

**Core definition:** Binding separates data from SQL text; SQLITE_TRANSIENT requests a copy before the bind returns.

**Parameters return values and failures:** Parameter indices are one-based. Count UTF-8 bytes and validate Int32 conversion; embedded NUL requires an explicit count.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

