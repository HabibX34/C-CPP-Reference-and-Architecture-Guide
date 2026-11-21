# 4.3.4.03 code signing validation and executable provenance [macOS]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** macOS

**Declaration / syntax / ABI surface**

```text
codesign --verify --strict --verbose=2 Helper
```

**Core definition:** Signing verification checks code provenance/integrity in the selected deployment context.

**Parameters return values and failures:** Validate expected identity and bundle location rather than accepting any signed executable. Re-signing requires owned distribution credentials.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

