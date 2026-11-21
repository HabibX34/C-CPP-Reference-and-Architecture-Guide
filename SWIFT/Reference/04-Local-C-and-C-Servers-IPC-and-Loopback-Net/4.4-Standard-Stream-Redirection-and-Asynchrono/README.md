# 4.4 Standard Stream Redirection and Asynchronous Readers

[Parent index](../README.md)

A pipe has independently owned read/write endpoints in the parent and inherited duplicates in the child. The parent must close its unused write endpoint after spawn or the reader may never see EOF even after the child exits. Drain stdout and stderr concurrently before waiting for child termination: either kernel pipe can fill and block the child while the parent waits forever.

The supplied reader duplicates its read descriptor, enables nonblocking mode and attaches a DispatchSource on a private serial queue. Event handling reads a bounded batch until EAGAIN. The source cancellation handler is the sole closer of the owned duplicate; closing from an unrelated thread while a callback still runs risks descriptor reuse. Output is copied into owned Data before it crosses into AsyncThrowingStream.

A bounded AsyncStream may report a dropped element. The lossless process-output reader treats that as a terminal overflow and cancels the child rather than silently losing bytes. Collection limits are separate for stdout and stderr. Child exit and both stream EOFs are three independent terminal events; a complete result joins all three. Descendants that inherit an output descriptor can delay EOF even after the immediate child exits, requiring a documented descendant/grace-time policy.

Text decoding follows byte framing. UTF-8 scalars and CRLF can cross read boundaries; binary output must never be passed through line readers that alter bytes. For stdin, use a single writer owner, checked partial writes, bounded queued data and an intentional SIGPIPE policy. Half-close stdin when the final input is sent so the child can detect completion. A dedicated blocking queue isolates unavoidable blocking work but still needs cancellation and finite resource budgets.

**Verification:** flood.py writes 524288 bytes to each output, exceeding typical pipe capacities. Verify exact byte counts, then force output-budget failure and cancellation. Readers must stop, descriptors must close once, and child termination must be joined.

- [4.4.1 Pipe and file handle ownership](4.4.1-Pipe-and-file-handle-ownership/README.md)
- [4.4.2 Nonblocking native reads](4.4.2-Nonblocking-native-reads/README.md)
- [4.4.3 Stream decoding and flow control](4.4.3-Stream-decoding-and-flow-control/README.md)
- [4.4.4 Deadlock and lifecycle verification](4.4.4-Deadlock-and-lifecycle-verification/README.md)
