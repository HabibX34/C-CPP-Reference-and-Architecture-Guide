# 4.3.4.04 ProcessFixtureTests for launch exit cancel and crash [design]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
python3 flood.py; missing executable; ignored SIGTERM fixture
```

**Core definition:** Lifecycle fixtures cover launch failure, immediate exit, output pressure, cancellation and forced termination.

**Parameters return values and failures:** Assert one terminal result and cleanup of every endpoint; count output bytes rather than visually inspecting logs.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

