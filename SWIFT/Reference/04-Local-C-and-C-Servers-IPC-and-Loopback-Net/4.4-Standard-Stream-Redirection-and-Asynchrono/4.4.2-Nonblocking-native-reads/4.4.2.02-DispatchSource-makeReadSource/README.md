# 4.4.2.02 DispatchSource.makeReadSource

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
DispatchSource.makeReadSource(fileDescriptor: descriptor, queue: queue)
```

**Core definition:** A source schedules readiness handlers on the owning serial queue without allocating a thread per waiting pipe.

**Parameters return values and failures:** Set nonblocking mode and read a bounded batch. Source readiness is not a complete text line or framed packet.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

