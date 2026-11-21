# 4.3.1.05 sandbox inheritance and helper entitlements [macOS]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** macOS

**Declaration / syntax / ABI surface**

```text
com.apple.security.app-sandbox; helper entitlements
```

**Core definition:** Sandboxed helper behavior depends on packaging, signing and applicable inheritance/service capabilities.

**Parameters return values and failures:** Validate the distribution build. A development launch outside the sandbox is not evidence of shipping entitlement correctness.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

