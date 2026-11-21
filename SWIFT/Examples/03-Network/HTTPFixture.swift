//! SWIFT SYSTEMS REFERENCE | SYNCHRONOUS URLPROTOCOL FIXTURES
import Foundation
private struct FixtureReply: Sendable { let status: Int; let bytes: Data }
private final class FixtureRegistry: @unchecked Sendable {
    private let lock = NSLock()
    private var replies: [String: FixtureReply] = [:]
    func set(_ path: String, status: Int, bytes: Data) {
        lock.lock(); replies[path] = FixtureReply(status: status, bytes: bytes); lock.unlock()
    }
    func get(_ path: String) -> FixtureReply {
        lock.lock(); defer { lock.unlock() }
        return replies[path] ?? FixtureReply(status: 404, bytes: Data())
    }
}
final class FixtureProtocol: URLProtocol, @unchecked Sendable {
    fileprivate static let registry = FixtureRegistry()
    override class func canInit(with request: URLRequest) -> Bool { request.url?.host == "fixture.invalid" }
    override class func canonicalRequest(for request: URLRequest) -> URLRequest { request }
    override func startLoading() {
        guard let url = request.url else { client?.urlProtocol(self, didFailWithError: URLError(.badURL)); return }
        let fixture = Self.registry.get(url.path)
        let response = HTTPURLResponse(url: url, statusCode: fixture.status, httpVersion: "HTTP/1.1", headerFields: [:])!
        client?.urlProtocol(self, didReceive: response, cacheStoragePolicy: .notAllowed)
        client?.urlProtocol(self, didLoad: fixture.bytes)
        client?.urlProtocolDidFinishLoading(self)
    }
    override func stopLoading() {} // No outstanding asynchronous work in this fixture.
}
@main struct HTTPFixtureDemo {
    static func main() async throws {
        let config = URLSessionConfiguration.ephemeral; config.protocolClasses = [FixtureProtocol.self]
        let client = HTTPClient(maximumBytes: 4, configuration: config)
        FixtureProtocol.registry.set("/ok", status: 200, bytes: Data("OK".utf8))
        FixtureProtocol.registry.set("/large", status: 200, bytes: Data(repeating: 1, count: 5))
        let reply = try await client.send(URLRequest(url: URL(string: "https://fixture.invalid/ok")!))
        precondition(reply.body == Data("OK".utf8))
        do {
            _ = try await client.send(URLRequest(url: URL(string: "https://fixture.invalid/large")!))
            preconditionFailure("oversized response accepted")
        } catch HTTPFailure.oversized {}
        print("URLProtocol status and byte-budget fixtures passed")
    }
}
