//! SWIFT SYSTEMS REFERENCE | BOUNDED ASYNC STDIN WRITER
//! Host contract: establish SIGPIPE policy once before starting concurrent work.
import Foundation
import Dispatch
#if canImport(Darwin)
import Darwin
#else
import Glibc
#endif

enum PipeWriteError: Error { case oversized, system(Int32), deadline }
final class WriteCancellation: @unchecked Sendable {
    private let lock = NSLock(); private var value = false
    func cancel() { lock.lock(); value = true; lock.unlock() }
    func check() throws {
        lock.lock(); let cancelled = value; lock.unlock()
        if cancelled { throw CancellationError() }
    }
}
func establishPipeSignalPolicyAtStartup() { _ = signal(SIGPIPE, SIG_IGN) }
func writeAll(_ data: Data, to descriptor: Int32, maximum: Int = 1_048_576) async throws {
    guard data.count <= maximum else { throw PipeWriteError.oversized }
    let cancellation = WriteCancellation()
    try await withTaskCancellationHandler {
        try await withCheckedThrowingContinuation { (continuation: CheckedContinuation<Void, any Error>) in
            DispatchQueue.global(qos: .utility).async {
                do {
                    let owned = dup(descriptor)
                    guard owned >= 0 else { throw PipeWriteError.system(errno) }
                    defer { close(owned) }
                    let flags = fcntl(owned, F_GETFL)
                    guard flags >= 0, fcntl(owned, F_SETFL, flags | O_NONBLOCK) == 0
                    else { throw PipeWriteError.system(errno) }
                    let deadline = DispatchTime.now() + .seconds(5)
                    try data.withUnsafeBytes { raw in
                        var offset = 0
                        while offset < raw.count {
                            try cancellation.check()
                            guard DispatchTime.now() < deadline else { throw PipeWriteError.deadline }
                            var event = pollfd(fd: owned, events: Int16(POLLOUT), revents: 0)
                            let ready = poll(&event, 1, 100)
                            if ready < 0 {
                                if errno == EINTR { continue }; throw PipeWriteError.system(errno)
                            }
                            if ready == 0 { continue }
                            let written = write(owned, raw.baseAddress!.advanced(by: offset), raw.count - offset)
                            if written > 0 { offset += written }
                            else if written < 0 && [EINTR, EAGAIN, EWOULDBLOCK].contains(errno) { continue }
                            else { throw PipeWriteError.system(written == 0 ? EIO : errno) }
                        }
                    }
                    continuation.resume()
                } catch { continuation.resume(throwing: error) }
            }
        }
    } onCancel: { cancellation.cancel() }
}
