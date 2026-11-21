# 2.5.5.01 FileManager container URLs and app groups

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask)
```

**Core definition:** Container lookup selects a location appropriate for the app sandbox; app-group URLs require matching entitlement.

**Parameters return values and failures:** Create parent directories with checked errors. Never construct cross-app container paths from guessed filesystem locations.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

