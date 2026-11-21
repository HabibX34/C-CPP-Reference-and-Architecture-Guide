# 3.4.4.01 JWTClaims and untrusted decoding boundaries [design]

[Parent index](../README.md)

**Module / library:** Foundation, Security, CryptoKit, AuthenticationServices

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
struct JWTClaims: Decodable
```

**Core definition:** Decoding JWT claims yields untrusted data until cryptographic and contextual validation succeeds.

**Parameters return values and failures:** Reject size/shape violations. Client-side decoded roles must not be the server's authorization proof.

**Complete implementation files**

- [03-Network/Authentication.swift](../../../../../Examples/03-Network/Authentication.swift)
- [03-Network/AuthFixture.swift](../../../../../Examples/03-Network/AuthFixture.swift)

**Verification:** Run the refresh-race fixture with simultaneous expired-token requests, cancellation of one waiter, logout during refresh and a late old flight. Use valid/expired/wrong-host certificates to test trust before testing pin rotation.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S16](../../../../../Sources.md#s16) [S45](../../../../../Sources.md#s45) [S46](../../../../../Sources.md#s46) [S47](../../../../../Sources.md#s47)

