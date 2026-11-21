//! SWIFT SYSTEMS REFERENCE | SQLITE AND KEYCHAIN OWNERSHIP
import Foundation
import SQLite3
import Security
import SwiftData

enum StorageError: Error { case sqlite(Int32, String), keychain(OSStatus), missing, oversized }
final class Database {
    private var db: OpaquePointer?
    init(path: String) throws {
        let status = sqlite3_open_v2(path, &db,
            SQLITE_OPEN_CREATE | SQLITE_OPEN_READWRITE | SQLITE_OPEN_FULLMUTEX, nil)
        guard status == SQLITE_OK else {
            let message = db.map { String(cString: sqlite3_errmsg($0)) } ?? "open failed"
            if let db { sqlite3_close_v2(db) }; db = nil
            throw StorageError.sqlite(status, message)
        }
        sqlite3_busy_timeout(db, 1_000)
        do { try execute("CREATE TABLE IF NOT EXISTS records(id INTEGER PRIMARY KEY, title TEXT NOT NULL)") }
        catch { if let db { sqlite3_close_v2(db) }; db = nil; throw error }
    }
    deinit { if let db { sqlite3_close_v2(db) } }
    private func check(_ status: Int32) throws {
        guard status == SQLITE_OK else {
            throw StorageError.sqlite(status, String(cString: sqlite3_errmsg(db)))
        }
    }
    func execute(_ sql: String) throws { try check(sqlite3_exec(db, sql, nil, nil, nil)) }
    func insert(_ title: String) throws {
        guard title.utf8.count <= 1_048_576 else { throw StorageError.oversized }
        var statement: OpaquePointer?
        try check(sqlite3_prepare_v3(db, "INSERT INTO records(title) VALUES (?)", -1, 0, &statement, nil))
        defer { sqlite3_finalize(statement) }
        let transient = unsafeBitCast(-1, to: sqlite3_destructor_type.self)
        try title.withCString { try check(sqlite3_bind_text(statement, 1, $0, Int32(title.utf8.count), transient)) }
        let status = sqlite3_step(statement)
        guard status == SQLITE_DONE else {
            throw StorageError.sqlite(status, String(cString: sqlite3_errmsg(db)))
        }
    }
    func titles() throws -> [String] {
        var statement: OpaquePointer?
        try check(sqlite3_prepare_v3(db, "SELECT title FROM records ORDER BY id", -1, 0, &statement, nil))
        defer { sqlite3_finalize(statement) }
        var output: [String] = []
        while true {
            let status = sqlite3_step(statement)
            if status == SQLITE_DONE { return output }
            guard status == SQLITE_ROW else {
                throw StorageError.sqlite(status, String(cString: sqlite3_errmsg(db)))
            }
            let count = Int(sqlite3_column_bytes(statement, 0))
            guard let bytes = sqlite3_column_text(statement, 0) else { throw StorageError.missing }
            output.append(String(decoding: UnsafeBufferPointer(start: bytes, count: count), as: UTF8.self))
        }
    }
    func transaction(_ body: () throws -> Void) throws {
        try execute("BEGIN IMMEDIATE")
        do { try body(); try execute("COMMIT") }
        catch { try? execute("ROLLBACK"); throw error }
    }
}

struct KeychainTokenStore {
    let service: String; let account: String
    private var query: [String: Any] {
        [kSecClass as String: kSecClassGenericPassword,
         kSecAttrService as String: service, kSecAttrAccount as String: account]
    }
    func save(_ token: Data) throws {
        var attributes = query
        attributes[kSecValueData as String] = token
        attributes[kSecAttrAccessible as String] = kSecAttrAccessibleWhenUnlockedThisDeviceOnly
        let status = SecItemAdd(attributes as CFDictionary, nil)
        if status == errSecDuplicateItem {
            let update = [kSecValueData as String: token] as CFDictionary
            let result = SecItemUpdate(query as CFDictionary, update)
            guard result == errSecSuccess else { throw StorageError.keychain(result) }
        } else if status != errSecSuccess { throw StorageError.keychain(status) }
    }
    func load() throws -> Data? {
        var q = query; q[kSecReturnData as String] = true
        q[kSecMatchLimit as String] = kSecMatchLimitOne
        var output: CFTypeRef?
        let status = SecItemCopyMatching(q as CFDictionary, &output)
        if status == errSecItemNotFound { return nil }
        guard status == errSecSuccess else { throw StorageError.keychain(status) }
        guard let data = output as? Data else { throw StorageError.missing }
        return data
    }
    func remove() throws {
        let status = SecItemDelete(query as CFDictionary)
        guard status == errSecSuccess || status == errSecItemNotFound
        else { throw StorageError.keychain(status) }
    }
}

@Model final class Note {
    @Attribute(.unique) var id: UUID
    var title: String
    init(id: UUID = UUID(), title: String) { self.id = id; self.title = title }
}
@ModelActor actor NoteRepository {
    func insert(title: String) throws -> UUID {
        let note = Note(title: title); modelContext.insert(note)
        try modelContext.save(); return note.id
    }
    func titles() throws -> [String] {
        try modelContext.fetch(FetchDescriptor<Note>()).map(\.title)
    }
}
