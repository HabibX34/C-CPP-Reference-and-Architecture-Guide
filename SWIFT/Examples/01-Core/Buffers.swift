//! SWIFT SYSTEMS REFERENCE | INITIALIZATION STATES AND UNALIGNED WIRE BYTES
import Foundation
#if canImport(Darwin)
import Darwin
#else
import Glibc
#endif

enum DecodeFailure: Error { case truncated, oversized, invalidUTF8 }
struct ByteCursor {
    private let data: Data
    private(set) var offset = 0
    init(_ data: Data) { self.data = data }
    mutating func take(_ count: Int) throws -> Data {
        guard count >= 0, offset <= data.count, count <= data.count - offset
        else { throw DecodeFailure.truncated }
        let start = data.startIndex + offset
        defer { offset += count }
        return Data(data[start..<(start + count)])
    }
    mutating func u32() throws -> UInt32 {
        let bytes = try take(4)
        return bytes.reduce(UInt32(0)) { ($0 << 8) | UInt32($1) }
    }
    mutating func string(maximum: Int) throws -> String {
        let count = try u32()
        guard maximum >= 0, UInt64(count) <= UInt64(maximum)
        else { throw DecodeFailure.oversized }
        guard let value = String(data: try take(Int(count)), encoding: .utf8)
        else { throw DecodeFailure.invalidUTF8 }
        return value
    }
}
@main struct BufferDemo {
    static func main() throws {
        let pointer = UnsafeMutablePointer<String>.allocate(capacity: 2)
        pointer.initialize(repeating: "owned", count: 2)
        defer { pointer.deinitialize(count: 2); pointer.deallocate() }
        precondition(UnsafeBufferPointer(start: pointer, count: 2).count == 2)
        var bytes = Data([0, 0, 0, 2, 0x4F, 0x4B])
        let word = bytes.withUnsafeBytes { raw in
            UInt32(bigEndian: raw.loadUnaligned(as: UInt32.self))
        }
        precondition(word == 2)
        bytes.withUnsafeMutableBytes { (raw: UnsafeMutableRawBufferPointer) in
            raw[5] = 0x4B // A mutation borrow ends before any later suspension.
        }
        var cursor = ByteCursor(bytes)
        let decoded = try cursor.string(maximum: 32)
        precondition(decoded == "OK")
        withUnsafeTemporaryAllocation(of: UInt8.self, capacity: 16) { scratch in
            scratch.initialize(repeating: 0)
            precondition(scratch.count == 16)
        }
        "payload".withCString { precondition(strlen($0) == 7) }
        print("buffer contracts passed")
    }
}
