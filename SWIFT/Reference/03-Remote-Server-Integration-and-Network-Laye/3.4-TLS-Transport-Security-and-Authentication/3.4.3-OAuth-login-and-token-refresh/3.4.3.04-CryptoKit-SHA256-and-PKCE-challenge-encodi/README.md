# 3.4.3.04 CryptoKit.SHA256 and PKCE challenge encoding

[Parent index](../README.md)

**Module / library:** Foundation, Security, CryptoKit, AuthenticationServices

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
SHA256.hash(data: Data(verifier.utf8))
```

**Core definition:** PKCE S256 hashes ASCII verifier bytes and encodes the digest with unpadded base64url.

**Parameters return values and failures:** Do not hash the verifier's hexadecimal rendering or use ordinary padded base64 as the challenge.

**Complete implementation files**

- [03-Network/Authentication.swift](../../../../../Examples/03-Network/Authentication.swift)
- [03-Network/AuthFixture.swift](../../../../../Examples/03-Network/AuthFixture.swift)

**Verification:** Run the refresh-race fixture with simultaneous expired-token requests, cancellation of one waiter, logout during refresh and a late old flight. Use valid/expired/wrong-host certificates to test trust before testing pin rotation.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S16](../../../../../Sources.md#s16) [S45](../../../../../Sources.md#s45) [S46](../../../../../Sources.md#s46) [S47](../../../../../Sources.md#s47)

