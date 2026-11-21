//! SWIFT SYSTEMS REFERENCE | QUEUE-OWNED NETWORK.FRAMEWORK RESPONSE
import Foundation
import Network

enum ConnectionError: Error { case overflow, reused, invalidInput }
// All mutable fields are confined to the queue supplied to NWConnection.start.
private final class ConnectionState: @unchecked Sendable {
    private var connection: NWConnection?
    private var continuation: CheckedContinuation<Data, any Error>?
    private var response = Data()
    init(connection: NWConnection, continuation: CheckedContinuation<Data, any Error>) {
        self.connection = connection; self.continuation = continuation
    }
    func finish(_ result: Result<Data, any Error>) {
        guard let continuation else { return }; self.continuation = nil
        connection?.stateUpdateHandler = nil; connection?.cancel(); connection = nil
        continuation.resume(with: result)
    }
    func receive() {
        connection?.receive(minimumIncompleteLength: 1, maximumLength: 16_384) { [self] data, _, done, error in
            if let error { finish(.failure(error)); return }
            if let data {
                guard data.count <= 1_048_576 - response.count else { finish(.failure(ConnectionError.overflow)); return }
                response.append(data)
            }
            if done { finish(.success(response)) } else { receive() }
        }
    }
    func start(queue: DispatchQueue, request: Data) {
        connection?.stateUpdateHandler = { [self] status in
            switch status {
            case .ready:
                connection?.send(content: request, completion: .contentProcessed { [self] error in
                    if let error { finish(.failure(error)) } else { receive() }
                })
            case .failed(let error): finish(.failure(error))
            case .cancelled: finish(.failure(CancellationError()))
            default: break
            }
        }
        connection?.start(queue: queue)
    }
}
final class ConnectionBox: @unchecked Sendable {
    private let queue = DispatchQueue(label: "reference.connection")
    private var state: ConnectionState?
    private var cancelled = false
    private var started = false
    func cancel() {
        queue.async { [self] in cancelled = true; state?.finish(.failure(CancellationError())) }
    }
    func fetch(port: UInt16, token: String) async throws -> Data {
        guard port > 0, !token.isEmpty, token.utf8.count <= 128,
              token.utf8.allSatisfy({ (48...57).contains($0) || (97...102).contains($0) })
        else { throw ConnectionError.invalidInput }
        return try await withTaskCancellationHandler {
            try await withCheckedThrowingContinuation { continuation in
                queue.async { [self] in
                    guard !cancelled else { continuation.resume(throwing: CancellationError()); return }
                    guard !started else { continuation.resume(throwing: ConnectionError.reused); return }
                    started = true
                    let connection = NWConnection(host: "127.0.0.1", port: NWEndpoint.Port(rawValue: port)!, using: .tcp)
                    let owner = ConnectionState(connection: connection, continuation: continuation); state = owner
                    let request = "GET /health HTTP/1.1\r\nHost: 127.0.0.1:\(port)\r\nAuthorization: Bearer \(token)\r\n\r\n"
                    owner.start(queue: queue, request: Data(request.utf8))
                    queue.asyncAfter(deadline: .now() + 5) { owner.finish(.failure(URLError(.timedOut))) }
                }
            }
        } onCancel: { self.cancel() }
    }
}
