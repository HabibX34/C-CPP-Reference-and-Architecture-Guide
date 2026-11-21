// swift-tools-version: 6.1
import PackageDescription
let package = Package(
    name: "MeterReference", platforms: [.macOS(.v15)],
    dependencies: [
        .package(url: "https://github.com/grpc/grpc-swift-2.git", exact: "2.4.4"),
        .package(url: "https://github.com/grpc/grpc-swift-nio-transport.git", exact: "2.0.0"),
        .package(url: "https://github.com/grpc/grpc-swift-protobuf.git", exact: "2.4.0")
    ],
    targets: [.executableTarget(name: "MeterDemo", dependencies: [
        .product(name: "GRPCCore", package: "grpc-swift-2"),
        .product(name: "GRPCNIOTransportHTTP2", package: "grpc-swift-nio-transport"),
        .product(name: "GRPCProtobuf", package: "grpc-swift-protobuf")
    ], plugins: [.plugin(name: "GRPCProtobufGenerator", package: "grpc-swift-protobuf")])],
    swiftLanguageModes: [.v6]
)
