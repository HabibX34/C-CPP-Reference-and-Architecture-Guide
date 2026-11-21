# 5.2.1.01 -cxx-interoperability-mode=default

[Parent index](../README.md)

**Module / library:** NativeCpp, CxxStdlib; <string> <vector> <span>; compatible C++ runtime

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
-cxx-interoperability-mode=default
```

**Core definition:** The Swift compiler enables its supported C++ importer mode, with compatibility behavior tied to the selected language/toolchain mode.

**Parameters return values and failures:** Pass matching header and standard-library search paths. A .cpp file linked into the binary does not by itself enable Swift C++ imports.

**Complete implementation files**

- [05-Interop/CppPackage/Package.swift](../../../../../Examples/05-Interop/CppPackage/Package.swift)
- [05-Interop/CppPackage/Native/include/Samples.hpp](../../../../../Examples/05-Interop/CppPackage/Native/include/Samples.hpp)
- [05-Interop/CppPackage/Native/include/module.modulemap](../../../../../Examples/05-Interop/CppPackage/Native/include/module.modulemap)
- [05-Interop/CppPackage/Native/Samples.cpp](../../../../../Examples/05-Interop/CppPackage/Native/Samples.cpp)
- [05-Interop/CppPackage/Sources/CppDemo/Demo.swift](../../../../../Examples/05-Interop/CppPackage/Sources/CppDemo/Demo.swift)

**Verification:** Run swift run in CppPackage on supported toolchains with matched libc++/libstdc++ configuration. Compare copy/allocation profiles for returned vectors. Build the optional span branch only with its required compiler and inspect lifetime diagnostics.

**Primary sources:** [S18](../../../../../Sources.md#s18) [S19](../../../../../Sources.md#s19) [S20](../../../../../Sources.md#s20) [S04](../../../../../Sources.md#s04)

