# 2.5.1.04 @Query FetchDescriptor and Predicate

[Parent index](../README.md)

**Module / library:** SwiftData, SQLite3 (-lsqlite3), Security, Foundation

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
@Query var notes: [Note]; FetchDescriptor<Note>()
```

**Core definition:** Declarative queries and descriptors select models using the persistence layer's supported predicates and sort rules.

**Parameters return values and failures:** Bound large result sets and avoid pulling every row into UI state. Predicate support is not arbitrary Swift execution in SQL.

**Complete implementation files**

- [02-App/Persistence.swift](../../../../../Examples/02-App/Persistence.swift)
- [02-App/PersistenceFixture.swift](../../../../../Examples/02-App/PersistenceFixture.swift)

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S12](../../../../../Sources.md#s12) [S37](../../../../../Sources.md#s37) [S38](../../../../../Sources.md#s38)

