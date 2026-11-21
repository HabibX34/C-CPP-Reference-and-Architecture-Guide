//! SWIFT SYSTEMS REFERENCE | DETERMINISTIC SINGLE-FLIGHT AND LOGOUT FIXTURES
import Foundation
actor RefreshFixture {
    private var completion: CheckedContinuation<Void, Never>?
    private var startWaiters: [CheckedContinuation<Void, Never>] = []
    private var began = false
    private(set) var calls = 0
    func refresh(_ credential: String) async -> TokenPair {
        calls += 1; began = true
        let waiters = startWaiters; startWaiters.removeAll()
        for waiter in waiters { waiter.resume() }
        await withCheckedContinuation { completion = $0 }
        return TokenPair(access: "new", refresh: "new-refresh", expires: Date(timeIntervalSinceNow: 3600))
    }
    func started() async {
        if began { return }
        await withCheckedContinuation { startWaiters.append($0) }
    }
    func release() { completion?.resume(); completion = nil }
}
@main struct AuthFixtureDemo {
    static func main() async throws {
        let expired = TokenPair(access: "old", refresh: "old-refresh", expires: .distantPast)
        let fixture = RefreshFixture()
        let store = TokenRefreshActor(tokens: expired) { await fixture.refresh($0) }
        let first = Task { try await store.accessToken() }
        await fixture.started()
        let second = Task { try await store.accessToken() }
        first.cancel(); await fixture.release()
        do { _ = try await first.value; preconditionFailure("cancelled waiter succeeded") }
        catch is CancellationError {}
        let token = try await second.value; precondition(token == "new")
        let calls = await fixture.calls; precondition(calls == 1)
        let late = RefreshFixture()
        let retired = TokenRefreshActor(tokens: expired) { await late.refresh($0) }
        let request = Task { try await retired.accessToken() }
        await late.started(); await retired.logout(); await late.release()
        do { _ = try await request.value; preconditionFailure("logout resurrected tokens") }
        catch AuthFailure.loggedOut {}
        print("single-flight cancellation and logout contracts passed")
    }
}
