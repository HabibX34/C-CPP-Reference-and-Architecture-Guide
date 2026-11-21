//! SWIFT SYSTEMS REFERENCE | VERSIONED CODABLE AND SEMANTIC LIMITS
import Foundation

enum SchemaError: Error { case tooLarge, version, fields }
struct Sample: Codable, Equatable, Sendable {
    let id: String
    let value: Double
    enum CodingKeys: String, CodingKey { case id = "sample_id", value }
}
struct Envelope: Codable, Sendable { let version: Int; let samples: [Sample] }
func decodeSamples(_ data: Data) throws -> [Sample] {
    guard data.count <= 1_048_576 else { throw SchemaError.tooLarge }
    let envelope = try JSONDecoder().decode(Envelope.self, from: data)
    guard envelope.version == 1 else { throw SchemaError.version }
    guard envelope.samples.count <= 1024,
          envelope.samples.allSatisfy({ !$0.id.isEmpty && $0.id.utf8.count <= 64 && $0.value.isFinite })
    else { throw SchemaError.fields }
    return envelope.samples
}
@main struct SerializationDemo {
    static func main() throws {
        let input = Envelope(version: 1, samples: [Sample(id: "18446744073709551615", value: 1.5)])
        let encoder = JSONEncoder(); encoder.outputFormatting = [.sortedKeys]
        let data = try encoder.encode(input)
        let decoded = try decodeSamples(data)
        precondition(decoded == input.samples)
        do {
            _ = try decodeSamples(Data("{\"version\":2,\"samples\":[]}".utf8))
            preconditionFailure("unknown version accepted")
        } catch SchemaError.version {}
        print("schema version and counted fields passed")
    }
}
