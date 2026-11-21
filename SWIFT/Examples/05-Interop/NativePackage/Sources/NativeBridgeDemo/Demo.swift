//! SWIFT SYSTEMS REFERENCE | COMPLETE NATIVE BRIDGE CONSUMER
import Foundation
import NativeBridge
@main struct NativeBridgeDemo {
    static func main() async throws {
        let engine = try NativeHandle()
        let total = try engine.sum([1, 2, 3]); precondition(total == 6)
        let label = try engine.label(); print(String(decoding: label, as: UTF8.self))
        var values: [UInt32] = []
        let subscription = NativeSubscription(count: 10)
        do { for try await value in subscription.stream { values.append(value) } }
        catch { await subscription.close(); throw error }
        await subscription.close()
        precondition(values == Array(UInt32(0)..<10))
        engine.close(); engine.close()
        do { _ = try engine.sum([1]); preconditionFailure("closed handle accepted") }
        catch NativeError.closed { print("closed handle rejected") }
        print("native ownership and callback contracts passed")
    }
}
