# 4.3.1.04 Bundle executable location and embedded helper lookup [macOS]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** macOS

**Declaration / syntax / ABI surface**

```text
Bundle.main.url(forAuxiliaryExecutable:)
```

**Core definition:** Bundle lookup resolves an embedded helper in its signed application layout.

**Parameters return values and failures:** Check presence and architecture. Never choose a helper by searching an untrusted PATH before the app bundle.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

