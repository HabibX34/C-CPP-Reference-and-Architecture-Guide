//! SWIFT SYSTEMS REFERENCE | AUDITED HANDLE AND CALLBACK OWNERSHIP
import Foundation
import Dispatch
import CNative

public enum NativeError: Error { case failure(Int32, String), closed, overflow }
private func failure(_ error: inout guide_error) -> NativeError {
    let message = withUnsafePointer(to: &error.message) { pointer in
        pointer.withMemoryRebound(to: CChar.self, capacity: 128) { String(cString: $0) }
    }
    return .failure(error.code, message)
}
/// Every handle read/use/release is serialized by lock; no pointer escapes it.
public final class NativeHandle: @unchecked Sendable {
    private let lock = NSLock()
    private var handle: OpaquePointer?
    public init() throws {
        var api = guide_api_v1()
        guard guide_get_api(1, MemoryLayout<guide_api_v1>.size, &api) == 0,
              api.abi_version == 1 else { throw NativeError.failure(-1, "ABI mismatch") }
        var error = guide_error()
        guard let handle = guide_engine_create(&error) else { throw failure(&error) }
        self.handle = handle
    }
    public func sum(_ values: [Double]) throws -> Double {
        lock.lock(); defer { lock.unlock() }
        guard let handle else { throw NativeError.closed }
        var output = 0.0; var error = guide_error()
        let status = values.withUnsafeBufferPointer {
            guide_engine_sum(handle, $0.baseAddress, $0.count, &output, &error)
        }
        guard status == 0 else { throw failure(&error) }
        return output
    }
    public func label() throws -> Data {
        lock.lock(); defer { lock.unlock() }
        guard let handle else { throw NativeError.closed }
        var bytes = guide_bytes(); var error = guide_error()
        guard guide_copy_label(handle, &bytes, &error) == 0 else { throw failure(&error) }
        defer { guide_bytes_release(&bytes) }
        guard bytes.count > 0, let pointer = bytes.data else { return Data() }
        return Data(bytes: pointer, count: bytes.count)
    }
    public func close() {
        lock.lock(); let old = handle; handle = nil; lock.unlock()
        guide_engine_release(old)
    }
    deinit { close() }
}

private final class StreamBox: Sendable {
    let continuation: AsyncThrowingStream<UInt32, any Error>.Continuation
    init(_ continuation: AsyncThrowingStream<UInt32, any Error>.Continuation) {
        self.continuation = continuation
    }
    func event(_ value: UInt32, _ status: Int32) {
        if status == 0 {
            if case .dropped = continuation.yield(value) {
                continuation.finish(throwing: NativeError.overflow)
            }
        } else if status == 1 { continuation.finish() }
        else { continuation.finish(throwing: CancellationError()) }
    }
}
private func nativeCallback(_ raw: UnsafeMutableRawPointer?, _ value: UInt32, _ status: Int32) {
    guard let raw else { return }
    Unmanaged<StreamBox>.fromOpaque(raw).takeUnretainedValue().event(value, status)
}

/// Pointer fields are protected by lock. Native destroy/join runs on a blocking queue.
/// Context ownership is released only after that join has made callbacks quiescent.
private final class WorkerLease: @unchecked Sendable {
    private let lock = NSLock()
    private var handle: OpaquePointer?
    private var context: UnsafeMutableRawPointer?
    private var registered = false
    private var cancelRequested = false
    private var scheduled = false
    private var cleaned = false
    private var waiters: [CheckedContinuation<Void, Never>] = []
    init(context: UnsafeMutableRawPointer) { self.context = context }
    func installed(_ pointer: OpaquePointer?) {
        lock.lock(); registered = true; handle = pointer
        if pointer == nil { cancelRequested = true }
        lock.unlock(); scheduleIfReady()
    }
    func close() {
        lock.lock(); cancelRequested = true; lock.unlock(); scheduleIfReady()
    }
    func closeAndWait() async {
        close()
        await withCheckedContinuation { continuation in
            lock.lock()
            if cleaned { lock.unlock(); continuation.resume() }
            else { waiters.append(continuation); lock.unlock() }
        }
    }
    private func scheduleIfReady() {
        lock.lock()
        let ready = registered && cancelRequested && !scheduled
        if ready { scheduled = true }
        lock.unlock()
        if ready { DispatchQueue.global(qos: .utility).async { [self] in cleanup() } }
    }
    private func cleanup() {
        lock.lock(); let pointer = handle; handle = nil
        let raw = context; context = nil; lock.unlock()
        if let pointer {
            guide_worker_cancel(pointer)
            precondition(guide_worker_destroy(pointer) == 0)
        }
        if let raw { Unmanaged<StreamBox>.fromOpaque(raw).release() }
        lock.lock(); cleaned = true; let pending = waiters; waiters.removeAll(); lock.unlock()
        for waiter in pending { waiter.resume() }
    }
}
public final class NativeSubscription: Sendable {
    public let stream: AsyncThrowingStream<UInt32, any Error>
    private let lease: WorkerLease
    public init(count: UInt32) {
        let pair = AsyncThrowingStream<UInt32, any Error>.makeStream(bufferingPolicy: .bufferingOldest(32))
        stream = pair.stream
        let continuation = pair.continuation
        let box = StreamBox(continuation)
        let raw = Unmanaged.passRetained(box).toOpaque()
        let lease = WorkerLease(context: raw)
        self.lease = lease
        continuation.onTermination = { _ in lease.close() }
        var error = guide_error()
        let pointer = guide_worker_start(count, nativeCallback, raw, &error)
        lease.installed(pointer) // Handles cancellation/completion before start returned.
        if pointer == nil { continuation.finish(throwing: failure(&error)) }
    }
    public func close() async { await lease.closeAndWait() }
    deinit { lease.close() }
}
