# 4.4.2.04 AsyncPipeReader and serialized descriptor ownership [design]

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
final class AsyncPipeReader: @unchecked Sendable
```

**Core definition:** The class serializes source/descriptor state on one queue and transfers owned Data through a bounded stream.

**Parameters return values and failures:** The unchecked assertion depends on every mutable access following this queue discipline. Overflow finishes with an error.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

