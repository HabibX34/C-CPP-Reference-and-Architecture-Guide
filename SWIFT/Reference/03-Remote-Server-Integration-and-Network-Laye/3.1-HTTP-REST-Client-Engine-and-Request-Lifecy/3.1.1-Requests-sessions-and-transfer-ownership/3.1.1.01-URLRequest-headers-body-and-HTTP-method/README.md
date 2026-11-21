# 3.1.1.01 URLRequest headers body and HTTP method

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
var request = URLRequest(url: url); request.httpMethod = "GET"; request.setValue(value, forHTTPHeaderField: name)
```

**Core definition:** URLRequest carries request semantics and owned body data separately from the transfer's runtime state.

**Parameters return values and failures:** Set headers deliberately; never append user input to an HTTP start line. Replayable bodies and idempotent semantics are independent conditions.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

