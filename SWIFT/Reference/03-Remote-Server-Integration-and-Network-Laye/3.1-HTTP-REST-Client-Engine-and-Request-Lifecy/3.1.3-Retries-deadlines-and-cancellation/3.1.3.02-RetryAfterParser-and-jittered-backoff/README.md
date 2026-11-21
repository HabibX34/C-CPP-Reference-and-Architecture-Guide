# 3.1.3.02 RetryAfterParser and jittered backoff [design]

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
let delay = min(30, max(0, parsedRetryAfter))
```

**Core definition:** Backoff bounds delay and adds jitter to avoid synchronized retry bursts; Retry-After permits delta seconds or an HTTP date.

**Parameters return values and failures:** The minimal listing supports delta seconds. Extend with a strict GMT HTTP-date parser and injected randomness for deterministic tests.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

