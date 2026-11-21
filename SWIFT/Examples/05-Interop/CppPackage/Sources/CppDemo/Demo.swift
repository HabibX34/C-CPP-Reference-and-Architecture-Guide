//! SWIFT SYSTEMS REFERENCE | DIRECT C++20 VALUE IMPORT
import NativeCpp
import CxxStdlib
@main struct CppDemo {
    static func main() {
        let samples = NativeSamples()
        precondition(samples.count() == 3 && samples.sum() == 6)
        print(String(samples.title()))
        let values = samples.copyValues() // Explicit owning copy, no escaping borrow.
        var sum = 0.0
        for value in values { sum += value }
        precondition(sum == 6)
        #if compiler(>=6.4)
        let span = samples.view()
        precondition(span.count == 3)
        #endif
        print("C++ ownership contracts passed")
    }
}
