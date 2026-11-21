# 5.2 Native Swift and C++20 Interoperability

[Parent index](../README.md)

Direct interop imports supported C++ declarations through Clang modules using the same target ABI and compatible C++ standard library. Enable C++ interop on every Swift target that imports the module, including its tests. Set C++20 consistently in native compilation and the importer. A C++20 named-module .pcm is not a substitute for a Clang module.modulemap header import.

Imported C++ values preserve native ownership behavior. Construction/destruction can run C++ code, and copying a vector-bearing value can allocate and copy all elements. A returned std::string converts explicitly into Swift String; bytes and Unicode still need a defined encoding contract. Mutating a vector can invalidate element pointers, iterators and spans. Keep borrows shorter than any such mutation and never transfer an unproved borrowed reference across await.

The complete direct-interop package returns owning values to keep the baseline boundary simple. The optional Swift 6.4 span view uses a lifetime-bound const member and stays within the native owner's lifetime. If a class is imported as a reference type through swift bridging annotations, define native retain/release and distinguish shared from immortal ownership rather than relying on a Swift class-shaped appearance.

Swift cannot generally recover from a C++ exception crossing an unsupported interop boundary. Prefer noexcept result/status APIs for recoverable failures and route exception-heavy libraries through the C facade. Value copies can still allocate internally; fatal allocation behavior is not a typed Swift error. Reverse interop emits a generated C++ header with exportability constraints. The documented SwiftPM limitation on consuming Swift APIs from C++ requires an Xcode/manual-generated-header route, not a fabricated package capability.

**Verification:** Run swift run in CppPackage on supported toolchains with matched libc++/libstdc++ configuration. Compare copy/allocation profiles for returned vectors. Build the optional span branch only with its required compiler and inspect lifetime diagnostics.

- [5.2.1 Interop compiler and import configuration](5.2.1-Interop-compiler-and-import-configuration/README.md)
- [5.2.2 C++ values and container ownership](5.2.2-C-values-and-container-ownership/README.md)
- [5.2.3 Borrowed references and shared native objects](5.2.3-Borrowed-references-and-shared-native-obje/README.md)
- [5.2.4 Errors reverse interop and versioning](5.2.4-Errors-reverse-interop-and-versioning/README.md)
