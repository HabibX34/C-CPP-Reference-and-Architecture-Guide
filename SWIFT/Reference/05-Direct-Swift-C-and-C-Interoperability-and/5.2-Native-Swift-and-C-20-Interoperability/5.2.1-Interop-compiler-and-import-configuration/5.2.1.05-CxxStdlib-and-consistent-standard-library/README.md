# 5.2.1.05 CxxStdlib and consistent standard library selection

[Parent index](../README.md)

**Module / library:** NativeCpp, CxxStdlib; <string> <vector> <span>; compatible C++ runtime

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
import CxxStdlib
```

**Core definition:** The Swift overlay exposes supported C++ standard-library interactions for the selected compatible library.

**Parameters return values and failures:** Match libc++/libstdc++ policy between native compilation and Swift import/link. Avoid mixing incompatible container ABIs across the boundary.

**Complete implementation files**

- [05-Interop/CppPackage/Package.swift](../../../../../Examples/05-Interop/CppPackage/Package.swift)
- [05-Interop/CppPackage/Native/include/Samples.hpp](../../../../../Examples/05-Interop/CppPackage/Native/include/Samples.hpp)
- [05-Interop/CppPackage/Native/include/module.modulemap](../../../../../Examples/05-Interop/CppPackage/Native/include/module.modulemap)
- [05-Interop/CppPackage/Native/Samples.cpp](../../../../../Examples/05-Interop/CppPackage/Native/Samples.cpp)
- [05-Interop/CppPackage/Sources/CppDemo/Demo.swift](../../../../../Examples/05-Interop/CppPackage/Sources/CppDemo/Demo.swift)

**Verification:** Run swift run in CppPackage on supported toolchains with matched libc++/libstdc++ configuration. Compare copy/allocation profiles for returned vectors. Build the optional span branch only with its required compiler and inspect lifetime diagnostics.

**Primary sources:** [S18](../../../../../Sources.md#s18) [S19](../../../../../Sources.md#s19) [S20](../../../../../Sources.md#s20) [S04](../../../../../Sources.md#s04)

