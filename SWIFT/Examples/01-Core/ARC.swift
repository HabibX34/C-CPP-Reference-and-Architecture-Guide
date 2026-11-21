//! SWIFT SYSTEMS REFERENCE | DETERMINISTIC OWNERSHIP AND C CONTEXTS
import Foundation

final class Owner {
    let name: String
    var child: Child?
    init(_ name: String) { self.name = name }
    deinit { print("destroy owner", name) }
}
final class Child {
    weak var parent: Owner?
    var action: (() -> String)?
    deinit { print("destroy child") }
}
final class CallbackContext {
    var total = 0
    deinit { print("destroy callback context") }
}

/// This synchronous C-shaped boundary never stores the borrowed pointer.
func invoke(_ context: UnsafeMutableRawPointer,
            _ callback: @convention(c) (UnsafeMutableRawPointer?) -> Void) {
    callback(context)
}
@main struct ARCDemo {
    static func main() {
        var root: Owner? = Owner("root")
        let child = Child(); root?.child = child; child.parent = root
        child.action = { [weak root] in root?.name ?? "released" }
        precondition(child.action?() == "root")
        root = nil
        precondition(child.parent == nil && child.action?() == "released")
        let context = CallbackContext()
        let raw = Unmanaged.passRetained(context).toOpaque()
        //# One retained transfer must have precisely one balancing release.
        defer { Unmanaged<CallbackContext>.fromOpaque(raw).release() }
        invoke(raw) { raw in
            guard let raw else { return }
            let value = Unmanaged<CallbackContext>.fromOpaque(raw).takeUnretainedValue()
            value.total += 1
        }
        withExtendedLifetime(context) { precondition(context.total == 1) }
        print("ownership contracts passed")
    }
}
