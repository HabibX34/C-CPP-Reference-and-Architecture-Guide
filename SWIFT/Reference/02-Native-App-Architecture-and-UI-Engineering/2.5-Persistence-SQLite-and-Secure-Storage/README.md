# 2.5 Persistence SQLite and Secure Storage

[Parent index](../README.md)

Persistence is an ownership and schema boundary. A SwiftData ModelContext belongs to its isolation domain; pass stable IDs or immutable snapshots across actors, not live model objects. Save explicitly where the operation's success must mean durable acceptance, and state how model validation, migrations and storage failures become domain errors.

SQLite is a state machine: open a connection, prepare a statement, bind values, step through rows, copy each result while valid, reset for reuse, then finalize. SQLITE_TRANSIENT requests an internal copy of bound bytes; SQLITE_STATIC would require the caller's storage to survive until SQLite is done with it. Column pointers become invalid on later step/reset/finalize. Use column_bytes rather than strlen for counted data, and treat SQL NULL separately from empty text.

Transactions define atomicity; a successful insert before COMMIT is not a durable transaction result. Busy timeouts bound lock contention but do not cancel an operation. WAL improves reader/writer concurrency while retaining one writer and requiring checkpoint/disk-space policy. Run migrations against copied fixtures, force failures halfway through, and verify rollback before shipping.

Keychain items use class/service/account identity and platform access policy. Add-or-update must distinguish duplicate-item status from unrelated failures. Accessibility classes determine when data can be read and whether it migrates; app-group and keychain-access-group entitlements are different settings. Data.write(.atomic) replaces a file atomically on the supported filesystem path but is not a multi-file transaction or an unconditional power-loss durability guarantee. Set protection and backup-exclusion policy according to the stored data's purpose.

**Verification:** Use a disposable SQLite path, bind quotes and Unicode, inject a failed transaction and reopen the store. Keychain tests use a unique service/account and remove only their own item after completion.

- [2.5.1 SwiftData model and context ownership](2.5.1-SwiftData-model-and-context-ownership/README.md)
- [2.5.2 SQLite connection and statement lifecycle](2.5.2-SQLite-connection-and-statement-lifecycle/README.md)
- [2.5.3 Transactions schema and contention](2.5.3-Transactions-schema-and-contention/README.md)
- [2.5.4 Keychain ownership and access control](2.5.4-Keychain-ownership-and-access-control/README.md)
- [2.5.5 Files and persistent data protection](2.5.5-Files-and-persistent-data-protection/README.md)
