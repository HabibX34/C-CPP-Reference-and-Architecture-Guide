//! SWIFT SYSTEMS REFERENCE | OPTIONAL NEWER COMPILER FACILITIES
//! Newer blocks are compiled only by their required compiler generation.
import Foundation
@main struct NewMemoryDemo {
    static func main() {
        #if compiler(>=6.2)
        let fixed: [4 of UInt32] = [10, 20, 30, 40]
        let span = fixed.span
        var total: UInt32 = 0
        for index in 0..<span.count { total += span[index] }
        precondition(total == 100)
        #endif
        #if compiler(>=6.4)
        var value = 10
        do { var reference = MutableRef(&value); reference.value += 5 }
        precondition(value == 15)
        let result = withTemporaryAllocation(of: UInt32.self, capacity: 3) { output in
            output.append(7); output.append(8); output.append(9)
            let span = output.span
            return span[0] + span[1] + span[2]
        }
        precondition(result == 24)
        #endif
        print("available memory feature contracts passed")
    }
}
