// swift-tools-version: 6.0
import PackageDescription
let package = Package(
    name: "CppReference",
    targets: [
        .target(name: "NativeCpp", path: "Native", publicHeadersPath: "include"),
        .executableTarget(name: "CppDemo", dependencies: ["NativeCpp"],
                          swiftSettings: [.interoperabilityMode(.Cxx)])
    ],
    swiftLanguageModes: [.v6], cxxLanguageStandard: .cxx20
)
