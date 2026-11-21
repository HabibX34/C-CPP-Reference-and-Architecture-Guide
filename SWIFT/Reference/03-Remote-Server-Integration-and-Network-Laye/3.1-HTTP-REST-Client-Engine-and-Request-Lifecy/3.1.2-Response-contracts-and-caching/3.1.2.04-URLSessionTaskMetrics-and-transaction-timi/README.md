# 3.1.2.04 URLSessionTaskMetrics and transaction timings

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
URLSessionTaskMetrics.transactionMetrics
```

**Core definition:** Metrics distinguish DNS, connection, TLS and transfer timing where available; one task may include multiple transactions.

**Parameters return values and failures:** Record whether a connection was reused. Absence of a timing field is not zero elapsed time.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

