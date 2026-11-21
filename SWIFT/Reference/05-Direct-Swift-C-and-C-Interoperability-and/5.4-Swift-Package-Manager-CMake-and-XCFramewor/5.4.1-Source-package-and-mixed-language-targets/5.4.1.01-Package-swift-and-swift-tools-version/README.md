# 5.4.1.01 Package.swift and swift tools version

[Parent index](../README.md)

**Module / library:** PackageDescription; CMake 3.24+; Xcode; Apple platform SDKs

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
// swift-tools-version: 6.0; import PackageDescription
```

**Core definition:** The manifest chooses supported build-description APIs independently of the target's Swift language mode.

**Parameters return values and failures:** Record toolchain and language modes explicitly. A newer compiler does not automatically migrate every target to Swift 6 mode.

**Complete implementation files**

- [05-Interop/NativePackage/Package.swift](../../../../../Examples/05-Interop/NativePackage/Package.swift)
- [05-Interop/NativePackage/Native/CMakeLists.txt](../../../../../Examples/05-Interop/NativePackage/Native/CMakeLists.txt)
- [05-Interop/NativePackage/Native/include/GuideNative.h](../../../../../Examples/05-Interop/NativePackage/Native/include/GuideNative.h)
- [05-Interop/build_xcframework.sh](../../../../../Examples/05-Interop/build_xcframework.sh)

**Verification:** Run Scripts/check_examples.py locally for C17/C++20 contracts. On macOS run CI/validate_apple.sh, build both source packages and app targets, then build the XCFramework and inspect Info.plist slices, headers, module imports, dependencies and symbol visibility.

**Primary sources:** [S20](../../../../../Sources.md#s20) [S21](../../../../../Sources.md#s21) [S63](../../../../../Sources.md#s63) [S64](../../../../../Sources.md#s64) [S65](../../../../../Sources.md#s65)

