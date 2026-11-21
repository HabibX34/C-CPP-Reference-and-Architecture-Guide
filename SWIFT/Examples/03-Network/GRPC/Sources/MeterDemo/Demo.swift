//! SWIFT SYSTEMS REFERENCE | PINNED GRPC SWIFT 2 UNARY AND SERVER STREAM
import Foundation
import GRPCCore
import GRPCNIOTransportHTTP2
import GRPCProtobuf

struct MeterService: Reference_Meter.SimpleServiceProtocol {
    func multiply(request: Reference_SampleRequest, context: ServerContext) async throws -> Reference_SampleReply {
        guard request.value.isFinite else { throw RPCError(code: .invalidArgument, message: "finite value required") }
        var result = Reference_SampleReply(); result.value = request.value * 2
        guard result.value.isFinite else { throw RPCError(code: .outOfRange, message: "value overflow") }
        return result
    }
    func watch(request: Reference_SampleRequest, response: RPCWriter<Reference_SampleReply>, context: ServerContext) async throws {
        guard request.count <= 128, request.value.isFinite else {
            throw RPCError(code: .invalidArgument, message: "bounded finite request required")
        }
        for index in 0..<request.count {
            try Task.checkCancellation()
            var result = Reference_SampleReply(); result.value = request.value; result.sequence = index
            try await response.write(result) // Awaited writes participate in transport flow control.
        }
    }
}
@main struct MeterDemo {
    static func main() async throws {
        let serve = CommandLine.arguments.dropFirst().first == "serve"
        if serve {
            let server = GRPCServer(
                transport: .http2NIOPosix(address: .ipv4(host: "127.0.0.1", port: 31415), transportSecurity: .plaintext),
                services: [MeterService()])
            try await server.serve()
        } else {
            try await withGRPCClient(transport: .http2NIOPosix(
                target: .dns(host: "127.0.0.1", port: 31415), transportSecurity: .plaintext)) { client in
                let meter = Reference_Meter.Client(wrapping: client)
                var request = Reference_SampleRequest(); request.value = 3; request.count = 4
                let answer = try await meter.multiply(request, options: .init(timeout: .seconds(5)))
                precondition(answer.value == 6)
                try await meter.watch(request, options: .init(timeout: .seconds(5))) { response in
                    var count: UInt32 = 0
                    for try await value in response.messages {
                        precondition(value.sequence == count && value.value == 3); count += 1
                    }
                    precondition(count == 4)
                }
                print("gRPC unary and streaming contracts passed")
            }
        }
    }
}
