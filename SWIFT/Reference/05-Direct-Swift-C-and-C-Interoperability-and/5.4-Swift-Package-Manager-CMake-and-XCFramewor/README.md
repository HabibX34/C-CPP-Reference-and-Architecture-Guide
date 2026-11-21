# 5.4 Swift Package Manager CMake and XCFramework Distribution

[Parent index](../README.md)

A reproducible mixed-language build records compiler versions, Swift language mode, C/C++ standards, SDK, deployment target, architecture, library linkage and generated-interface settings. SwiftPM keeps Swift sources in separate targets from C-family sources. publicHeadersPath defines the exported Clang surface; cSettings/cxxSettings configure compilation, and linkerSettings express required libraries/frameworks.

The native CMake project builds a framework on Apple platforms and a shared library on other hosts. The XCFramework script configures separate iPhone device, iPhone simulator and macOS builds, archives each generic destination, then packages distinct framework variants. Universal lipo slices belong only within one platform variant; arm64 device and arm64 simulator are not interchangeable binaries even though their CPU architecture name matches.

A distributable Swift framework needs suitable library-evolution/module-interface settings and matching debug symbols. A pure C/C++ framework does not gain Swift interfaces just because BUILD_LIBRARY_FOR_DISTRIBUTION is set. Preserve dSYMs/UUIDs for each artifact and inspect dependencies, install names and @rpath before packaging. binaryTarget checksums identify immutable archives; replacing bytes under the same version/checksum breaks reproducibility.

Signing and notarization are distribution operations using the owner's identities and entitlements. Build-only scripts here disable signing; a release pipeline signs nested code in the appropriate order, verifies hardened-runtime/entitlement requirements and notarizes eligible macOS distributions. CI should build and test on Apple hosts, run sanitizer jobs separately, validate supported slices and import the binary in a clean sample app. The publication report distinguishes Linux native checks from Apple/Swift checks that require a compiler and SDK not present in this execution host.

**Verification:** Run Scripts/check_examples.py locally for C17/C++20 contracts. On macOS run CI/validate_apple.sh, build both source packages and app targets, then build the XCFramework and inspect Info.plist slices, headers, module imports, dependencies and symbol visibility.

- [5.4.1 Source package and mixed language targets](5.4.1-Source-package-and-mixed-language-targets/README.md)
- [5.4.2 CMake and compiler contract](5.4.2-CMake-and-compiler-contract/README.md)
- [5.4.3 Apple archives and platform variants](5.4.3-Apple-archives-and-platform-variants/README.md)
- [5.4.4 Packaging signing and runtime loading](5.4.4-Packaging-signing-and-runtime-loading/README.md)
- [5.4.5 Integration testing and release acceptance](5.4.5-Integration-testing-and-release-acceptance/README.md)
