# 4.4.1.04 FileHandle.read(upToCount:) and write(contentsOf:)

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
try handle.read(upToCount: limit); try handle.write(contentsOf: data)
```

**Core definition:** FileHandle operations can block and throw despite a simple Swift interface.

**Parameters return values and failures:** Do not call large blocking reads/writes on MainActor. Bound sizes and handle partial/terminal native behavior in stream implementations.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

