//! ============================================================================
//! SWIFT SYSTEMS REFERENCE | VALUE STORAGE AND COPY ON WRITE
//! Build: swiftc -swift-version 6 -parse-as-library Memory.swift -o memory
//! ============================================================================
import Foundation

/// A fixed logical record. Its native layout is intentionally not a wire format.
struct Record: Equatable, Sendable { var tag: UInt8; var count: UInt64 }

/// All mutable storage is private; no mutable alias escapes a uniqueness test.
struct CowBytes {
    private final class Storage {
        var bytes: [UInt8]
        init(_ bytes: [UInt8]) { self.bytes = bytes }
    }
    private var storage: Storage
    init(_ bytes: [UInt8]) { storage = Storage(bytes) }
    var bytes: [UInt8] { storage.bytes }
    mutating func append(_ byte: UInt8) {
        //# Uniqueness is an ownership optimization, never thread synchronization.
        if !isKnownUniquelyReferenced(&storage) {
            storage = Storage(storage.bytes)
        }
        storage.bytes.append(byte)
    }
}

enum SizeError: Error { case negative, overflow }
func checkedByteCount(elements: Int, stride: Int) throws -> Int {
    guard elements >= 0, stride >= 0 else { throw SizeError.negative }
    let (result, overflow) = elements.multipliedReportingOverflow(by: stride)
    guard !overflow else { throw SizeError.overflow }
    return result
}

@main struct MemoryDemo {
    static func main() throws {
        print("record", MemoryLayout<Record>.size,
              MemoryLayout<Record>.stride, MemoryLayout<Record>.alignment)
        print("count offset", MemoryLayout<Record>.offset(of: \.count) as Any)
        var original = CowBytes([1, 2]); var copy = original
        copy.append(3); original.append(4)
        precondition(original.bytes == [1, 2, 4] && copy.bytes == [1, 2, 3])
        let text = "e\u{301}\u{1F642}"
        print("characters", text.count, "UTF8 bytes", text.utf8.count)
        let bytes = try checkedByteCount(elements: 3, stride: 8)
        precondition(bytes == 24)
        precondition(UInt32(bigEndian: UInt32(0x12345678).bigEndian) == 0x12345678)
        print("value and overflow contracts passed")
    }
}
