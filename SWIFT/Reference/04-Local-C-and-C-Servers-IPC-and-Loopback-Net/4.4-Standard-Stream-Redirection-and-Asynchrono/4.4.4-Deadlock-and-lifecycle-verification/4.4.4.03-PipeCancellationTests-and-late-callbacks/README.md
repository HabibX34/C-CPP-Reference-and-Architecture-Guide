# 4.4.4.03 PipeCancellationTests and late callbacks [design]

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
func testCancellationDuringDrain() async throws
```

**Core definition:** Race fixtures cancel before launch, during a read callback and after terminal status but before EOF.

**Parameters return values and failures:** Assert one close per descriptor and no callback into retired state. Use controlled barriers rather than random sleeps.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

