# 5.1 C ABI Imports Opaque Handles and Ownership

[Parent index](../README.md)

A C ABI is a deliberately small contract between independently compiled languages. Expose opaque pointers, fixed-width integers, size_t byte counts, explicit result codes and allocator pairs. Wrap declarations in extern "C" for C++ compilation, while keeping the header valid C17. Do not expose std::string, std::vector, exceptions, Swift object headers or compiler-specific class layout through this boundary.

The native implementation owns each guide_engine and reference count. Swift's NativeHandle serializes every handle use/close under a lock and never exposes the pointer. NativeOwnedBytes is represented by pointer plus count and a matching guide_bytes_release function. Swift copies into owned Data before releasing native bytes; it does not attach free to a pointer from new or expect ARC to understand native allocations.

ABI negotiation passes caller buffer size and requested version before the native side writes a known struct. Extend versioned structs only under a documented size/version policy; check layout on every supported architecture. Error messages live in a bounded caller-provided buffer and are copied into Swift-owned strings while valid. All exported C entry points are noexcept in C++ and translate recoverable exceptions into explicit failure codes; callbacks are required not to throw across the C boundary.

Bridging headers are appropriate for a specific Xcode target; module maps package reusable Clang imports. Header search paths locate modules, while linker paths locate implementations; neither substitutes for the other. Swift 6.4 @c/@implementation exports are version-gated alternatives. @_cdecl is an underscored compatibility mechanism and must not be represented as a stable language guarantee. The baseline example imports a C header and does not depend on underscored exports.

**Verification:** Compile the public header as C17 and the implementation as C++20. The native harness checks ABI negotiation, sum errors, copied-byte release, immediate completion and worker teardown. Run the Swift package on a Swift 6 host and verify closed-handle rejection.

- [5.1.1 Exported C contract](5.1.1-Exported-C-contract/README.md)
- [5.1.2 Clang imports and module boundaries](5.1.2-Clang-imports-and-module-boundaries/README.md)
- [5.1.3 Swift wrappers around native ownership](5.1.3-Swift-wrappers-around-native-ownership/README.md)
- [5.1.4 Swift exports and ABI verification](5.1.4-Swift-exports-and-ABI-verification/README.md)
