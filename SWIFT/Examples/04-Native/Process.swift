//! SWIFT SYSTEMS REFERENCE | DUAL PIPE DRAIN AND CANCELLABLE CHILD LIFETIME
//! macOS command line: swiftc -swift-version 6 -parse-as-library Process.swift -o process-demo
import Foundation
import Dispatch
#if canImport(Darwin)
import Darwin
#else
import Glibc
#endif

enum ChildError: Error { case system(Int32), overflow, invalidArguments }
final class AsyncPipeReader: @unchecked Sendable {
    let stream: AsyncThrowingStream<Data, any Error>
    private let continuation: AsyncThrowingStream<Data, any Error>.Continuation
    private let queue = DispatchQueue(label: "reference.pipe.read")
    private var source: (any DispatchSourceRead)?
    private let descriptor: Int32
    init(fileDescriptor: Int32) throws {
        descriptor = dup(fileDescriptor)
        guard descriptor >= 0 else { throw ChildError.system(errno) }
        let flags = fcntl(descriptor, F_GETFL)
        guard flags >= 0, fcntl(descriptor, F_SETFL, flags | O_NONBLOCK) == 0 else {
            let error = errno; close(descriptor); throw ChildError.system(error)
        }
        let pair = AsyncThrowingStream<Data, any Error>.makeStream(bufferingPolicy: .bufferingOldest(64))
        stream = pair.stream; continuation = pair.continuation
        let event = DispatchSource.makeReadSource(fileDescriptor: descriptor, queue: queue)
        source = event
        let fd = descriptor
        event.setCancelHandler { close(fd) } // Sole close of the owned duplicate.
        event.setEventHandler { [weak self] in self?.drain() }
        continuation.onTermination = { [weak self] _ in self?.stop() }
        event.resume()
    }
    private func drain() {
        var buffer = [UInt8](repeating: 0, count: 8192)
        for _ in 0..<8 {
            let count = buffer.withUnsafeMutableBytes { read(descriptor, $0.baseAddress!, $0.count) }
            if count > 0 {
                let result = continuation.yield(Data(buffer.prefix(count)))
                switch result {
                case .enqueued: break
                case .dropped: continuation.finish(throwing: ChildError.overflow); source?.cancel(); return
                case .terminated: source?.cancel(); return
                @unknown default: source?.cancel(); return
                }
            } else if count == 0 { continuation.finish(); source?.cancel(); return }
            else if errno == EINTR { continue }
            else if errno == EAGAIN || errno == EWOULDBLOCK { return }
            else { continuation.finish(throwing: ChildError.system(errno)); source?.cancel(); return }
        }
    }
    func stop() {
        queue.async { [self] in continuation.finish(); source?.cancel() }
    }
    deinit { source?.cancel() }
}

final class ExitGate: @unchecked Sendable {
    private let lock = NSLock()
    private var result: Int32?
    private var waiter: CheckedContinuation<Int32, Never>?
    func resolve(_ status: Int32) {
        lock.lock()
        guard result == nil else { lock.unlock(); return }
        result = status; let c = waiter; waiter = nil; lock.unlock()
        c?.resume(returning: status)
    }
    func value() async -> Int32 {
        await withCheckedContinuation { c in
            lock.lock()
            if let result { lock.unlock(); c.resume(returning: result) }
            else { precondition(waiter == nil); waiter = c; lock.unlock() }
        }
    }
}
final class ProcessControl: @unchecked Sendable {
    private let lock = NSLock()
    private let process: Process
    private var cancelled = false
    init(_ process: Process) { self.process = process }
    func start() throws {
        lock.lock(); defer { lock.unlock() }
        if cancelled { throw CancellationError() }
        try process.run()
    }
    func cancel() {
        lock.lock(); cancelled = true
        if process.isRunning { process.terminate() }
        lock.unlock()
        DispatchQueue.global().asyncAfter(deadline: .now() + 1) { [self] in
            lock.lock(); defer { lock.unlock() }
            if process.isRunning { _ = kill(process.processIdentifier, SIGKILL) }
        }
    }
}
struct CapturedChild: Sendable { let status: Int32; let stdout: Data; let stderr: Data }
func runChild(executable: URL, arguments: [String], maximumBytes: Int = 2_097_152) async throws -> CapturedChild {
    let process = Process(); process.executableURL = executable; process.arguments = arguments
    process.environment = ["PATH": "/usr/bin:/bin", "LANG": "C.UTF-8"]
    let output = Pipe(), errors = Pipe(), input = Pipe()
    process.standardOutput = output; process.standardError = errors; process.standardInput = input
    let reader = try AsyncPipeReader(fileDescriptor: output.fileHandleForReading.fileDescriptor)
    let errorReader = try AsyncPipeReader(fileDescriptor: errors.fileHandleForReading.fileDescriptor)
    let gate = ExitGate(); let control = ProcessControl(process)
    process.terminationHandler = { child in gate.resolve(child.terminationStatus) }
    defer {
        reader.stop(); errorReader.stop()
        try? input.fileHandleForReading.close(); try? input.fileHandleForWriting.close()
        try? output.fileHandleForReading.close(); try? output.fileHandleForWriting.close()
        try? errors.fileHandleForReading.close(); try? errors.fileHandleForWriting.close()
    }
    func collect(_ stream: AsyncThrowingStream<Data, any Error>) async throws -> Data {
        var data = Data()
        do {
            for try await chunk in stream {
                guard chunk.count <= maximumBytes - data.count else { throw ChildError.overflow }
                data.append(chunk)
            }
            return data
        } catch { control.cancel(); throw error }
    }
    return try await withTaskCancellationHandler {
        try control.start()
        // Parent closes its own write ends so EOF can follow child exit.
        try? input.fileHandleForWriting.close()
        try? output.fileHandleForWriting.close(); try? errors.fileHandleForWriting.close()
        async let stdout = collect(reader.stream)
        async let stderr = collect(errorReader.stream)
        let status = await gate.value() // Readers run concurrently while the child is alive.
        let (out, err) = try await (stdout, stderr)
        let result = CapturedChild(status: status, stdout: out, stderr: err)
        try Task.checkCancellation()
        return result
    } onCancel: { control.cancel(); reader.stop(); errorReader.stop() }
}
@main struct ProcessDemo {
    static func main() async throws {
        guard CommandLine.arguments.count >= 2 else { throw ChildError.invalidArguments }
        let executable = URL(fileURLWithPath: CommandLine.arguments[1])
        let result = try await runChild(executable: executable, arguments: Array(CommandLine.arguments.dropFirst(2)))
        print("exit", result.status, "stdout bytes", result.stdout.count, "stderr bytes", result.stderr.count)
    }
}
