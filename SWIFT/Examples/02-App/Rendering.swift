//! SWIFT SYSTEMS REFERENCE | NATIVE BRIDGE AND METAL FRAME OWNERSHIP
import SwiftUI
import MetalKit

@MainActor final class ClearRenderer: NSObject, MTKViewDelegate {
    private let queue: any MTLCommandQueue
    init?(device: any MTLDevice) {
        guard let queue = device.makeCommandQueue() else { return nil }
        self.queue = queue
    }
    func mtkView(_ view: MTKView, drawableSizeWillChange size: CGSize) {}
    func draw(in view: MTKView) {
        guard let descriptor = view.currentRenderPassDescriptor,
              let drawable = view.currentDrawable,
              let command = queue.makeCommandBuffer(),
              let encoder = command.makeRenderCommandEncoder(descriptor: descriptor)
        else { return }
        encoder.endEncoding()
        command.present(drawable)
        command.commit() // No waitUntilCompleted on the UI thread.
    }
}

#if os(iOS)
struct NativeMetalView: UIViewRepresentable {
    func makeCoordinator() -> Coordinator { Coordinator() }
    func makeUIView(context: Context) -> MTKView { context.coordinator.makeView() }
    func updateUIView(_ view: MTKView, context: Context) { view.setNeedsDisplay() }
    static func dismantleUIView(_ view: MTKView, coordinator: Coordinator) {
        view.isPaused = true; view.delegate = nil; coordinator.renderer = nil
    }
    @MainActor final class Coordinator {
        var renderer: ClearRenderer?
        func makeView() -> MTKView {
            let view = MTKView(frame: .zero, device: MTLCreateSystemDefaultDevice())
            if let device = view.device { renderer = ClearRenderer(device: device) }
            view.delegate = renderer; view.isPaused = true; view.enableSetNeedsDisplay = true
            view.clearColor = MTLClearColor(red: 0.05, green: 0.12, blue: 0.2, alpha: 1)
            return view
        }
    }
}
#elseif os(macOS)
struct NativeMetalView: NSViewRepresentable {
    func makeCoordinator() -> Coordinator { Coordinator() }
    func makeNSView(context: Context) -> MTKView { context.coordinator.makeView() }
    func updateNSView(_ view: MTKView, context: Context) { view.needsDisplay = true }
    static func dismantleNSView(_ view: MTKView, coordinator: Coordinator) {
        view.isPaused = true; view.delegate = nil; coordinator.renderer = nil
    }
    @MainActor final class Coordinator {
        var renderer: ClearRenderer?
        func makeView() -> MTKView {
            let view = MTKView(frame: .zero, device: MTLCreateSystemDefaultDevice())
            if let device = view.device { renderer = ClearRenderer(device: device) }
            view.delegate = renderer; view.isPaused = true; view.enableSetNeedsDisplay = true
            view.clearColor = MTLClearColor(red: 0.05, green: 0.12, blue: 0.2, alpha: 1)
            return view
        }
    }
}
#endif

struct PlotView: View {
    @Environment(\.accessibilityReduceMotion) private var reduceMotion
    var body: some View {
        Canvas { context, size in
            let path = Path(ellipseIn: CGRect(origin: .zero, size: size))
            context.fill(path, with: .color(.blue))
        }
        .accessibilityLabel("Blue sample region")
        .overlay(Text(reduceMotion ? "Static rendering" : "Rendering ready"))
    }
}
