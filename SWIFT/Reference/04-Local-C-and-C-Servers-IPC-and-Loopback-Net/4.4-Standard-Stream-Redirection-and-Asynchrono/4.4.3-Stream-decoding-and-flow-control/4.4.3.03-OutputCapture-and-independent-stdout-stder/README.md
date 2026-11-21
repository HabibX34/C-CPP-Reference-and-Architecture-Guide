# 4.4.3.03 OutputCapture and independent stdout stderr budgets [design]

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
async let stdout = collect(reader.stream); async let stderr = collect(errorReader.stream)
```

**Core definition:** Independent collection budgets prevent one stream from exhausting memory or blocking the other's drain.

**Parameters return values and failures:** A budget breach cancels the child. Preserve stdout/stderr separation rather than guessing their original interleaving.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

