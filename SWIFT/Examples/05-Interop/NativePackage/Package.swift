// swift-tools-version: 6.0
import PackageDescription
let package = Package(
    name: "NativeReference",
    products: [.library(name: "NativeBridge", targets: ["NativeBridge"]),
               .executable(name: "native-bridge-demo", targets: ["NativeBridgeDemo"])],
    targets: [
        .target(name: "CNative", path: "Native", sources: ["guide.cpp"], publicHeadersPath: "include"),
        .target(name: "NativeBridge", dependencies: ["CNative"]),
        .executableTarget(name: "NativeBridgeDemo", dependencies: ["NativeBridge"])
    ],
    swiftLanguageModes: [.v6], cLanguageStandard: .c17, cxxLanguageStandard: .cxx20
)
