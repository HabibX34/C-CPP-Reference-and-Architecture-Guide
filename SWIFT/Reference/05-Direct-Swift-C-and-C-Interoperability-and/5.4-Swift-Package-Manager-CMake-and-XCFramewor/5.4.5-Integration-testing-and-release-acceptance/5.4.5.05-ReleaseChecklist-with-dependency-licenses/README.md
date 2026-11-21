# 5.4.5.05 ReleaseChecklist with dependency licenses and debug symbols [design]

[Parent index](../README.md)

**Module / library:** PackageDescription; CMake 3.24+; Xcode; Apple platform SDKs

**Availability:** See section deployment contract

**Declaration / syntax / ABI surface**

```text
source licenses; checksums; supported slices; symbols; signing receipt
```

**Core definition:** Release acceptance ties artifact identity to provenance, legal dependency records, diagnostics and tested platform support.

**Parameters return values and failures:** Do not mark Apple execution verified from a Linux build. Keep source generation completeness distinct from platform validation status.

**Complete implementation files**

- [05-Interop/NativePackage/Package.swift](../../../../../Examples/05-Interop/NativePackage/Package.swift)
- [05-Interop/NativePackage/Native/CMakeLists.txt](../../../../../Examples/05-Interop/NativePackage/Native/CMakeLists.txt)
- [05-Interop/NativePackage/Native/include/GuideNative.h](../../../../../Examples/05-Interop/NativePackage/Native/include/GuideNative.h)
- [05-Interop/build_xcframework.sh](../../../../../Examples/05-Interop/build_xcframework.sh)

**Verification:** Run Scripts/check_examples.py locally for C17/C++20 contracts. On macOS run CI/validate_apple.sh, build both source packages and app targets, then build the XCFramework and inspect Info.plist slices, headers, module imports, dependencies and symbol visibility.

**Primary sources:** [S20](../../../../../Sources.md#s20) [S21](../../../../../Sources.md#s21) [S63](../../../../../Sources.md#s63) [S64](../../../../../Sources.md#s64) [S65](../../../../../Sources.md#s65)

