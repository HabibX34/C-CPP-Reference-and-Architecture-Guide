# 3.1 HTTP REST Client Engine and Request Lifecycles

[Parent index](../README.md)

The request engine owns a session, request policy, response budget and cancellation path. URLRequest describes bytes and metadata; URLSession schedules DNS, connection establishment, TLS and transfer through the platform stack. A successful await is transport completion, not application success: validate HTTP status, media type, encoding and schema independently. Automatic decompression means a wire Content-Length is not a reliable bound on decoded application bytes.

Use data(for:) for genuinely bounded responses, upload for owned replayable bodies, and download for files whose temporary location must be moved before its lifetime ends. The complete HTTP listing uses AsyncBytes and enforces the byte budget while reading, rather than checking a huge allocation after it has already happened. Its minimal retry policy intentionally handles only replayable GET/HEAD requests and numeric Retry-After; the reference entries describe extension points for HTTP-date parsing and deterministic jitter.

An end-to-end monotonic deadline includes admission, retries, sleeps and transfer. Racing an operation against a clock with a structured task group only returns once cancelled children have cooperated; it cannot forcibly interrupt a cancellation-insensitive foreign call. URLSession cancellation should be propagated to its task, while blocking native calls need their own stop mechanism.

Retry safety depends on semantics and replayability. A timeout after upload does not prove the server did not commit. Use a server-supported idempotency key for retryable mutations, persist it across retries and bind it to a request body fingerprint. Bound retry attempts and Retry-After, respect rate limits, redact logs, and test redirects so authorization headers cannot leak to unintended origins.

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

- [3.1.1 Requests sessions and transfer ownership](3.1.1-Requests-sessions-and-transfer-ownership/README.md)
- [3.1.2 Response contracts and caching](3.1.2-Response-contracts-and-caching/README.md)
- [3.1.3 Retries deadlines and cancellation](3.1.3-Retries-deadlines-and-cancellation/README.md)
- [3.1.4 Deterministic transport verification](3.1.4-Deterministic-transport-verification/README.md)
