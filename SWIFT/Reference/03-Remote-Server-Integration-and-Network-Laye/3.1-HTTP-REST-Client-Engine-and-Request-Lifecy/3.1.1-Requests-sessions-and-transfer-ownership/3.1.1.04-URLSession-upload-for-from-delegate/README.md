# 3.1.1.04 URLSession.upload(for:from:delegate:)

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func upload(for request: URLRequest, from bodyData: Data, delegate: (any URLSessionTaskDelegate)? = nil) async throws -> (Data, URLResponse)
```

**Core definition:** The upload convenience owns/references the provided body for transfer and returns the response body.

**Parameters return values and failures:** Choose file upload for large replayable data. A timeout does not establish that the server failed to commit.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

