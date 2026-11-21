# 4.4.3.05 ExitAndEOFJoin and independent completion races [design]

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
let status = await gate.value(); let outputs = try await (stdout, stderr)
```

**Core definition:** A captured result joins process termination and both output EOFs, which can occur in any order.

**Parameters return values and failures:** A descendant holding a writer may delay EOF after immediate-child exit; define an additional grace policy if descendants are supported.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

