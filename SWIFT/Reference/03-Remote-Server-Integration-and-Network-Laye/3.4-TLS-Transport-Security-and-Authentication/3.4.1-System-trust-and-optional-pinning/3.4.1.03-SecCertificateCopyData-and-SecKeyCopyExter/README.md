# 3.4.1.03 SecCertificateCopyData and SecKeyCopyExternalRepresentation

[Parent index](../README.md)

**Module / library:** Foundation, Security, CryptoKit, AuthenticationServices

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
SecCertificateCopyData(certificate); SecKeyCopyExternalRepresentation(key, &error)
```

**Core definition:** Certificate DER and key external bytes are different representations with different hash identities.

**Parameters return values and failures:** The sample pins SHA-256 of leaf certificate DER. SPKI pinning requires explicit algorithm/ASN.1 handling rather than relabeling external key bytes.

**Complete implementation files**

- [03-Network/Authentication.swift](../../../../../Examples/03-Network/Authentication.swift)
- [03-Network/AuthFixture.swift](../../../../../Examples/03-Network/AuthFixture.swift)

**Verification:** Run the refresh-race fixture with simultaneous expired-token requests, cancellation of one waiter, logout during refresh and a late old flight. Use valid/expired/wrong-host certificates to test trust before testing pin rotation.

**Primary sources:** [S11](../../../../../Sources.md#s11) [S16](../../../../../Sources.md#s16) [S45](../../../../../Sources.md#s45) [S46](../../../../../Sources.md#s46) [S47](../../../../../Sources.md#s47)

