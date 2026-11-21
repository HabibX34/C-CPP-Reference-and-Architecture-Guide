# 3.4.3.02 PKCEGenerator and state nonce validation [design]

[Parent index](../README.md)

**Module / library:** Foundation, Security, CryptoKit, AuthenticationServices

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func makePKCE() throws -> (verifier: String, challenge: String)
```

**Core definition:** The reference uses 32 cryptographically random bytes, base64url encoding and SHA-256 to create a verifier/challenge pair.

**Parameters return values and failures:** Store verifier/state only for the corresponding login attempt; reject mismatched or reused state.

**Complete implementation files**

- [03-Network/Authentication.swift](../../../../../Examples/03-Network/Authentication.swift)
- [03-Network/AuthFixture.swift](../../../../../Examples/03-Network/AuthFixture.swift)

**Verification:** Run the refresh-race fixture with simultaneous expired-token requests, cancellation of one waiter, logout during refresh and a late old flight. Use valid/expired/wrong-host certificates to test trust before testing pin rotation.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S16](../../../../../Sources.md#s16) [S45](../../../../../Sources.md#s45) [S46](../../../../../Sources.md#s46) [S47](../../../../../Sources.md#s47)

