# 4.3.1.02 Process environment and currentDirectoryURL [macOS chapter scope]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** macOS chapter scope

**Declaration / syntax / ABI surface**

```text
process.environment = environment; process.currentDirectoryURL = directory
```

**Core definition:** The child inherits or receives an explicit environment and working directory at spawn.

**Parameters return values and failures:** Pass only required variables; do not leak credentials or toolchain settings unintentionally. Resolve relative paths against the deliberate working directory.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

