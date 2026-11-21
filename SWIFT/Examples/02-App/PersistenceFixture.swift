//! SWIFT SYSTEMS REFERENCE | DISPOSABLE SQLITE AND SWIFTDATA FIXTURES
import Foundation
import SwiftData
func sqliteFixture(_ url: URL) throws {
    let db = try Database(path: url.path)
    try db.transaction { try db.insert("quotes ' Unicode \u{647}\u{644}\u{627} and NUL\0retained") }
    let first = try db.titles(); precondition(first.count == 1 && first[0].contains("\0retained"))
    do {
        try db.transaction {
            try db.insert("must roll back")
            try db.execute("INSERT INTO records(title) VALUES (NULL)")
        }
        preconditionFailure("constraint failure ignored")
    } catch StorageError.sqlite {}
    let after = try db.titles(); precondition(after == first)
}
@main struct PersistenceFixture {
    static func main() async throws {
        let directory = FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString)
        try FileManager.default.createDirectory(at: directory, withIntermediateDirectories: true)
        defer { try? FileManager.default.removeItem(at: directory) }
        try sqliteFixture(directory.appendingPathComponent("fixture.sqlite"))
        let configuration = ModelConfiguration(isStoredInMemoryOnly: true)
        let container = try ModelContainer(for: Note.self, configurations: configuration)
        let repository = NoteRepository(modelContainer: container)
        _ = try await repository.insert(title: "owned model context")
        let titles = try await repository.titles(); precondition(titles == ["owned model context"])
        print("SQLite rollback counted UTF8 and SwiftData isolation passed")
    }
}
