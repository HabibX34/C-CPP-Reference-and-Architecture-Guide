# Complete Swift and native implementation projects

The manual prints each source file once and links related reference entries to it. Each Swift file with `@main` is a separate executable unless the build command explicitly combines it with library sources. Use Swift 6 language mode and a compatible Apple SDK for Apple frameworks. Native C17/C++20 recipes run on macOS and Linux; macOS subprocess recipes and Apple app code have separate host requirements.

## Build and run map

Run commands from the repository root. Create a disposable `build/swift-reference` output directory first.

| Section | Implementation | Build or exercise |
| --- | --- | --- |
| 1.1 | [Value storage and COW](01-Core/Memory.swift) | `swiftc -swift-version 6 -parse-as-library SWIFT/Examples/01-Core/Memory.swift -o build/swift-reference/memory` |
| 1.2 | [ARC and C contexts](01-Core/ARC.swift) | Compile ARC.swift the same way; run the executable |
| 1.3 | [Initialization/buffers](01-Core/Buffers.swift), [new memory facilities](01-Core/NewMemory.swift) | Compile each separately; newer blocks require Swift 6.2/6.4 |
| 1.4 | [Concurrency](01-Core/Concurrency.swift) | Compile/run; bounded work, generation validation, continuation and stream fixtures |
| 2.1–2.3 | [App composition](02-App/Application.swift), [background lifecycle](02-App/Lifecycle.swift) | Open [ReferenceApp.xcodeproj](02-App/ReferenceApp.xcodeproj) or use the Apple validation script |
| 2.4 | [Metal bridge](02-App/Rendering.swift), [native controllers](02-App/NativeControllers.swift) | Build the app for iOS Simulator and macOS, then inspect on hardware |
| 2.5 | [Persistence](02-App/Persistence.swift), [fixtures](02-App/PersistenceFixture.swift) | Compile both with `-lsqlite3`; fixture uses disposable SQLite and in-memory SwiftData |
| 3.1 | [HTTP client](03-Network/HTTPClient.swift), [URLProtocol fixture](03-Network/HTTPFixture.swift) | Compile together for fixtures; compile client alone with `-D HTTP_DEMO` for CLI |
| 3.2 | [Codable schema](03-Network/Serialization.swift) | Compile/run Serialization.swift |
| 3.3 | [SSE/binary framing](03-Network/Framing.swift), [WebSocket](03-Network/WebSocket.swift), [gRPC](03-Network/GRPC/Package.swift) | Compile Framing.swift; build gRPC package with Swift tools 6.1+ |
| 3.4 | [Authentication](03-Network/Authentication.swift), [race fixture](03-Network/AuthFixture.swift) | Compile both and run; PKCE, refresh flight and trust policy are separate components |
| 4.1 | [Native HTTP/WS server](04-Native/server.cpp), [Network.framework client](04-Native/NetworkConnection.swift) | `c++ -std=c++20 -O2 -pthread SWIFT/Examples/04-Native/server.cpp -o build/swift-reference/server` |
| 4.2 | [C17 IPC](04-Native/ipc.c) | `cc -std=c17 -D_POSIX_C_SOURCE=200809L SWIFT/Examples/04-Native/ipc.c -o build/swift-reference/ipc` |
| 4.3–4.4 | [Child supervisor](04-Native/Process.swift), [stdin writer](04-Native/PipeWriter.swift), [dual-pipe child](04-Native/flood.py) | Run compiled Process.swift with `/usr/bin/python3` and the flood.py path as distinct argv items |
| 4.5 | [SPSC ring](04-Native/ring.cpp), [binary decoder](03-Network/Framing.swift) | Compile ring with C++20 and `-pthread`; run 200000-transfer fixture |
| 5.1 / 5.3 | [C facade and Swift callback bridge](05-Interop/NativePackage/Package.swift) | `cd SWIFT/Examples/05-Interop/NativePackage && swift run native-bridge-demo` |
| 5.2 | [Direct C++20 interop](05-Interop/CppPackage/Package.swift) | `cd SWIFT/Examples/05-Interop/CppPackage && swift run CppDemo` |
| 5.4 | [XCFramework pipeline](05-Interop/build_xcframework.sh) | Run on macOS with CMake 3.24+ and selected Xcode |

## Reproducible checks

```sh
python SWIFT/Scripts/check_examples.py
sh SWIFT/CI/validate_apple.sh
```

The first command compiles and executes real C17/C++20 consumers, loopback protocol fixtures, the SPSC ring and POSIX ownership fixture. Its JSON report records the host and executed checks. The Apple script separately builds/runs Swift fixtures, both interop packages and both app platform targets. Swift and Apple execution was not available in the authoring host; the script's presence is not a recorded pass.

## Protocol and lifetime contracts

The server binds only to IPv4 loopback, publishes a per-launch capability on stdout and requires bearer authentication. Its normal HTTP surface is GET-only with no body, strict headers and connection-close responses; `/ws` adds bounded RFC 6455 framing. This is an explicit service protocol subset. The Python harness consumes readiness privately and never prints the capability.

The binary reference frame is `version:u8 kind:u8 length:u32be sequence:u32be payload:length`. The SSE parser uses a strict invalid-UTF8 rejection policy, bounded lines/events and incomplete-event discard at EOF. Large transport chunks must respect decoder admission bounds. The ring is **in-process SPSC**; its atomic proof does not assert a portable Swift/C++ cross-process mmap ABI.

The C callback context is borrowed by native code until destroy joins the worker. Await `NativeSubscription.close()` on success and failure for deterministic teardown. No callback invokes foreign code under the native mutex. Direct C++ owning values make copy costs visible; recoverable exception-heavy libraries should use the C status facade.

## Optional gRPC fixture

The package pins GRPCCore 2.4.4, NIO transport 2.0.0 and protobuf adapter 2.4.0; its build plugin generates messages and service stubs from the checked-in proto/config. `swift run MeterDemo serve` starts the finite test service on 127.0.0.1:31415; a second terminal runs `swift run MeterDemo`. The fixture uses plaintext loopback without deployment authentication; a deployed service supplies TLS and authenticated metadata policy. Dependency resolution and this Swift fixture require a supported Swift host and network access.

## Apple app and release artifacts

`python SWIFT/Scripts/make_apple_project.py` regenerates the checked-in Xcode project and Info.plist. App recipes target iOS 17 / macOS 14. Background scheduling remains system-controlled. Signing, sandbox service deployment, physical-device background behavior, GPU behavior and notarization are validated in their actual distribution environment.

The XCFramework script archives device, simulator and macOS separately and disables signing for the build-only artifact. It never combines device and simulator arm64 with lipo. Preserve dSYMs, inspect exported symbols/dependencies and test a clean consumer before signing and publishing an immutable archive.
