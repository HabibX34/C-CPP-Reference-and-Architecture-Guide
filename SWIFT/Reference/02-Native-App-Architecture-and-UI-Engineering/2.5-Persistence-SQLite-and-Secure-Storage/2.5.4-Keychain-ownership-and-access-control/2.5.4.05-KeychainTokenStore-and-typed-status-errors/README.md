# 2.5.4.05 KeychainTokenStore and typed status errors [design]

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func save(_ token: Data) throws; func load() throws -> Data?; func remove() throws
```

**Core definition:** KeychainTokenStore uses a narrow item identity and maps OSStatus into a typed error rather than logging token contents.

**Parameters return values and failures:** Duplicate add triggers update; not-found read returns nil; all other statuses remain failures.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

