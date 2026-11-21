# 2.5.4.01 SecItemAdd and SecItemCopyMatching

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
OSStatus SecItemAdd(CFDictionaryRef, CFTypeRef*); OSStatus SecItemCopyMatching(CFDictionaryRef, CFTypeRef*)
```

**Core definition:** Keychain matching uses an item-class-specific query; copied results transfer owned CF values through the importer.

**Parameters return values and failures:** Handle duplicate and not-found explicitly. Request one result and the exact return-data shape expected.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

