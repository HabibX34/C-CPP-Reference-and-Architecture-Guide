# 4.4.3.04 StreamBackpressure and cancellation aware drain [design]

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
case .dropped: continuation.finish(throwing: ChildError.overflow)
```

**Core definition:** The lossless reader turns buffer overflow into an explicit terminal error instead of accepting silent byte loss.

**Parameters return values and failures:** AsyncStream buffering is not demand backpressure. The producer must stop, wait or reject according to its own resource contract.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

