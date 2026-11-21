# 5.2.3.03 std::span and Swift Span bridging [Swift 6.4+]

[Parent index](../README.md)

**Module / library:** NativeCpp, CxxStdlib; <string> <vector> <span>; compatible C++ runtime

**Availability:** Swift 6.4+

**Declaration / syntax / ABI surface**

```text
std::span<const double>; Swift Span<Double>
```

**Core definition:** Swift 6.4 bridges these borrowed contiguous views directly where supported.

**Parameters return values and failures:** Keep the source owner alive and its storage unmodified throughout the borrow. Gate both compiler support and exact imported element type.

**Complete implementation files**

- [05-Interop/CppPackage/Package.swift](../../../../../Examples/05-Interop/CppPackage/Package.swift)
- [05-Interop/CppPackage/Native/include/Samples.hpp](../../../../../Examples/05-Interop/CppPackage/Native/include/Samples.hpp)
- [05-Interop/CppPackage/Native/include/module.modulemap](../../../../../Examples/05-Interop/CppPackage/Native/include/module.modulemap)
- [05-Interop/CppPackage/Native/Samples.cpp](../../../../../Examples/05-Interop/CppPackage/Native/Samples.cpp)
- [05-Interop/CppPackage/Sources/CppDemo/Demo.swift](../../../../../Examples/05-Interop/CppPackage/Sources/CppDemo/Demo.swift)

**Verification:** Run swift run in CppPackage on supported toolchains with matched libc++/libstdc++ configuration. Compare copy/allocation profiles for returned vectors. Build the optional span branch only with its required compiler and inspect lifetime diagnostics.

**Primary sources:** [S18](../../../../../Sources.md#s18) [S19](../../../../../Sources.md#s19) [S20](../../../../../Sources.md#s20) [S04](../../../../../Sources.md#s04)

