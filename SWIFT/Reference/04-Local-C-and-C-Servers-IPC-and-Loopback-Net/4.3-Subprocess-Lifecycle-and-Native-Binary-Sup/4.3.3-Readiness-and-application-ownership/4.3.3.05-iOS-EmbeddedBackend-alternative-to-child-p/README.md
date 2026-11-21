# 4.3.3.05 iOS EmbeddedBackend alternative to child processes [design]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
import CNative; guide_engine_create()
```

**Core definition:** An embedded iOS backend calls native code in process under the app's lifecycle and sandbox.

**Parameters return values and failures:** Use async wrappers around native workers and obey app suspension. Embedding does not grant perpetual background execution.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

