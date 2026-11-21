# 2.5.2.04 sqlite3_step and sqlite3_column functions

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
int sqlite3_step(sqlite3_stmt*); const unsigned char *sqlite3_column_text(sqlite3_stmt*, int)
```

**Core definition:** step yields ROW, DONE or failure; column data is borrowed from statement storage.

**Parameters return values and failures:** Copy bytes before the next step/reset/finalize. Column indices are zero-based; distinguish NULL from empty values.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

