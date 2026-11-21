//! SWIFT SYSTEMS REFERENCE | BOUNDED HTTP WITH DEADLINES AND RETRIES
//! macOS 13+/iOS 16+; build with swiftc -swift-version 6 -parse-as-library.
import Foundation

enum HTTPFailure: Error { case nonHTTP, status(Int), oversized, deadline }
struct HTTPReply: Sendable { let body: Data; let status: Int }

func beforeDeadline<T: Sendable>(
    _ deadline: ContinuousClock.Instant,
    operation: @escaping @Sendable () async throws -> T
) async throws -> T {
    try await withThrowingTaskGroup(of: T.self) { group in
        group.addTask { try await operation() }
        group.addTask {
            try await ContinuousClock().sleep(until: deadline)
            throw HTTPFailure.deadline
        }
        defer { group.cancelAll() }
        return try await group.next()!
    }
}

final class HTTPClient: Sendable {
    private let session: URLSession
    private let maximumBytes: Int
    init(maximumBytes: Int = 1_048_576, configuration: URLSessionConfiguration = .ephemeral) {
        precondition(maximumBytes > 0)
        self.maximumBytes = maximumBytes
        configuration.timeoutIntervalForRequest = 15
        configuration.timeoutIntervalForResource = 30
        configuration.urlCache = nil
        session = URLSession(configuration: configuration)
    }
    deinit { session.invalidateAndCancel() }
    func send(_ request: URLRequest, budget: Duration = .seconds(20)) async throws -> HTTPReply {
        let deadline = ContinuousClock.now.advanced(by: budget)
        let replayable = request.httpMethod == nil || request.httpMethod == "GET" || request.httpMethod == "HEAD"
        return try await beforeDeadline(deadline) { [self] in
            for attempt in 0..<3 {
                try Task.checkCancellation()
                let (stream, response) = try await session.bytes(for: request)
                defer { stream.task.cancel() }
                guard let http = response as? HTTPURLResponse else { throw HTTPFailure.nonHTTP }
                //# A declared length is a hint. Enforce the limit while actually reading.
                if response.expectedContentLength > Int64(maximumBytes) { throw HTTPFailure.oversized }
                var data = Data(); data.reserveCapacity(min(maximumBytes, 16_384))
                for try await byte in stream {
                    guard data.count < maximumBytes else { throw HTTPFailure.oversized }
                    data.append(byte)
                }
                if (http.statusCode == 429 || http.statusCode == 503), replayable, attempt < 2 {
                    let header = http.value(forHTTPHeaderField: "Retry-After")
                    let supplied = header.flatMap(UInt64.init).map { Double($0) }
                    let delay = min(30, max(0, supplied ?? pow(2, Double(attempt))))
                    let jitter = Double.random(in: 0...0.2)
                    try await Task.sleep(for: .seconds(delay + jitter))
                    continue
                }
                guard (200..<300).contains(http.statusCode) else { throw HTTPFailure.status(http.statusCode) }
                return HTTPReply(body: data, status: http.statusCode)
            }
            throw HTTPFailure.deadline
        }
    }
}

#if HTTP_DEMO
@main struct HTTPDemo {
    static func main() async throws {
        guard CommandLine.arguments.count == 2, let url = URL(string: CommandLine.arguments[1]),
              ["http", "https"].contains(url.scheme) else {
            print("usage: http-client http[s]://host/path"); return
        }
        let client = HTTPClient()
        var request = URLRequest(url: url); request.httpMethod = "GET"
        request.setValue("application/json", forHTTPHeaderField: "Accept")
        let reply = try await client.send(request)
        print(reply.status, String(decoding: reply.body, as: UTF8.self))
    }
}

#endif
