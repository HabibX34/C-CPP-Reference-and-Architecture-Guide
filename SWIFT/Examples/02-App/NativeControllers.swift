//! SWIFT SYSTEMS REFERENCE | CONTROLLER BRIDGES WITH OWNED DELEGATES
import SwiftUI
#if os(iOS)
import UIKit
struct NativeControllerView: UIViewControllerRepresentable {
    func makeUIViewController(context: Context) -> UIViewController {
        let controller = UIViewController(); controller.view.backgroundColor = .systemBackground
        let label = UILabel(); label.text = "Native UIKit controller"
        label.translatesAutoresizingMaskIntoConstraints = false; controller.view.addSubview(label)
        NSLayoutConstraint.activate([label.centerXAnchor.constraint(equalTo: controller.view.centerXAnchor),
                                     label.centerYAnchor.constraint(equalTo: controller.view.centerYAnchor)])
        return controller
    }
    func updateUIViewController(_ controller: UIViewController, context: Context) {}
    static func dismantleUIViewController(_ controller: UIViewController, coordinator: ()) {}
}
#elseif os(macOS)
import AppKit
struct NativeControllerView: NSViewControllerRepresentable {
    func makeNSViewController(context: Context) -> NSViewController {
        let controller = NSViewController(); let root = NSView()
        let label = NSTextField(labelWithString: "Native AppKit controller")
        label.translatesAutoresizingMaskIntoConstraints = false; root.addSubview(label)
        NSLayoutConstraint.activate([label.centerXAnchor.constraint(equalTo: root.centerXAnchor),
                                     label.centerYAnchor.constraint(equalTo: root.centerYAnchor)])
        controller.view = root; return controller
    }
    func updateNSViewController(_ controller: NSViewController, context: Context) {}
    static func dismantleNSViewController(_ controller: NSViewController, coordinator: ()) {}
}
#endif
