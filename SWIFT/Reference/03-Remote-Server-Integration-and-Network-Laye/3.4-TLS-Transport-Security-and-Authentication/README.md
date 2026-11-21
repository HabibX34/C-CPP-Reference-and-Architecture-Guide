# 3.4 TLS Transport Security and Authentication

[Parent index](../README.md)

TLS authenticates a peer according to a trust policy and protects the connection; application authorization remains a separate layer. Use platform trust evaluation with hostname validation. If pinning is required, evaluate normal trust first and then compare the exact documented representation. A certificate DER hash, SecKey's algorithm-specific external representation and an SPKI hash are not interchangeable.

A pin set needs planned rotation overlap and a recovery strategy. Host-scoped ATS exceptions should be narrow and justified by the local transport design. Never implement a challenge delegate that accepts arbitrary serverTrust as a shortcut. Loopback addresses reduce exposure but still require authentication because other local processes can connect, and a sandboxed app can need explicit network entitlements.

OAuth authorization-code login uses an external user-agent session, unpredictable state, PKCE S256 and exact redirect validation. Store refresh tokens under a deliberate keychain accessibility policy and never place them in URLs, logs or navigation state. JWT decoding only reveals untrusted claims; the service accepting the token must validate its signature, issuer, audience, time bounds and key selection before authorizing anything.

The refresh actor owns one in-flight refresh shared by concurrent requests. Logout advances a session generation and cancels the flight so a late result cannot resurrect credentials. A rejected access token is part of the refresh request: if another caller already replaced it, reuse the newer token instead of refreshing again. Retry the authorized request at most once, only if its body is replayable; a second 401 becomes an authentication failure rather than an infinite refresh loop.

**Verification:** Run the refresh-race fixture with simultaneous expired-token requests, cancellation of one waiter, logout during refresh and a late old flight. Use valid/expired/wrong-host certificates to test trust before testing pin rotation.

- [3.4.1 System trust and optional pinning](3.4.1-System-trust-and-optional-pinning/README.md)
- [3.4.2 App Transport Security and local exceptions](3.4.2-App-Transport-Security-and-local-exception/README.md)
- [3.4.3 OAuth login and token refresh](3.4.3-OAuth-login-and-token-refresh/README.md)
- [3.4.4 JWT boundaries and diagnostics](3.4.4-JWT-boundaries-and-diagnostics/README.md)
