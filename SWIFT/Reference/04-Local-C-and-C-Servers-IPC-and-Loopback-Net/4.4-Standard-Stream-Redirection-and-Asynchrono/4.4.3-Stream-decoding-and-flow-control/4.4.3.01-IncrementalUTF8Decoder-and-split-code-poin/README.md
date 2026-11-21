# 4.4.3.01 IncrementalUTF8Decoder and split code points [design]

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
String(bytes: completeLine, encoding: .utf8)
```

**Core definition:** Incremental decoding retains incomplete code units until a complete framed text unit is available.

**Parameters return values and failures:** Never decode each arbitrary read independently with replacement if exact text matters. Reject invalid complete UTF-8 according to schema.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

