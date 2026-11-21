# 4.3.2.05 ProcessSupervisor and exactly one terminal result [design]

[Parent index](../README.md)

**Module / library:** Foundation Process on macOS; POSIX spawn/wait/signal APIs

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func runChild(executable: URL, arguments: [String], maximumBytes: Int) async throws -> CapturedChild
```

**Core definition:** The sample owns launch, cancellation, a terminal-status gate and both output drains as one async lifetime.

**Parameters return values and failures:** No launched child is abandoned on output failure. The sample supervises the immediate child; descendant-group policy is explicit additional scope.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/flood.py](../../../../../Examples/04-Native/flood.py)

**Verification:** Build Process.swift on macOS and run the flood.py child. Test a missing executable, immediate nonzero exit, cancellation during output, ignored SIGTERM and startup timeout; confirm the supervisor observes a terminal result on every launched-child path.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S54](../../../../../Sources.md#s54) [S55](../../../../../Sources.md#s55) [S56](../../../../../Sources.md#s56)

