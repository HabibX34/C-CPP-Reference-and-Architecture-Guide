# 2.5.3.03 WAL journaling checkpointing and durability

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
PRAGMA journal_mode=WAL; PRAGMA wal_checkpoint(PASSIVE)
```

**Core definition:** WAL separates append-only committed frames from checkpointing into the database file, enabling concurrent readers with one writer.

**Parameters return values and failures:** Choose synchronous/durability policy, manage WAL growth, and test crashes; WAL is not unlimited writer parallelism.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

