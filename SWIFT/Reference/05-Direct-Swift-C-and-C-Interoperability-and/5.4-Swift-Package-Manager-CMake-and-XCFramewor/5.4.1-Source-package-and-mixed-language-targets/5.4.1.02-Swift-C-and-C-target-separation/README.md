# 5.4.1.02 Swift C and C++ target separation

[Parent index](../README.md)

**Module / library:** PackageDescription; CMake 3.24+; Xcode; Apple platform SDKs

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
.target(name: "CNative", path: "Native"); .target(name: "NativeBridge", dependencies: ["CNative"] )
```

**Core definition:** Separate Swift and C-family targets create explicit module boundaries and compile each language with its own frontend.

**Parameters return values and failures:** Do not put Swift and C++ sources into one ordinary SwiftPM source target.

**Complete implementation files**

- [05-Interop/NativePackage/Package.swift](../../../../../Examples/05-Interop/NativePackage/Package.swift)
- [05-Interop/NativePackage/Native/CMakeLists.txt](../../../../../Examples/05-Interop/NativePackage/Native/CMakeLists.txt)
- [05-Interop/NativePackage/Native/include/GuideNative.h](../../../../../Examples/05-Interop/NativePackage/Native/include/GuideNative.h)
- [05-Interop/build_xcframework.sh](../../../../../Examples/05-Interop/build_xcframework.sh)

**Verification:** Run Scripts/check_examples.py locally for C17/C++20 contracts. On macOS run CI/validate_apple.sh, build both source packages and app targets, then build the XCFramework and inspect Info.plist slices, headers, module imports, dependencies and symbol visibility.

**Primary sources:** [S20](../../../../../Sources.md#s20) [S21](../../../../../Sources.md#s21) [S63](../../../../../Sources.md#s63) [S64](../../../../../Sources.md#s64) [S65](../../../../../Sources.md#s65)

