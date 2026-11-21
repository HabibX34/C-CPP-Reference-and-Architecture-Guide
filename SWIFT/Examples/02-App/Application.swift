//! SWIFT SYSTEMS REFERENCE | SWIFTUI COMPOSITION AND TYPED NAVIGATION
//! Xcode app target: iOS 17+ or macOS 14+, Swift 6 language mode.
import SwiftUI
import Observation
import OSLog

enum Route: Hashable, Codable { case record(UUID) }
enum LoadState: Equatable { case idle, loading, ready, failed(String) }

@MainActor @Observable final class AppStore {
    var path: [Route] = []
    var phase: LoadState = .idle
    var records: [String] = []
    @ObservationIgnored private var generation: UInt64 = 0
    private let logger = Logger(subsystem: "ReferenceApp", category: "state")

    func load() async {
        generation &+= 1; let ticket = generation; phase = .loading
        do {
            try await Task.sleep(for: .milliseconds(20))
            try Task.checkCancellation()
            guard ticket == generation else { return }
            records = ["Ownership", "Isolation", "Wire bytes"]
            phase = .ready
        } catch is CancellationError {
            if ticket == generation { phase = .idle }
        } catch {
            if ticket == generation { phase = .failed(String(describing: error)) }
        }
    }
    func route(_ url: URL) {
        guard let c = URLComponents(url: url, resolvingAgainstBaseURL: false),
              c.scheme == "reference", c.host == "record",
              c.user == nil, c.password == nil, c.port == nil, c.query == nil, c.fragment == nil,
              c.path.hasPrefix("/"), !c.path.dropFirst().contains("/"),
              let id = UUID(uuidString: c.path.trimmingCharacters(in: CharacterSet(charactersIn: "/")))
        else { logger.notice("Rejected external route"); return }
        path.append(.record(id))
    }
}

@main struct ReferenceApp: App {
    #if os(iOS)
    @UIApplicationDelegateAdaptor(ReferenceAppDelegate.self) private var appDelegate
    #endif
    var body: some Scene {
        WindowGroup { SceneRoot() }
    }
}
struct SceneRoot: View {
    @State private var store = AppStore()
    var body: some View { RootView().environment(store) }
}
struct RootView: View {
    @Environment(AppStore.self) private var store
    @Environment(\.scenePhase) private var scenePhase
    @SceneStorage("selectedTab") private var selectedTab = "reference"
    var body: some View {
        @Bindable var store = store
        NavigationStack(path: $store.path) {
            List {
                Text("State: \(String(describing: store.phase))")
                ForEach(store.records, id: \.self) { Text($0) }
                NavigationLink("Native rendering", value: Route.record(UUID(uuidString: "00000000-0000-0000-0000-000000000001")!))
            }
            .navigationTitle("Systems Reference")
            .navigationDestination(for: Route.self) { route in
                switch route { case .record(let id):
                    VStack { Text(id.uuidString); NativeMetalView().frame(height: 200); PlotView().frame(height: 120); NativeControllerView().frame(height: 100) } }
            }
        }
        .task { await store.load() }
        .onOpenURL { store.route($0) }
        .onChange(of: scenePhase) { _, next in
            selectedTab = next == .active ? "reference" : selectedTab
        }
    }
}
