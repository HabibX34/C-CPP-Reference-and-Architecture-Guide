//! SWIFT SYSTEMS REFERENCE | SINGLE-FLIGHT REFRESH AND PKCE
import Foundation
import CryptoKit
import Security

struct TokenPair: Sendable { let access: String; let refresh: String; let expires: Date }
enum AuthFailure: Error { case random(OSStatus), loggedOut, invalidToken }
func base64URL(_ bytes: Data) -> String {
    bytes.base64EncodedString().replacingOccurrences(of: "+", with: "-")
        .replacingOccurrences(of: "/", with: "_").replacingOccurrences(of: "=", with: "")
}
func makePKCE() throws -> (verifier: String, challenge: String) {
    var random = Data(count: 32)
    let status = random.withUnsafeMutableBytes { raw in
        SecRandomCopyBytes(kSecRandomDefault, raw.count, raw.baseAddress!)
    }
    guard status == errSecSuccess else { throw AuthFailure.random(status) }
    let verifier = base64URL(random)
    let challenge = base64URL(Data(SHA256.hash(data: Data(verifier.utf8))))
    return (verifier, challenge)
}

actor TokenRefreshActor {
    private var tokens: TokenPair?
    private var refreshTask: (id: UUID, task: Task<TokenPair, any Error>)?
    private var generation: UInt64 = 0
    private let refresh: @Sendable (String) async throws -> TokenPair
    init(tokens: TokenPair, refresh: @escaping @Sendable (String) async throws -> TokenPair) {
        self.tokens = tokens; self.refresh = refresh
    }
    func logout() {
        generation &+= 1; tokens = nil; refreshTask?.task.cancel(); refreshTask = nil
    }
    func accessToken(rejected: String? = nil) async throws -> String {
        guard let current = tokens else { throw AuthFailure.loggedOut }
        if let rejected, current.access != rejected { return current.access }
        if rejected == nil, current.expires.timeIntervalSinceNow > 30 { return current.access }
        let ticket = generation
        let pending: Task<TokenPair, any Error>
        let flightID: UUID
        if let existing = refreshTask { pending = existing.task; flightID = existing.id }
        else {
            let operation = refresh; let credential = current.refresh
            pending = Task { try await operation(credential) }
            flightID = UUID(); refreshTask = (flightID, pending)
        }
        do {
            let replacement = try await pending.value
            guard ticket == generation, tokens != nil else { throw AuthFailure.loggedOut }
            guard !replacement.access.isEmpty, !replacement.refresh.isEmpty, replacement.expires > Date() else { throw AuthFailure.invalidToken }
            if refreshTask?.id == flightID { tokens = replacement; refreshTask = nil }
            try Task.checkCancellation() // One cancelled waiter does not cancel shared refresh.
            return tokens!.access
        } catch {
            if ticket == generation, refreshTask?.id == flightID { refreshTask = nil }
            throw error
        }
    }
}

/// Certificate-DER pins. These are explicitly not SPKI hashes.
final class PinnedSessionDelegate: NSObject, URLSessionDelegate, Sendable {
    let pins: [String: Set<Data>]
    init(pins: [String: Set<Data>]) { self.pins = pins }
    func urlSession(_ session: URLSession, didReceive challenge: URLAuthenticationChallenge,
                    completionHandler: @escaping @Sendable (URLSession.AuthChallengeDisposition, URLCredential?) -> Void) {
        let space = challenge.protectionSpace
        guard space.authenticationMethod == NSURLAuthenticationMethodServerTrust,
              let expected = pins[space.host], let trust = space.serverTrust else {
            completionHandler(.performDefaultHandling, nil); return
        }
        let policy = SecPolicyCreateSSL(true, space.host as CFString)
        guard SecTrustSetPolicies(trust, policy) == errSecSuccess,
              SecTrustEvaluateWithError(trust, nil),
              let chain = SecTrustCopyCertificateChain(trust) as? [SecCertificate],
              let leaf = chain.first else {
            completionHandler(.cancelAuthenticationChallenge, nil); return
        }
        let digest = Data(SHA256.hash(data: SecCertificateCopyData(leaf) as Data))
        guard expected.contains(digest) else {
            completionHandler(.cancelAuthenticationChallenge, nil); return
        }
        completionHandler(.useCredential, URLCredential(trust: trust))
    }
}
