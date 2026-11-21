# 3.4.3.03 SecRandomCopyBytes and bounded random material

[Parent index](../README.md)

**Module / library:** Foundation, Security, CryptoKit, AuthenticationServices

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
OSStatus SecRandomCopyBytes(SecRandomRef, size_t, void*)
```

**Core definition:** The system fills an owned buffer with cryptographically secure random material.

**Parameters return values and failures:** Check OSStatus. Do not substitute time, UUID text or a deterministic test RNG for a production verifier.

**Complete implementation files**

- [03-Network/Authentication.swift](../../../../../Examples/03-Network/Authentication.swift)
- [03-Network/AuthFixture.swift](../../../../../Examples/03-Network/AuthFixture.swift)

**Verification:** Run the refresh-race fixture with simultaneous expired-token requests, cancellation of one waiter, logout during refresh and a late old flight. Use valid/expired/wrong-host certificates to test trust before testing pin rotation.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S16](../../../../../Sources.md#s16) [S45](../../../../../Sources.md#s45) [S46](../../../../../Sources.md#s46) [S47](../../../../../Sources.md#s47)

