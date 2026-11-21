# 3.1.4.01 URLProtocol canInit canonicalRequest startLoading stopLoading

[Parent index](../README.md)

**Module / library:** Foundation URLSession; Darwin Apple networking stack

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
override class func canInit(with request: URLRequest) -> Bool; override func startLoading(); override func stopLoading()
```

**Core definition:** URLProtocol fixtures intercept supported requests and deliver scripted client callbacks through the documented loading interface.

**Parameters return values and failures:** Synchronize shared fixture state and stop late callbacks after cancellation. Interception is unsuitable for every background-session path.

**Complete implementation files**

- [03-Network/HTTPClient.swift](../../../../../Examples/03-Network/HTTPClient.swift)
- [03-Network/HTTPFixture.swift](../../../../../Examples/03-Network/HTTPFixture.swift)

**Verification:** Run HTTPClient against the authenticated loopback fixture or a scripted URLProtocol. Exercise non-2xx status, oversize decoded body, cancellation, 429/503, redirects and a deadline spanning retry sleep.

**Primary sources:** [S07](../../../../../Sources.md#s07) [S13](../../../../../Sources.md#s13) [S39](../../../../../Sources.md#s39) [S40](../../../../../Sources.md#s40)

