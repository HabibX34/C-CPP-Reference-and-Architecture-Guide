//! SWIFT SYSTEMS REFERENCE | IOS BACKGROUND TASK EXPIRATION GATE
#if os(iOS)
import UIKit
import BackgroundTasks
import Foundation

/// BGTask completion is serialized; every delivered task completes at most once.
final class BackgroundLease: @unchecked Sendable {
    private let lock = NSLock()
    private let task: BGTask
    private var worker: Task<Void, Never>?
    private var expired = false
    private var completed = false
    init(task: BGTask) { self.task = task }
    func install(_ worker: Task<Void, Never>) {
        lock.lock(); let cancel = expired
        if !completed { self.worker = worker }; lock.unlock()
        if cancel { worker.cancel() }
    }
    func expire() {
        lock.lock(); expired = true; let pending = worker; lock.unlock()
        pending?.cancel()
    }
    func finish(success: Bool) {
        lock.lock()
        guard !completed else { lock.unlock(); return }
        completed = true; let accepted = success && !expired
        worker = nil; lock.unlock()
        task.expirationHandler = nil
        task.setTaskCompleted(success: accepted)
    }
}
@MainActor final class ReferenceAppDelegate: NSObject, UIApplicationDelegate {
    static let refreshID = "org.reference.app.refresh"
    func application(_ application: UIApplication,
                     didFinishLaunchingWithOptions options: [UIApplication.LaunchOptionsKey: Any]? = nil) -> Bool {
        BGTaskScheduler.shared.register(forTaskWithIdentifier: Self.refreshID, using: nil) { task in
            let lease = BackgroundLease(task: task)
            task.expirationHandler = { lease.expire() }
            let worker = Task.detached {
                do {
                    try Task.checkCancellation()
                    // A complete finite fixture; replace this operation with an owned repository sync.
                    try await Task.sleep(for: .milliseconds(20))
                    try Task.checkCancellation(); lease.finish(success: true)
                } catch { lease.finish(success: false) }
            }
            lease.install(worker)
        }
    }
    func scheduleRefresh() throws {
        let request = BGAppRefreshTaskRequest(identifier: Self.refreshID)
        request.earliestBeginDate = Date(timeIntervalSinceNow: 15 * 60)
        try BGTaskScheduler.shared.submit(request)
    }
}
#endif
