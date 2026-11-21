# 4.4.4.01 DualPipeFloodFixture and concurrent drains [design]

[Parent index](../README.md)

**Module / library:** Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
os.write(1, b'O' * 4096); os.write(2, b'E' * 4096)
```

**Core definition:** The fixture alternates output larger than typical kernel pipe capacity and exposes sequential-drain deadlocks.

**Parameters return values and failures:** Expected output is 524288 bytes on each stream. Run without a shell to keep argv semantics unambiguous.

**Complete implementation files**

- [04-Native/Process.swift](../../../../../Examples/04-Native/Process.swift)
- [04-Native/PipeWriter.swift](../../../../../Examples/04-Native/PipeWriter.swift)

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

**Primary sources:** [S08](../../../../../Sources.md#s08) [S48](../../../../../Sources.md#s48) [S57](../../../../../Sources.md#s57)

