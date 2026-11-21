//! SWIFT SYSTEMS REFERENCE | BOUNDED STRUCTURED WORK AND ACTOR TRANSACTIONS
import Foundation

func boundedMap<T: Sendable, U: Sendable>(
    _ values: [T], limit: Int,
    operation: @escaping @Sendable (T) async throws -> U
) async throws -> [U] {
    precondition(limit > 0)
    return try await withThrowingTaskGroup(of: (Int, U).self) { group in
        var next = 0; var results: [Int: U] = [:]
        func submit(_ index: Int, to group: inout ThrowingTaskGroup<(Int, U), any Error>) {
            let value = values[index]
            group.addTask { (index, try await operation(value)) }
        }
        for _ in 0..<min(limit, values.count) { submit(next, to: &group); next += 1 }
        while let (index, value) = try await group.next() {
            results[index] = value
            try Task.checkCancellation()
            if next < values.count { submit(next, to: &group); next += 1 }
        }
        return values.indices.map { results[$0]! } // Every admitted item completed.
    }
}

actor GenerationStore {
    private var generation: UInt64 = 0
    private(set) var value = 0
    func replace(using fetch: @Sendable () async throws -> Int) async throws -> Bool {
        generation &+= 1
        let ticket = generation
        let candidate = try await fetch() // Other actor calls may run here.
        try Task.checkCancellation()
        guard generation == ticket else { return false }
        value = candidate; return true
    }
}

/// Safe only because every access to continuation is protected by this lock.
final class CompletionGate<T: Sendable>: @unchecked Sendable {
    private let lock = NSLock()
    private var continuation: CheckedContinuation<T, any Error>?
    private var result: Result<T, any Error>?
    func install(_ c: CheckedContinuation<T, any Error>) {
        lock.lock()
        if let result { lock.unlock(); c.resume(with: result); return }
        precondition(continuation == nil)
        continuation = c; lock.unlock()
    }
    func resolve(_ value: Result<T, any Error>) {
        lock.lock()
        guard result == nil else { lock.unlock(); return }
        result = value; let c = continuation; continuation = nil; lock.unlock()
        c?.resume(with: value) // Never invoke foreign code while holding the lock.
    }
}

@main struct ConcurrencyDemo {
    static func main() async throws {
        let values = try await boundedMap(Array(0..<20), limit: 3) { value in
            try Task.checkCancellation(); await Task.yield(); return value * value
        }
        precondition(values == (0..<20).map { $0 * $0 })
        let store = GenerationStore()
        let committed = try await store.replace { 42 }
        precondition(committed)
        let gate = CompletionGate<Int>()
        gate.resolve(.success(7)) // Completion before registration is supported.
        let result: Int = try await withCheckedThrowingContinuation { gate.install($0) }
        precondition(result == 7)
        gate.resolve(.success(8)) // Duplicate completion is ignored by the gate.
        let stream = AsyncStream<Int>(bufferingPolicy: .bufferingNewest(2)) { c in
            c.yield(1); c.yield(2); c.yield(3); c.finish()
        }
        var received: [Int] = []; for await value in stream { received.append(value) }
        precondition(received == [2, 3])
        print("concurrency contracts passed")
    }
}
