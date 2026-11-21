# 4.4.1.02 Process standardInput standardOutput and standardError [macOS chapter scope]

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** macOS chapter scope

**Declaration / syntax / ABI surface**

```text
process.standardInput = input; process.standardOutput = output; process.standardError = errors
```

**Core definition:** Process installs child descriptor redirection when launching.

**Parameters return values and failures:** Drain stdout and stderr concurrently. Waiting for exit first can deadlock when either pipe fills.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

