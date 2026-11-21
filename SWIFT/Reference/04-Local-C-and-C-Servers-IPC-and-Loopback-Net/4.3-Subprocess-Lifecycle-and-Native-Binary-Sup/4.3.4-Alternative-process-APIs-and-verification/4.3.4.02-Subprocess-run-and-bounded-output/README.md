# 4.3.4.02 Subprocess.run and bounded output [Optional package pinned]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** Optional package pinned

**Declaration / syntax / ABI surface**

```text
Subprocess.run
```

**Core definition:** The optional Swift Subprocess package provides supported structured process APIs and output strategies on its documented hosts.

**Parameters return values and failures:** Pin the dependency and choose bounded/file/streamed output. Foundation.Process remains the complete baseline listing here.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

