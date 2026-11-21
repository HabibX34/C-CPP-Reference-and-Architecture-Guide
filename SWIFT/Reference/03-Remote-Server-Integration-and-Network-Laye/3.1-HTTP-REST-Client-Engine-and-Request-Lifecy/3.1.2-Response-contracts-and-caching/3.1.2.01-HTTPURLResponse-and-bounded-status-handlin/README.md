# 3.1.2.01 HTTPURLResponse and bounded status handling

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
HTTPURLResponse.statusCode; value(forHTTPHeaderField:)
```

**Core definition:** HTTP metadata supplies status and headers; content parsing belongs to a separate application contract.

**Parameters return values and failures:** Bound error bodies and do not expose raw server payloads in UI errors. Header lookup is case-insensitive by API contract.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

