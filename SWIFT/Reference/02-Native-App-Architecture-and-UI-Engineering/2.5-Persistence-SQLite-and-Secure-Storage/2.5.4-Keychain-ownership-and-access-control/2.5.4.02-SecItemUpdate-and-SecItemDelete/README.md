# 2.5.4.02 SecItemUpdate and SecItemDelete

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
OSStatus SecItemUpdate(CFDictionaryRef, CFDictionaryRef); OSStatus SecItemDelete(CFDictionaryRef)
```

**Core definition:** Update changes matching items and delete removes matching records; broad queries can affect more than one item.

**Parameters return values and failures:** Scope by class/service/account and intended access group. Treat not-found deletion as idempotent only where the domain contract permits it.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

