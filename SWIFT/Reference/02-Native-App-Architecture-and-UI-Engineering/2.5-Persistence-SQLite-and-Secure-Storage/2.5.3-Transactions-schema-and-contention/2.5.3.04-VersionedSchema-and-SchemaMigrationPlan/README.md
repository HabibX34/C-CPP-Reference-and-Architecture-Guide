# 2.5.3.04 VersionedSchema and SchemaMigrationPlan

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
VersionedSchema; SchemaMigrationPlan
```

**Core definition:** Versioned schemas and migration stages describe evolution between persistent model generations.

**Parameters return values and failures:** Test from every supported prior version, including failed migrations and low-space conditions. Keep a recovery/backup policy.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

