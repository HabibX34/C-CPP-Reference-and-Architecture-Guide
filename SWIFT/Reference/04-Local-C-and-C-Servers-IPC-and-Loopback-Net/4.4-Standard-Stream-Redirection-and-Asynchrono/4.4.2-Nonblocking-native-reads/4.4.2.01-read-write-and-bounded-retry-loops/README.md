# 4.4.2.01 read write and bounded retry loops

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
ssize_t read(int, void*, size_t); ssize_t write(int, const void*, size_t)
```

**Core definition:** Native I/O returns a transferred prefix, EINTR, EAGAIN or a terminal condition rather than a full logical record.

**Parameters return values and failures:** Advance offsets only by positive counts. Retain unfinished input/output and avoid busy loops on would-block.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

