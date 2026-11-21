# 4.5 Binary Framing Ring Buffers and Real Time UI Streams

[Parent index](../README.md)

The binary frame contract is independent of both Swift and C++ native layout. Version and kind occupy one byte each, payload length and sequence occupy four big-endian bytes each, then exactly length payload bytes follow. Validate the version and maximum before allocating. A sequence number establishes ordering policy only when wraparound and reconnect generations are defined; it is not authentication or replay protection by itself.

A ring buffer separates logical occupancy from physical contiguous segments. Wraparound can produce two borrowed segments; neither segment may outlive the storage owner or a producer overwrite. The C++ SPSC ring reserves one slot to distinguish full from empty. The producer writes the element before publishing writeIndex with release; the consumer acquires writeIndex before reading it. The reverse release/acquire edge prevents reuse until the consumer retires the slot. There must be exactly one producer and one consumer.

That in-process C++ memory-model proof does not automatically apply to a shared mmap accessed by Swift and another process. Atomic representation, lock-freedom, alignment, process-shared support and initialization lifetime need an explicit platform ABI. Do not load the indices as ordinary Swift integers while native code updates them atomically. Route access through a documented native API or use a supported process-shared synchronization primitive.

For UI streams, coalesce replaceable state snapshots on MainActor at a bounded display cadence while retaining lossless commands in a separate ordered path. Timestamp production, decoding and presentation with monotonic clocks from a defined clock domain. Report latency percentiles and dropped/coalesced counts, not just average throughput. Fuzz malformed lengths, every partial prefix and EOF during the final frame, and compare fixed golden bytes across languages.

**Verification:** Run ring.cpp for 200000 ordered transfers. Run Framing.swift at every split and the native golden-vector fixture. ASan checks memory bounds; a separate TSan run checks exercised synchronization paths.

- [4.5.1 Protocol envelope and size validation](4.5.1-Protocol-envelope-and-size-validation/README.md)
- [4.5.2 Ring buffer storage and synchronization](4.5.2-Ring-buffer-storage-and-synchronization/README.md)
- [4.5.3 Swift decoding and UI delivery](4.5.3-Swift-decoding-and-UI-delivery/README.md)
- [4.5.4 Latency measurement and malformed inputs](4.5.4-Latency-measurement-and-malformed-inputs/README.md)
