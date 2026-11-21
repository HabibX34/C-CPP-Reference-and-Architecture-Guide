//! SWIFT SYSTEMS REFERENCE | INCREMENTAL SSE AND BINARY FRAMES
import Foundation

enum WireError: Error { case oversized, invalidUTF8, invalidHeader, truncated }
struct ServerEvent: Equatable, Sendable { let name: String; let data: String; let id: String }
struct SSEDecoder {
    private var line: [UInt8] = []
    private var data: [String] = []
    private var event = ""
    private var first = true
    private var afterCR = false
    private var eventBytes = 0
    private(set) var lastID = ""
    private(set) var retryMilliseconds: UInt64?
    let maximumLine = 16_384
    let maximumEvent = 1_048_576

    mutating func push(_ bytes: Data) throws -> [ServerEvent] {
        guard bytes.count <= 65_536 else { throw WireError.oversized }
        var output: [ServerEvent] = []
        for byte in bytes {
            if afterCR { afterCR = false; if byte == 10 { continue } }
            if byte == 10 || byte == 13 {
                if let value = try consumeLine() { output.append(value) }
                afterCR = byte == 13
            } else {
                guard line.count < maximumLine else { throw WireError.oversized }
                line.append(byte)
            }
        }
        return output
    }
    private mutating func consumeLine() throws -> ServerEvent? {
        defer { line.removeAll(keepingCapacity: true) }
        if first {
            first = false
            if line.starts(with: [0xEF, 0xBB, 0xBF]) { line.removeFirst(3) }
        }
        guard let text = String(bytes: line, encoding: .utf8) else { throw WireError.invalidUTF8 }
        if text.isEmpty {
            defer { data.removeAll(keepingCapacity: true); event = ""; eventBytes = 0 }
            guard !data.isEmpty else { return nil }
            return ServerEvent(name: event.isEmpty ? "message" : event,
                               data: data.joined(separator: "\n"), id: lastID)
        }
        if text.first == ":" { return nil }
        let parts = text.split(separator: ":", maxSplits: 1, omittingEmptySubsequences: false)
        let field = String(parts[0]); var value = parts.count == 2 ? String(parts[1]) : ""
        if value.first == " " { value.removeFirst() }
        switch field {
        case "data":
            guard value.utf8.count + 1 <= maximumEvent - eventBytes else { throw WireError.oversized }
            eventBytes += value.utf8.count + 1; data.append(value)
        case "event": event = value
        case "id": if !value.utf8.contains(0) { lastID = value }
        case "retry":
            if !value.isEmpty, value.utf8.allSatisfy({ (48...57).contains($0) }),
               let number = UInt64(value) { retryMilliseconds = min(number, 30_000) }
        default: break
        }
        return nil
    }
    mutating func finish() { line.removeAll(); data.removeAll(); event = ""; eventBytes = 0 }
}

struct BinaryFrame: Equatable, Sendable { let kind: UInt8; let sequence: UInt32; let payload: Data }
struct FrameDecoder {
    private var bytes = Data()
    let maximum = 1_048_576
    mutating func push(_ chunk: Data) throws -> [BinaryFrame] {
        guard chunk.count <= maximum + 10 - bytes.count else { throw WireError.oversized }
        bytes.append(chunk)
        var result: [BinaryFrame] = []
        while bytes.count >= 10 {
            let header = Array(bytes.prefix(10))
            guard header[0] == 1 else { throw WireError.invalidHeader }
            let length = header[2..<6].reduce(UInt32(0)) { ($0 << 8) | UInt32($1) }
            let sequence = header[6..<10].reduce(UInt32(0)) { ($0 << 8) | UInt32($1) }
            guard UInt64(length) <= UInt64(maximum) else { throw WireError.oversized }
            let total = 10 + Int(length)
            guard bytes.count >= total else { break }
            let body = Data(bytes.dropFirst(10).prefix(Int(length)))
            result.append(BinaryFrame(kind: header[1], sequence: sequence, payload: body))
            bytes = Data(bytes.dropFirst(total))
        }
        return result
    }
    func finish() throws { guard bytes.isEmpty else { throw WireError.truncated } }
}

@main struct FramingDemo {
    static func main() throws {
        let fixture = Data("\u{FEFF}: comment\r\nid: 7\r\nevent: token\ndata: \u{647}\u{644}\u{627}\u{1F642}\r\ndata: next\r\n\r\n".utf8)
        let expected = [ServerEvent(name: "token", data: "\u{647}\u{644}\u{627}\u{1F642}\nnext", id: "7")]
        for split in 0...fixture.count {
            var parser = SSEDecoder()
            let first = try parser.push(Data(fixture.prefix(split)))
            let second = try parser.push(Data(fixture.dropFirst(split)))
            precondition(first + second == expected)
        }
        let wire = Data([1, 2, 0, 0, 0, 2, 0, 0, 0, 9, 79, 75])
        for split in 0...wire.count {
            var parser = FrameDecoder()
            let first = try parser.push(Data(wire.prefix(split)))
            let second = try parser.push(Data(wire.dropFirst(split)))
            precondition(first + second == [BinaryFrame(kind: 2, sequence: 9, payload: Data("OK".utf8))])
            try parser.finish()
        }
        print("SSE and binary split fixtures passed")
    }
}
