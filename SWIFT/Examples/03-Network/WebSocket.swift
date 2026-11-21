//! SWIFT SYSTEMS REFERENCE | ONE OWNED WEBSOCKET EXCHANGE
import Foundation
@main struct WebSocketDemo {
    static func main() async throws {
        guard CommandLine.arguments.count == 2, let url = URL(string: CommandLine.arguments[1]),
              url.scheme == "wss" || (url.scheme == "ws" && url.host == "127.0.0.1"),
              let token = readLine(), token.count <= 128,
              token.utf8.allSatisfy({ (48...57).contains($0) || (97...102).contains($0) })
        else { throw URLError(.badURL) }
        let session = URLSession(configuration: .ephemeral)
        var request = URLRequest(url: url)
        request.setValue("Bearer " + token, forHTTPHeaderField: "Authorization")
        let socket = session.webSocketTask(with: request)
        defer { socket.cancel(with: .normalClosure, reason: nil); session.invalidateAndCancel() }
        socket.resume()
        try await withThrowingTaskGroup(of: Void.self) { group in
            group.addTask {
                try await withTaskCancellationHandler {
                    try await socket.send(.data(Data("OK".utf8)))
                    let reply = try await socket.receive()
                    guard case .data(let data) = reply, data == Data("OK".utf8) else { throw URLError(.cannotParseResponse) }
                } onCancel: { socket.cancel(with: .goingAway, reason: nil) }
            }
            group.addTask { try await Task.sleep(for: .seconds(5)); throw URLError(.timedOut) }
            defer { group.cancelAll() }
            try await group.next()
        }
        print("WebSocket binary echo passed")
    }
}
