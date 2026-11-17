# Swift systems architecture master index

5 pillars · 22 sections · 95 category clusters · 469 reference entries.

This is the complete index edition. Implementation bodies await an explicit command such as `Generate Pillar 01` or `Continue to Pillar 03.2`. API and mechanism entries are distinguished from custom reference designs.

[Word manual](Swift_Reference_Complete.docx) · [Complete architectural tree](Architectural_Tree.txt) · [Status](Manual_Status.json) · [Sources](Sources.md)

<a id="sw_01"></a>
# Pillar 01 Core Swift Foundations Memory Runtime and Structured Concurrency

<a id="sw_1_1"></a>
## 1.1 Memory Model and Core Language Contracts

<a id="sw_1_1_1"></a>
### 1.1.1 Value semantics and type construction

<a id="sw_1_1_1_01"></a>
#### 1.1.1.01 struct and memberwise initialization

<a id="sw_1_1_1_02"></a>
#### 1.1.1.02 enum and associated values

<a id="sw_1_1_1_03"></a>
#### 1.1.1.03 Optional and pattern matching

<a id="sw_1_1_1_04"></a>
#### 1.1.1.04 closures escaping captures and function values

<a id="sw_1_1_2"></a>
### 1.1.2 Storage layout and ABI boundaries

<a id="sw_1_1_2_01"></a>
#### 1.1.2.01 MemoryLayout<T>.size

<a id="sw_1_1_2_02"></a>
#### 1.1.2.02 MemoryLayout<T>.stride and alignment

<a id="sw_1_1_2_03"></a>
#### 1.1.2.03 MemoryLayout<T>.offset(of:)

<a id="sw_1_1_2_04"></a>
#### 1.1.2.04 withExtendedLifetime(_:_:)

<a id="sw_1_1_2_05"></a>
#### 1.1.2.05 value semantics versus stack and heap placement

<a id="sw_1_1_3"></a>
### 1.1.3 Copy on write and contiguous storage

<a id="sw_1_1_3_01"></a>
#### 1.1.3.01 Array and ContiguousArray

<a id="sw_1_1_3_02"></a>
#### 1.1.3.02 Dictionary and Set storage behavior

<a id="sw_1_1_3_03"></a>
#### 1.1.3.03 String UTF8View and Unicode boundaries

<a id="sw_1_1_3_04"></a>
#### 1.1.3.04 isKnownUniquelyReferenced(_:)

<a id="sw_1_1_3_05"></a>
#### 1.1.3.05 ManagedBuffer and ManagedBufferPointer

<a id="sw_1_1_3_06"></a>
#### 1.1.3.06 CopyOnWriteBuffer and uniqueness checks [design]

<a id="sw_1_1_4"></a>
### 1.1.4 Generics existentials and resilience

<a id="sw_1_1_4_01"></a>
#### 1.1.4.01 protocol associatedtype and generic constraints

<a id="sw_1_1_4_02"></a>
#### 1.1.4.02 some and any with witness dispatch

<a id="sw_1_1_4_03"></a>
#### 1.1.4.03 @frozen and library evolution

<a id="sw_1_1_4_04"></a>
#### 1.1.4.04 @inlinable and @usableFromInline

<a id="sw_1_1_5"></a>
### 1.1.5 Ownership exclusivity and errors

<a id="sw_1_1_5_01"></a>
#### 1.1.5.01 inout and exclusive access enforcement

<a id="sw_1_1_5_02"></a>
#### 1.1.5.02 borrowing consuming and consume

<a id="sw_1_1_5_03"></a>
#### 1.1.5.03 Copyable and noncopyable types

<a id="sw_1_1_5_04"></a>
#### 1.1.5.04 throws typed throws and Result

<a id="sw_1_1_5_05"></a>
#### 1.1.5.05 defer and deterministic cleanup

<a id="sw_1_1_6"></a>
### 1.1.6 Numeric and byte order contracts

<a id="sw_1_1_6_01"></a>
#### 1.1.6.01 FixedWidthInteger and overflow reporting

<a id="sw_1_1_6_02"></a>
#### 1.1.6.02 bigEndian littleEndian and byteSwapped

<a id="sw_1_1_6_03"></a>
#### 1.1.6.03 Float Double and finite value validation

<a id="sw_1_1_6_04"></a>
#### 1.1.6.04 checked sizes offsets and integer conversions

<a id="sw_1_2"></a>
## 1.2 ARC Internals and Object Lifetimes

<a id="sw_1_2_1"></a>
### 1.2.1 Strong ownership and destruction

<a id="sw_1_2_1_01"></a>
#### 1.2.1.01 class initialization and strong references

<a id="sw_1_2_1_02"></a>
#### 1.2.1.02 deinit and the final release

<a id="sw_1_2_1_03"></a>
#### 1.2.1.03 retain cycles across object graphs

<a id="sw_1_2_1_04"></a>
#### 1.2.1.04 autoreleasepool(invoking:)

<a id="sw_1_2_2"></a>
### 1.2.2 Weak and unowned references

<a id="sw_1_2_2_01"></a>
#### 1.2.2.01 weak references and zeroing behavior

<a id="sw_1_2_2_02"></a>
#### 1.2.2.02 unowned references and lifetime preconditions

<a id="sw_1_2_2_03"></a>
#### 1.2.2.03 unowned unsafe and explicit risk boundaries

<a id="sw_1_2_2_04"></a>
#### 1.2.2.04 closure capture lists and nested task captures

<a id="sw_1_2_3"></a>
### 1.2.3 Runtime representation and diagnostics

<a id="sw_1_2_3_01"></a>
#### 1.2.3.01 heap object headers and metadata pointers

<a id="sw_1_2_3_02"></a>
#### 1.2.3.02 inline reference counts and side tables

<a id="sw_1_2_3_03"></a>
#### 1.2.3.03 swift_retain and swift_release implementation study

<a id="sw_1_2_3_04"></a>
#### 1.2.3.04 weak runtime operations implementation study

<a id="sw_1_2_3_05"></a>
#### 1.2.3.05 Allocations Leaks and Memory Graph diagnostics

<a id="sw_1_2_4"></a>
### 1.2.4 Unmanaged and Core Foundation ownership

<a id="sw_1_2_4_01"></a>
#### 1.2.4.01 Unmanaged.passRetained(_:)

<a id="sw_1_2_4_02"></a>
#### 1.2.4.02 Unmanaged.passUnretained(_:)

<a id="sw_1_2_4_03"></a>
#### 1.2.4.03 takeRetainedValue() and takeUnretainedValue()

<a id="sw_1_2_4_04"></a>
#### 1.2.4.04 toOpaque() and fromOpaque(_:)

<a id="sw_1_2_4_05"></a>
#### 1.2.4.05 CF ownership annotations and allocator pairing

<a id="sw_1_3"></a>
## 1.3 Unsafe Memory Raw Buffers and Lifetime Checked Views

<a id="sw_1_3_1"></a>
### 1.3.1 Typed allocation and initialization state

<a id="sw_1_3_1_01"></a>
#### 1.3.1.01 UnsafePointer<Pointee>

<a id="sw_1_3_1_02"></a>
#### 1.3.1.02 UnsafeMutablePointer.allocate(capacity:)

<a id="sw_1_3_1_03"></a>
#### 1.3.1.03 initialize(to:) and initialize(repeating:count:)

<a id="sw_1_3_1_04"></a>
#### 1.3.1.04 move() deinitialize(count:) and deallocate()

<a id="sw_1_3_2"></a>
### 1.3.2 Raw memory and binding

<a id="sw_1_3_2_01"></a>
#### 1.3.2.01 UnsafeRawPointer and UnsafeMutableRawPointer

<a id="sw_1_3_2_02"></a>
#### 1.3.2.02 load(as:) and loadUnaligned(as:)

<a id="sw_1_3_2_03"></a>
#### 1.3.2.03 storeBytes(of:as:) and copyMemory(from:byteCount:)

<a id="sw_1_3_2_04"></a>
#### 1.3.2.04 bindMemory(to:capacity:) and assumingMemoryBound(to:)

<a id="sw_1_3_2_05"></a>
#### 1.3.2.05 alignment provenance and initialized memory rules

<a id="sw_1_3_3"></a>
### 1.3.3 Buffer views and temporary borrows

<a id="sw_1_3_3_01"></a>
#### 1.3.3.01 UnsafeBufferPointer and UnsafeMutableBufferPointer

<a id="sw_1_3_3_02"></a>
#### 1.3.3.02 UnsafeRawBufferPointer and UnsafeMutableRawBufferPointer

<a id="sw_1_3_3_03"></a>
#### 1.3.3.03 withUnsafePointer(to:_:) and withUnsafeMutablePointer(to:_:)

<a id="sw_1_3_3_04"></a>
#### 1.3.3.04 withUnsafeBytes(of:_:) and withUnsafeMutableBytes(of:_:)

<a id="sw_1_3_3_05"></a>
#### 1.3.3.05 withUnsafeTemporaryAllocation(of:capacity:_:)

<a id="sw_1_3_4"></a>
### 1.3.4 Foundation bytes and C strings

<a id="sw_1_3_4_01"></a>
#### 1.3.4.01 Data.withUnsafeBytes(_:)

<a id="sw_1_3_4_02"></a>
#### 1.3.4.02 Data.withUnsafeMutableBytes(_:)

<a id="sw_1_3_4_03"></a>
#### 1.3.4.03 String.withCString(_:)

<a id="sw_1_3_4_04"></a>
#### 1.3.4.04 String(decoding:as:) and validated UTF8 decoding

<a id="sw_1_3_4_05"></a>
#### 1.3.4.05 pointer escape across await and callback boundaries

<a id="sw_1_3_5"></a>
### 1.3.5 Version gated safe memory facilities

<a id="sw_1_3_5_01"></a>
#### 1.3.5.01 Span and MutableSpan [Swift 6.2+]

<a id="sw_1_3_5_02"></a>
#### 1.3.5.02 RawSpan and MutableRawSpan [Swift 6.2+]

<a id="sw_1_3_5_03"></a>
#### 1.3.5.03 InlineArray [Swift 6.2+]

<a id="sw_1_3_5_04"></a>
#### 1.3.5.04 nonescapable types and lifetime dependencies [Swift 6.2+]

<a id="sw_1_3_5_05"></a>
#### 1.3.5.05 withTemporaryAllocation [Swift 6.4+]

<a id="sw_1_3_5_06"></a>
#### 1.3.5.06 Ref and MutableRef borrowed values [Swift 6.4+]

<a id="sw_1_3_5_07"></a>
#### 1.3.5.07 UniqueBox and UniqueArray ownership [Swift 6.4+]

<a id="sw_1_3_5_08"></a>
#### 1.3.5.08 Iterable and borrowing iteration [Swift 6.4+]

<a id="sw_1_4"></a>
## 1.4 Swift 6 Structured Concurrency and Actor Runtime

<a id="sw_1_4_1"></a>
### 1.4.1 Tasks suspension and cancellation

<a id="sw_1_4_1_01"></a>
#### 1.4.1.01 async await and suspension records

<a id="sw_1_4_1_02"></a>
#### 1.4.1.02 Task.init and Task.detached

<a id="sw_1_4_1_03"></a>
#### 1.4.1.03 Task.cancel() isCancelled and checkCancellation()

<a id="sw_1_4_1_04"></a>
#### 1.4.1.04 withTaskCancellationHandler(operation:onCancel:)

<a id="sw_1_4_1_05"></a>
#### 1.4.1.05 Clock ContinuousClock and Task.sleep(for:)

<a id="sw_1_4_1_06"></a>
#### 1.4.1.06 TaskPriority TaskLocal and task inheritance

<a id="sw_1_4_2"></a>
### 1.4.2 Structured child task lifetimes

<a id="sw_1_4_2_01"></a>
#### 1.4.2.01 async let and scope exit

<a id="sw_1_4_2_02"></a>
#### 1.4.2.02 withTaskGroup(of:returning:body:)

<a id="sw_1_4_2_03"></a>
#### 1.4.2.03 withThrowingTaskGroup(of:returning:body:)

<a id="sw_1_4_2_04"></a>
#### 1.4.2.04 TaskGroup.addTask next and cancelAll

<a id="sw_1_4_2_05"></a>
#### 1.4.2.05 BoundedTaskMap and cooperative work admission [design]

<a id="sw_1_4_3"></a>
### 1.4.3 Actors executors and reentrancy

<a id="sw_1_4_3_01"></a>
#### 1.4.3.01 actor isolation and executor jobs

<a id="sw_1_4_3_02"></a>
#### 1.4.3.02 actor reentrancy across await

<a id="sw_1_4_3_03"></a>
#### 1.4.3.03 @MainActor and MainActor.run

<a id="sw_1_4_3_04"></a>
#### 1.4.3.04 nonisolated isolated and isolated parameters

<a id="sw_1_4_3_05"></a>
#### 1.4.3.05 SerialExecutor and custom executor requirements

<a id="sw_1_4_3_06"></a>
#### 1.4.3.06 ActorTransaction with generation validation [design]

<a id="sw_1_4_4"></a>
### 1.4.4 Sendability and compiler configuration

<a id="sw_1_4_4_01"></a>
#### 1.4.4.01 Sendable and @Sendable closures

<a id="sw_1_4_4_02"></a>
#### 1.4.4.02 sending and region based isolation

<a id="sw_1_4_4_03"></a>
#### 1.4.4.03 @unchecked Sendable audit boundaries

<a id="sw_1_4_4_04"></a>
#### 1.4.4.04 @preconcurrency imports and migration diagnostics

<a id="sw_1_4_4_05"></a>
#### 1.4.4.05 Swift 6 language mode and complete checking

<a id="sw_1_4_4_06"></a>
#### 1.4.4.06 default isolation and @concurrent [Swift 6.2+]

<a id="sw_1_4_5"></a>
### 1.4.5 Continuations and asynchronous sequences

<a id="sw_1_4_5_01"></a>
#### 1.4.5.01 withCheckedContinuation(isolation:function:_:)

<a id="sw_1_4_5_02"></a>
#### 1.4.5.02 withCheckedThrowingContinuation(isolation:function:_:)

<a id="sw_1_4_5_03"></a>
#### 1.4.5.03 AsyncStream and AsyncThrowingStream

<a id="sw_1_4_5_04"></a>
#### 1.4.5.04 Continuation.yield finish and onTermination

<a id="sw_1_4_5_05"></a>
#### 1.4.5.05 OneShotCompletionGate and cancellation races [design]

<a id="sw_1_4_5_06"></a>
#### 1.4.5.06 BoundedEventChannel and overflow policy [design]

<a id="sw_1_4_6"></a>
### 1.4.6 Runtime limits and verification

<a id="sw_1_4_6_01"></a>
#### 1.4.6.01 cooperative thread pool and blocking hazards

<a id="sw_1_4_6_02"></a>
#### 1.4.6.02 Task.yield() and priority inversion diagnostics

<a id="sw_1_4_6_03"></a>
#### 1.4.6.03 withTaskCancellationShield [Swift 6.4+]

<a id="sw_1_4_6_04"></a>
#### 1.4.6.04 asynchronous defer cleanup [Swift 6.4+]

<a id="sw_1_4_6_05"></a>
#### 1.4.6.05 Swift Testing XCTest and deterministic clocks

<a id="sw_1_4_6_06"></a>
#### 1.4.6.06 Thread Sanitizer and actor race diagnostics

<a id="sw_02"></a>
# Pillar 02 Native App Architecture and UI Engineering

<a id="sw_2_1"></a>
## 2.1 App Scene and Background Lifecycle

<a id="sw_2_1_1"></a>
### 2.1.1 Launch construction and dependency ownership

<a id="sw_2_1_1_01"></a>
#### 2.1.1.01 @main App and Scene

<a id="sw_2_1_1_02"></a>
#### 2.1.1.02 WindowGroup and scene identity

<a id="sw_2_1_1_03"></a>
#### 2.1.1.03 UIApplicationDelegateAdaptor [iOS]

<a id="sw_2_1_1_04"></a>
#### 2.1.1.04 NSApplicationDelegateAdaptor [macOS]

<a id="sw_2_1_1_05"></a>
#### 2.1.1.05 AppCompositionRoot and launch dependency graph [design]

<a id="sw_2_1_2"></a>
### 2.1.2 Scene transitions and restoration

<a id="sw_2_1_2_01"></a>
#### 2.1.2.01 ScenePhase and scenePhase environment

<a id="sw_2_1_2_02"></a>
#### 2.1.2.02 task(id:priority:_:) and view cancellation

<a id="sw_2_1_2_03"></a>
#### 2.1.2.03 onChange(of:initial:_:) and lifecycle ordering

<a id="sw_2_1_2_04"></a>
#### 2.1.2.04 SceneStorage and per window restoration

<a id="sw_2_1_2_05"></a>
#### 2.1.2.05 SceneSessionCoordinator and reconnect policy [design]

<a id="sw_2_1_3"></a>
### 2.1.3 Background work and suspension

<a id="sw_2_1_3_01"></a>
#### 2.1.3.01 BGTaskScheduler.register and submit [iOS]

<a id="sw_2_1_3_02"></a>
#### 2.1.3.02 BGAppRefreshTask and BGProcessingTask [iOS]

<a id="sw_2_1_3_03"></a>
#### 2.1.3.03 BGTask.expirationHandler and setTaskCompleted [iOS]

<a id="sw_2_1_3_04"></a>
#### 2.1.3.04 UIApplication.beginBackgroundTask and endBackgroundTask [iOS]

<a id="sw_2_1_3_05"></a>
#### 2.1.3.05 BGContinuedProcessingTask availability and limits [SDK gated]

<a id="sw_2_1_4"></a>
### 2.1.4 Desktop helpers and launch observability

<a id="sw_2_1_4_01"></a>
#### 2.1.4.01 SMAppService and login item registration [macOS]

<a id="sw_2_1_4_02"></a>
#### 2.1.4.02 Logger and OSSignposter

<a id="sw_2_1_4_03"></a>
#### 2.1.4.03 MetricKit launch and resource diagnostics [SDK gated]

<a id="sw_2_1_4_04"></a>
#### 2.1.4.04 LaunchPhaseTrace and startup budget [design]

<a id="sw_2_2"></a>
## 2.2 Declarative UI State and Observation

<a id="sw_2_2_1"></a>
### 2.2.1 Observable model ownership

<a id="sw_2_2_1_01"></a>
#### 2.2.1.01 @Observable and @ObservationIgnored

<a id="sw_2_2_1_02"></a>
#### 2.2.1.02 @State and observable reference ownership

<a id="sw_2_2_1_03"></a>
#### 2.2.1.03 @Bindable and projected bindings

<a id="sw_2_2_1_04"></a>
#### 2.2.1.04 @Environment and environment(_:)

<a id="sw_2_2_1_05"></a>
#### 2.2.1.05 Binding get set and transaction

<a id="sw_2_2_2"></a>
### 2.2.2 Identity invalidation and transactions

<a id="sw_2_2_2_01"></a>
#### 2.2.2.01 View.body and dependency tracking

<a id="sw_2_2_2_02"></a>
#### 2.2.2.02 ForEach id and stable collection identity

<a id="sw_2_2_2_03"></a>
#### 2.2.2.03 EquatableView and equatable()

<a id="sw_2_2_2_04"></a>
#### 2.2.2.04 Transaction withAnimation and animation(_:value:)

<a id="sw_2_2_2_05"></a>
#### 2.2.2.05 RenderState and immutable view snapshots [design]

<a id="sw_2_2_3"></a>
### 2.2.3 Actor isolated app state

<a id="sw_2_2_3_01"></a>
#### 2.2.3.01 MainActorStore and explicit state transitions [design]

<a id="sw_2_2_3_02"></a>
#### 2.2.3.02 LoadState and cancellation aware requests [design]

<a id="sw_2_2_3_03"></a>
#### 2.2.3.03 GenerationToken and stale response rejection [design]

<a id="sw_2_2_3_04"></a>
#### 2.2.3.04 StateReducer and side effect boundaries [design]

<a id="sw_2_2_4"></a>
### 2.2.4 Compatibility and state testing

<a id="sw_2_2_4_01"></a>
#### 2.2.4.01 ObservableObject @Published and @StateObject

<a id="sw_2_2_4_02"></a>
#### 2.2.4.02 @ObservedObject and @EnvironmentObject

<a id="sw_2_2_4_03"></a>
#### 2.2.4.03 withObservationTracking(_:onChange:)

<a id="sw_2_2_4_04"></a>
#### 2.2.4.04 ObservationContractTests and update counts [design]

<a id="sw_2_3"></a>
## 2.3 Modular Architecture Navigation and Deep Links

<a id="sw_2_3_1"></a>
### 2.3.1 Package and dependency boundaries

<a id="sw_2_3_1_01"></a>
#### 2.3.1.01 Domain Application Infrastructure and UI modules [design]

<a id="sw_2_3_1_02"></a>
#### 2.3.1.02 Repository protocols and dependency injection [design]

<a id="sw_2_3_1_03"></a>
#### 2.3.1.03 MVVM model lifetime and coordinator ownership [design]

<a id="sw_2_3_1_04"></a>
#### 2.3.1.04 UseCase and transport independent errors [design]

<a id="sw_2_3_2"></a>
### 2.3.2 Typed navigation and presentation

<a id="sw_2_3_2_01"></a>
#### 2.3.2.01 NavigationStack and NavigationPath

<a id="sw_2_3_2_02"></a>
#### 2.3.2.02 navigationDestination(for:destination:)

<a id="sw_2_3_2_03"></a>
#### 2.3.2.03 sheet(item:onDismiss:content:) and presentation identity

<a id="sw_2_3_2_04"></a>
#### 2.3.2.04 openWindow and desktop scene routing [macOS]

<a id="sw_2_3_2_05"></a>
#### 2.3.2.05 Route enum and NavigationCoordinator [design]

<a id="sw_2_3_3"></a>
### 2.3.3 External routes and authentication redirects

<a id="sw_2_3_3_01"></a>
#### 2.3.3.01 URLComponents and URLQueryItem

<a id="sw_2_3_3_02"></a>
#### 2.3.3.02 onOpenURL(perform:)

<a id="sw_2_3_3_03"></a>
#### 2.3.3.03 NSUserActivity and universal links

<a id="sw_2_3_3_04"></a>
#### 2.3.3.04 DeepLinkParser and allowlisted routes [design]

<a id="sw_2_3_3_05"></a>
#### 2.3.3.05 PendingRoute and authenticated navigation [design]

<a id="sw_2_3_4"></a>
### 2.3.4 Restoration and architectural tests

<a id="sw_2_3_4_01"></a>
#### 2.3.4.01 NavigationPath.CodableRepresentation

<a id="sw_2_3_4_02"></a>
#### 2.3.4.02 RouteMigration and restoration versioning [design]

<a id="sw_2_3_4_03"></a>
#### 2.3.4.03 NavigationContractTests and malformed URLs [design]

<a id="sw_2_3_4_04"></a>
#### 2.3.4.04 ModuleDependencyTests and preview fixtures [design]

<a id="sw_2_4"></a>
## 2.4 Rendering Performance Metal and Native View Bridges

<a id="sw_2_4_1"></a>
### 2.4.1 SwiftUI rendering surfaces

<a id="sw_2_4_1_01"></a>
#### 2.4.1.01 Canvas and GraphicsContext

<a id="sw_2_4_1_02"></a>
#### 2.4.1.02 TimelineView and animation schedules

<a id="sw_2_4_1_03"></a>
#### 2.4.1.03 drawingGroup and compositingGroup

<a id="sw_2_4_1_04"></a>
#### 2.4.1.04 DirtyRegionPolicy and update coalescing [design]

<a id="sw_2_4_2"></a>
### 2.4.2 Metal rendering ownership

<a id="sw_2_4_2_01"></a>
#### 2.4.2.01 MTLCreateSystemDefaultDevice()

<a id="sw_2_4_2_02"></a>
#### 2.4.2.02 MTKView and MTKViewDelegate

<a id="sw_2_4_2_03"></a>
#### 2.4.2.03 MTLBuffer storage modes and CPU visibility

<a id="sw_2_4_2_04"></a>
#### 2.4.2.04 MTLCommandQueue and MTLCommandBuffer completion

<a id="sw_2_4_2_05"></a>
#### 2.4.2.05 FrameResources and bounded frames in flight [design]

<a id="sw_2_4_3"></a>
### 2.4.3 UIKit and AppKit integration

<a id="sw_2_4_3_01"></a>
#### 2.4.3.01 UIViewRepresentable and makeCoordinator() [iOS]

<a id="sw_2_4_3_02"></a>
#### 2.4.3.02 UIViewControllerRepresentable [iOS]

<a id="sw_2_4_3_03"></a>
#### 2.4.3.03 NSViewRepresentable [macOS]

<a id="sw_2_4_3_04"></a>
#### 2.4.3.04 NSViewControllerRepresentable [macOS]

<a id="sw_2_4_3_05"></a>
#### 2.4.3.05 update dismantle and delegate ownership

<a id="sw_2_4_4"></a>
### 2.4.4 Responsiveness and accessibility verification

<a id="sw_2_4_4_01"></a>
#### 2.4.4.01 Instruments Time Profiler and animation hitches

<a id="sw_2_4_4_02"></a>
#### 2.4.4.02 os_signpost event correlation

<a id="sw_2_4_4_03"></a>
#### 2.4.4.03 accessibility labels Dynamic Type and reduced motion

<a id="sw_2_4_4_04"></a>
#### 2.4.4.04 RenderPerformanceTests and native bridge teardown [design]

<a id="sw_2_5"></a>
## 2.5 Persistence SQLite and Secure Storage

<a id="sw_2_5_1"></a>
### 2.5.1 SwiftData model and context ownership

<a id="sw_2_5_1_01"></a>
#### 2.5.1.01 @Model and model identity

<a id="sw_2_5_1_02"></a>
#### 2.5.1.02 ModelContainer and ModelConfiguration

<a id="sw_2_5_1_03"></a>
#### 2.5.1.03 ModelContext fetch insert delete and save

<a id="sw_2_5_1_04"></a>
#### 2.5.1.04 @Query FetchDescriptor and Predicate

<a id="sw_2_5_1_05"></a>
#### 2.5.1.05 @ModelActor and background persistence

<a id="sw_2_5_2"></a>
### 2.5.2 SQLite connection and statement lifecycle

<a id="sw_2_5_2_01"></a>
#### 2.5.2.01 sqlite3_open_v2 and sqlite3_close_v2

<a id="sw_2_5_2_02"></a>
#### 2.5.2.02 sqlite3_prepare_v3 and sqlite3_finalize

<a id="sw_2_5_2_03"></a>
#### 2.5.2.03 sqlite3_bind functions and SQLITE_TRANSIENT

<a id="sw_2_5_2_04"></a>
#### 2.5.2.04 sqlite3_step and sqlite3_column functions

<a id="sw_2_5_2_05"></a>
#### 2.5.2.05 sqlite3_reset and sqlite3_clear_bindings

<a id="sw_2_5_3"></a>
### 2.5.3 Transactions schema and contention

<a id="sw_2_5_3_01"></a>
#### 2.5.3.01 sqlite3_exec and transaction boundaries

<a id="sw_2_5_3_02"></a>
#### 2.5.3.02 sqlite3_busy_timeout and cancellation

<a id="sw_2_5_3_03"></a>
#### 2.5.3.03 WAL journaling checkpointing and durability

<a id="sw_2_5_3_04"></a>
#### 2.5.3.04 VersionedSchema and SchemaMigrationPlan

<a id="sw_2_5_3_05"></a>
#### 2.5.3.05 MigrationFixtureTests and rollback recovery [design]

<a id="sw_2_5_4"></a>
### 2.5.4 Keychain ownership and access control

<a id="sw_2_5_4_01"></a>
#### 2.5.4.01 SecItemAdd and SecItemCopyMatching

<a id="sw_2_5_4_02"></a>
#### 2.5.4.02 SecItemUpdate and SecItemDelete

<a id="sw_2_5_4_03"></a>
#### 2.5.4.03 kSecAttrAccessible and access groups

<a id="sw_2_5_4_04"></a>
#### 2.5.4.04 SecAccessControlCreateWithFlags

<a id="sw_2_5_4_05"></a>
#### 2.5.4.05 KeychainTokenStore and typed status errors [design]

<a id="sw_2_5_5"></a>
### 2.5.5 Files and persistent data protection

<a id="sw_2_5_5_01"></a>
#### 2.5.5.01 FileManager container URLs and app groups

<a id="sw_2_5_5_02"></a>
#### 2.5.5.02 Data.write(to:options:) and atomic replacement

<a id="sw_2_5_5_03"></a>
#### 2.5.5.03 file protection classes and backup exclusion

<a id="sw_2_5_5_04"></a>
#### 2.5.5.04 PersistenceContractTests and secret redaction [design]

<a id="sw_03"></a>
# Pillar 03 Remote Server Integration and Network Layer Architecture

<a id="sw_3_1"></a>
## 3.1 HTTP REST Client Engine and Request Lifecycles

<a id="sw_3_1_1"></a>
### 3.1.1 Requests sessions and transfer ownership

<a id="sw_3_1_1_01"></a>
#### 3.1.1.01 URLRequest headers body and HTTP method

<a id="sw_3_1_1_02"></a>
#### 3.1.1.02 URLSessionConfiguration default ephemeral and background

<a id="sw_3_1_1_03"></a>
#### 3.1.1.03 URLSession.data(for:delegate:)

<a id="sw_3_1_1_04"></a>
#### 3.1.1.04 URLSession.upload(for:from:delegate:)

<a id="sw_3_1_1_05"></a>
#### 3.1.1.05 URLSession.download(for:delegate:)

<a id="sw_3_1_2"></a>
### 3.1.2 Response contracts and caching

<a id="sw_3_1_2_01"></a>
#### 3.1.2.01 HTTPURLResponse and bounded status handling

<a id="sw_3_1_2_02"></a>
#### 3.1.2.02 URLCache and cache policy

<a id="sw_3_1_2_03"></a>
#### 3.1.2.03 URLSessionDelegate redirect and challenge hooks

<a id="sw_3_1_2_04"></a>
#### 3.1.2.04 URLSessionTaskMetrics and transaction timings

<a id="sw_3_1_2_05"></a>
#### 3.1.2.05 HTTPClient and typed endpoint definitions [design]

<a id="sw_3_1_3"></a>
### 3.1.3 Retries deadlines and cancellation

<a id="sw_3_1_3_01"></a>
#### 3.1.3.01 RetryPolicy and idempotency classification [design]

<a id="sw_3_1_3_02"></a>
#### 3.1.3.02 RetryAfterParser and jittered backoff [design]

<a id="sw_3_1_3_03"></a>
#### 3.1.3.03 RequestBudget and end to end deadlines [design]

<a id="sw_3_1_3_04"></a>
#### 3.1.3.04 IdempotencyKey and replayable upload bodies [design]

<a id="sw_3_1_3_05"></a>
#### 3.1.3.05 RateLimiterActor and bounded admission [design]

<a id="sw_3_1_4"></a>
### 3.1.4 Deterministic transport verification

<a id="sw_3_1_4_01"></a>
#### 3.1.4.01 URLProtocol canInit canonicalRequest startLoading stopLoading

<a id="sw_3_1_4_02"></a>
#### 3.1.4.02 URLSessionConfiguration.protocolClasses

<a id="sw_3_1_4_03"></a>
#### 3.1.4.03 ScriptedHTTPTransport and virtual clock [design]

<a id="sw_3_1_4_04"></a>
#### 3.1.4.04 HTTPContractTests including cancellation and redirects [design]

<a id="sw_3_2"></a>
## 3.2 Serialization Codable Protobuf and Binary Payloads

<a id="sw_3_2_1"></a>
### 3.2.1 Codable construction and schema errors

<a id="sw_3_2_1_01"></a>
#### 3.2.1.01 Encodable Decodable and Codable

<a id="sw_3_2_1_02"></a>
#### 3.2.1.02 CodingKeys and keyed containers

<a id="sw_3_2_1_03"></a>
#### 3.2.1.03 UnkeyedDecodingContainer and single value containers

<a id="sw_3_2_1_04"></a>
#### 3.2.1.04 DecodingError and codingPath

<a id="sw_3_2_1_05"></a>
#### 3.2.1.05 JSONEncoder and JSONDecoder strategies

<a id="sw_3_2_2"></a>
### 3.2.2 Wire compatibility and resource budgets

<a id="sw_3_2_2_01"></a>
#### 3.2.2.01 VersionedEnvelope and unknown field policy [design]

<a id="sw_3_2_2_02"></a>
#### 3.2.2.02 BoundedDecoder and nesting limits [design]

<a id="sw_3_2_2_03"></a>
#### 3.2.2.03 NumericWireContract and integer precision [design]

<a id="sw_3_2_2_04"></a>
#### 3.2.2.04 DateWireContract and canonical timestamp handling [design]

<a id="sw_3_2_3"></a>
### 3.2.3 Protocol Buffers and generated messages

<a id="sw_3_2_3_01"></a>
#### 3.2.3.01 SwiftProtobuf.Message

<a id="sw_3_2_3_02"></a>
#### 3.2.3.02 serializedData() and init(serializedBytes:)

<a id="sw_3_2_3_03"></a>
#### 3.2.3.03 proto field numbers wire types and varints

<a id="sw_3_2_3_04"></a>
#### 3.2.3.04 oneof unknown fields and schema evolution

<a id="sw_3_2_3_05"></a>
#### 3.2.3.05 ProtobufRoundTripTests and golden vectors [design]

<a id="sw_3_2_4"></a>
### 3.2.4 Binary encoding without layout assumptions

<a id="sw_3_2_4_01"></a>
#### 3.2.4.01 ByteCursor and checked range arithmetic [design]

<a id="sw_3_2_4_02"></a>
#### 3.2.4.02 BigEndianCodec and unaligned fields [design]

<a id="sw_3_2_4_03"></a>
#### 3.2.4.03 UTF8FieldValidator and bounded strings [design]

<a id="sw_3_2_4_04"></a>
#### 3.2.4.04 BinaryGoldenTests and cross language fixtures [design]

<a id="sw_3_3"></a>
## 3.3 WebSockets SSE and gRPC Streaming

<a id="sw_3_3_1"></a>
### 3.3.1 WebSocket task lifecycle

<a id="sw_3_3_1_01"></a>
#### 3.3.1.01 URLSession.webSocketTask(with:)

<a id="sw_3_3_1_02"></a>
#### 3.3.1.02 URLSessionWebSocketTask.Message

<a id="sw_3_3_1_03"></a>
#### 3.3.1.03 URLSessionWebSocketTask.send and receive

<a id="sw_3_3_1_04"></a>
#### 3.3.1.04 sendPing(pongReceiveHandler:)

<a id="sw_3_3_1_05"></a>
#### 3.3.1.05 cancel(with:reason:) and close codes

<a id="sw_3_3_2"></a>
### 3.3.2 Server sent event framing

<a id="sw_3_3_2_01"></a>
#### 3.3.2.01 URLSession.bytes(for:delegate:)

<a id="sw_3_3_2_02"></a>
#### 3.3.2.02 URLSession.AsyncBytes and lines

<a id="sw_3_3_2_03"></a>
#### 3.3.2.03 SSEDecoder with incremental UTF8 framing [design]

<a id="sw_3_3_2_04"></a>
#### 3.3.2.04 SSEReconnectState and Last Event ID [design]

<a id="sw_3_3_2_05"></a>
#### 3.3.2.05 SSEFramingTests with every byte split [design]

<a id="sw_3_3_3"></a>
### 3.3.3 gRPC Swift transport and generated clients

<a id="sw_3_3_3_01"></a>
#### 3.3.3.01 GRPCClient and connection lifecycle [Package pinned]

<a id="sw_3_3_3_02"></a>
#### 3.3.3.02 HTTP2ClientTransport.Posix [Package pinned]

<a id="sw_3_3_3_03"></a>
#### 3.3.3.03 SwiftProtobuf generated RPC messages [Package pinned]

<a id="sw_3_3_3_04"></a>
#### 3.3.3.04 RPCError status metadata and deadlines [Package pinned]

<a id="sw_3_3_3_05"></a>
#### 3.3.3.05 GRPCStreamingAdapter and cancellation propagation [design]

<a id="sw_3_3_4"></a>
### 3.3.4 Application stream ownership

<a id="sw_3_3_4_01"></a>
#### 3.3.4.01 TransportHub actor and reconnect state [design]

<a id="sw_3_3_4_02"></a>
#### 3.3.4.02 NWPathMonitor and path update limitations

<a id="sw_3_3_4_03"></a>
#### 3.3.4.03 StreamBudget and bounded buffering [design]

<a id="sw_3_3_4_04"></a>
#### 3.3.4.04 StreamSubscription and deterministic termination [design]

<a id="sw_3_3_4_05"></a>
#### 3.3.4.05 StreamContractTests and slow consumer behavior [design]

<a id="sw_3_4"></a>
## 3.4 TLS Transport Security and Authentication

<a id="sw_3_4_1"></a>
### 3.4.1 System trust and optional pinning

<a id="sw_3_4_1_01"></a>
#### 3.4.1.01 URLSessionDelegate authentication challenges

<a id="sw_3_4_1_02"></a>
#### 3.4.1.02 SecTrustEvaluateWithError

<a id="sw_3_4_1_03"></a>
#### 3.4.1.03 SecCertificateCopyData and SecKeyCopyExternalRepresentation

<a id="sw_3_4_1_04"></a>
#### 3.4.1.04 PinSet and key rotation overlap [design]

<a id="sw_3_4_1_05"></a>
#### 3.4.1.05 TrustEvaluationTests and expiry fixtures [design]

<a id="sw_3_4_2"></a>
### 3.4.2 App Transport Security and local exceptions

<a id="sw_3_4_2_01"></a>
#### 3.4.2.01 NSAppTransportSecurity configuration

<a id="sw_3_4_2_02"></a>
#### 3.4.2.02 NSAllowsLocalNetworking and scoped exceptions

<a id="sw_3_4_2_03"></a>
#### 3.4.2.03 Network.framework NWProtocolTLS.Options

<a id="sw_3_4_2_04"></a>
#### 3.4.2.04 TLS hostname validation and trust failure propagation

<a id="sw_3_4_3"></a>
### 3.4.3 OAuth login and token refresh

<a id="sw_3_4_3_01"></a>
#### 3.4.3.01 ASWebAuthenticationSession and callback handling

<a id="sw_3_4_3_02"></a>
#### 3.4.3.02 PKCEGenerator and state nonce validation [design]

<a id="sw_3_4_3_03"></a>
#### 3.4.3.03 SecRandomCopyBytes and bounded random material

<a id="sw_3_4_3_04"></a>
#### 3.4.3.04 CryptoKit.SHA256 and PKCE challenge encoding

<a id="sw_3_4_3_05"></a>
#### 3.4.3.05 TokenRefreshActor and single flight refresh [design]

<a id="sw_3_4_3_06"></a>
#### 3.4.3.06 AuthenticatedClient and one retry after refresh [design]

<a id="sw_3_4_3_07"></a>
#### 3.4.3.07 CredentialStore and refresh token lifecycle [design]

<a id="sw_3_4_4"></a>
### 3.4.4 JWT boundaries and diagnostics

<a id="sw_3_4_4_01"></a>
#### 3.4.4.01 JWTClaims and untrusted decoding boundaries [design]

<a id="sw_3_4_4_02"></a>
#### 3.4.4.02 ServerValidationContract for signature issuer audience and expiry [design]

<a id="sw_3_4_4_03"></a>
#### 3.4.4.03 AuthFailureClassifier and logout transitions [design]

<a id="sw_3_4_4_04"></a>
#### 3.4.4.04 NetworkLogRedactor and private diagnostics [design]

<a id="sw_3_4_4_05"></a>
#### 3.4.4.05 AuthenticationRaceTests and refresh cancellation [design]

<a id="sw_04"></a>
# Pillar 04 Local C and C++ Servers IPC and Loopback Networking

<a id="sw_4_1"></a>
## 4.1 Local C and C++ Microserver Design

<a id="sw_4_1_1"></a>
### 4.1.1 Socket construction and loopback binding

<a id="sw_4_1_1_01"></a>
#### 4.1.1.01 socket bind listen and getsockname

<a id="sw_4_1_1_02"></a>
#### 4.1.1.02 sockaddr_in and explicit 127.0.0.1 binding

<a id="sw_4_1_1_03"></a>
#### 4.1.1.03 accept and descriptor ownership

<a id="sw_4_1_1_04"></a>
#### 4.1.1.04 fcntl O_NONBLOCK and FD_CLOEXEC

<a id="sw_4_1_1_05"></a>
#### 4.1.1.05 setsockopt SO_NOSIGPIPE and MSG_NOSIGNAL [Platform gated]

<a id="sw_4_1_2"></a>
### 4.1.2 Kernel readiness and bounded connection state

<a id="sw_4_1_2_01"></a>
#### 4.1.2.01 kqueue and kevent [Darwin]

<a id="sw_4_1_2_02"></a>
#### 4.1.2.02 epoll_create1 epoll_ctl and epoll_wait [Linux backend only]

<a id="sw_4_1_2_03"></a>
#### 4.1.2.03 recv send short transfers EINTR and EAGAIN

<a id="sw_4_1_2_04"></a>
#### 4.1.2.04 ConnectionTable and per connection budgets [design]

<a id="sw_4_1_2_05"></a>
#### 4.1.2.05 GracefulShutdown and listener retirement [design]

<a id="sw_4_1_3"></a>
### 4.1.3 HTTP parsing and WebSocket upgrade

<a id="sw_4_1_3_01"></a>
#### 4.1.3.01 HTTP1Parser and bounded header scanning [design]

<a id="sw_4_1_3_02"></a>
#### 4.1.3.02 ContentLengthPolicy and transfer encoding validation [design]

<a id="sw_4_1_3_03"></a>
#### 4.1.3.03 HTTPRouter and framed response writer [design]

<a id="sw_4_1_3_04"></a>
#### 4.1.3.04 WebSocketHandshake and RFC 6455 masking [design]

<a id="sw_4_1_3_05"></a>
#### 4.1.3.05 WebSocketFrameDecoder and control frame rules [design]

<a id="sw_4_1_4"></a>
### 4.1.4 Discovery authorization and Swift access

<a id="sw_4_1_4_01"></a>
#### 4.1.4.01 NWConnection NWEndpoint and NWParameters

<a id="sw_4_1_4_02"></a>
#### 4.1.4.02 NWConnection.start(queue:) and cancel()

<a id="sw_4_1_4_03"></a>
#### 4.1.4.03 NWConnection.send(content:completion:)

<a id="sw_4_1_4_04"></a>
#### 4.1.4.04 NWConnection.receive minimum and maximum lengths

<a id="sw_4_1_4_05"></a>
#### 4.1.4.05 NWListener lifecycle and listener states

<a id="sw_4_1_4_06"></a>
#### 4.1.4.06 LaunchCapability and authenticated loopback requests [design]

<a id="sw_4_1_4_07"></a>
#### 4.1.4.07 ReadinessHandshake and ephemeral port discovery [design]

<a id="sw_4_1_4_08"></a>
#### 4.1.4.08 LocalServerIntegrationTests and slow clients [design]

<a id="sw_4_2"></a>
## 4.2 Unix Sockets FIFOs Shared Memory and XPC

<a id="sw_4_2_1"></a>
### 4.2.1 Unix domain socket endpoints

<a id="sw_4_2_1_01"></a>
#### 4.2.1.01 AF_UNIX sockaddr_un and socketpair

<a id="sw_4_2_1_02"></a>
#### 4.2.1.02 Darwin sun_len and pathname limits

<a id="sw_4_2_1_03"></a>
#### 4.2.1.03 chmod umask and endpoint cleanup

<a id="sw_4_2_1_04"></a>
#### 4.2.1.04 getpeereid and peer credential validation [Darwin]

<a id="sw_4_2_1_05"></a>
#### 4.2.1.05 UnixSocketTransport and app group placement [design]

<a id="sw_4_2_2"></a>
### 4.2.2 Named pipes and FIFO semantics

<a id="sw_4_2_2_01"></a>
#### 4.2.2.01 mkfifo and open O_NONBLOCK

<a id="sw_4_2_2_02"></a>
#### 4.2.2.02 FIFO reader writer ordering and EOF

<a id="sw_4_2_2_03"></a>
#### 4.2.2.03 poll and DispatchSource read readiness

<a id="sw_4_2_2_04"></a>
#### 4.2.2.04 SIGPIPE policy and broken peer handling

<a id="sw_4_2_2_05"></a>
#### 4.2.2.05 FIFOTransport and owned path removal [design]

<a id="sw_4_2_3"></a>
### 4.2.3 Shared memory mapping lifecycle

<a id="sw_4_2_3_01"></a>
#### 4.2.3.01 shm_open ftruncate and descriptor ownership

<a id="sw_4_2_3_02"></a>
#### 4.2.3.02 mmap protections flags and MAP_FAILED

<a id="sw_4_2_3_03"></a>
#### 4.2.3.03 munmap close and shm_unlink

<a id="sw_4_2_3_04"></a>
#### 4.2.3.04 SharedMemoryHeader and cross process layout [design]

<a id="sw_4_2_3_05"></a>
#### 4.2.3.05 SharedMemorySyncContract and capability probing [design]

<a id="sw_4_2_4"></a>
### 4.2.4 App sandbox and supported service boundaries

<a id="sw_4_2_4_01"></a>
#### 4.2.4.01 app group containers and entitlement checks

<a id="sw_4_2_4_02"></a>
#### 4.2.4.02 NSXPCConnection NSXPCInterface and exported objects [macOS service design]

<a id="sw_4_2_4_03"></a>
#### 4.2.4.03 XPC interruption invalidation and allowed classes [macOS service design]

<a id="sw_4_2_4_04"></a>
#### 4.2.4.04 IPCTransportSelector and iOS capability limits [design]

<a id="sw_4_2_4_05"></a>
#### 4.2.4.05 IPCLifecycleTests and suspended peer recovery [design]

<a id="sw_4_3"></a>
## 4.3 Subprocess Lifecycle and Native Binary Supervision

<a id="sw_4_3_1"></a>
### 4.3.1 Foundation process construction

<a id="sw_4_3_1_01"></a>
#### 4.3.1.01 Process executableURL and arguments [macOS chapter scope]

<a id="sw_4_3_1_02"></a>
#### 4.3.1.02 Process environment and currentDirectoryURL [macOS chapter scope]

<a id="sw_4_3_1_03"></a>
#### 4.3.1.03 Process.run() and launch errors [macOS chapter scope]

<a id="sw_4_3_1_04"></a>
#### 4.3.1.04 Bundle executable location and embedded helper lookup [macOS]

<a id="sw_4_3_1_05"></a>
#### 4.3.1.05 sandbox inheritance and helper entitlements [macOS]

<a id="sw_4_3_2"></a>
### 4.3.2 Termination supervision and cancellation

<a id="sw_4_3_2_01"></a>
#### 4.3.2.01 Process.terminationHandler [macOS chapter scope]

<a id="sw_4_3_2_02"></a>
#### 4.3.2.02 terminationStatus and terminationReason [macOS chapter scope]

<a id="sw_4_3_2_03"></a>
#### 4.3.2.03 interrupt terminate and escalation policy [macOS chapter scope]

<a id="sw_4_3_2_04"></a>
#### 4.3.2.04 waitpid kill and process groups [POSIX host gated]

<a id="sw_4_3_2_05"></a>
#### 4.3.2.05 ProcessSupervisor and exactly one terminal result [design]

<a id="sw_4_3_3"></a>
### 4.3.3 Readiness and application ownership

<a id="sw_4_3_3_01"></a>
#### 4.3.3.01 BackendLaunchSpec and explicit argument vectors [design]

<a id="sw_4_3_3_02"></a>
#### 4.3.3.02 BackendReadinessProbe and startup timeout [design]

<a id="sw_4_3_3_03"></a>
#### 4.3.3.03 BackendLease and app termination cleanup [design]

<a id="sw_4_3_3_04"></a>
#### 4.3.3.04 BackendRestartPolicy and crash loop limits [design]

<a id="sw_4_3_3_05"></a>
#### 4.3.3.05 iOS EmbeddedBackend alternative to child processes [design]

<a id="sw_4_3_4"></a>
### 4.3.4 Alternative process APIs and verification

<a id="sw_4_3_4_01"></a>
#### 4.3.4.01 posix_spawn and posix_spawn_file_actions [macOS backend scope]

<a id="sw_4_3_4_02"></a>
#### 4.3.4.02 Subprocess.run and bounded output [Optional package pinned]

<a id="sw_4_3_4_03"></a>
#### 4.3.4.03 code signing validation and executable provenance [macOS]

<a id="sw_4_3_4_04"></a>
#### 4.3.4.04 ProcessFixtureTests for launch exit cancel and crash [design]

<a id="sw_4_4"></a>
## 4.4 Standard Stream Redirection and Asynchronous Readers

<a id="sw_4_4_1"></a>
### 4.4.1 Pipe and file handle ownership

<a id="sw_4_4_1_01"></a>
#### 4.4.1.01 Pipe fileHandleForReading and fileHandleForWriting

<a id="sw_4_4_1_02"></a>
#### 4.4.1.02 Process standardInput standardOutput and standardError [macOS chapter scope]

<a id="sw_4_4_1_03"></a>
#### 4.4.1.03 FileHandle.readabilityHandler

<a id="sw_4_4_1_04"></a>
#### 4.4.1.04 FileHandle.read(upToCount:) and write(contentsOf:)

<a id="sw_4_4_1_05"></a>
#### 4.4.1.05 FileHandle.close() and half close semantics

<a id="sw_4_4_2"></a>
### 4.4.2 Nonblocking native reads

<a id="sw_4_4_2_01"></a>
#### 4.4.2.01 read write and bounded retry loops

<a id="sw_4_4_2_02"></a>
#### 4.4.2.02 DispatchSource.makeReadSource

<a id="sw_4_4_2_03"></a>
#### 4.4.2.03 DispatchSource cancellation and descriptor close ordering

<a id="sw_4_4_2_04"></a>
#### 4.4.2.04 AsyncPipeReader and serialized descriptor ownership [design]

<a id="sw_4_4_2_05"></a>
#### 4.4.2.05 AsyncStdinWriter and high water limits [design]

<a id="sw_4_4_3"></a>
### 4.4.3 Stream decoding and flow control

<a id="sw_4_4_3_01"></a>
#### 4.4.3.01 IncrementalUTF8Decoder and split code points [design]

<a id="sw_4_4_3_02"></a>
#### 4.4.3.02 LineFramer and binary safe capture [design]

<a id="sw_4_4_3_03"></a>
#### 4.4.3.03 OutputCapture and independent stdout stderr budgets [design]

<a id="sw_4_4_3_04"></a>
#### 4.4.3.04 StreamBackpressure and cancellation aware drain [design]

<a id="sw_4_4_3_05"></a>
#### 4.4.3.05 ExitAndEOFJoin and independent completion races [design]

<a id="sw_4_4_4"></a>
### 4.4.4 Deadlock and lifecycle verification

<a id="sw_4_4_4_01"></a>
#### 4.4.4.01 DualPipeFloodFixture and concurrent drains [design]

<a id="sw_4_4_4_02"></a>
#### 4.4.4.02 ChildWaitAdapter and blocking isolation [design]

<a id="sw_4_4_4_03"></a>
#### 4.4.4.03 PipeCancellationTests and late callbacks [design]

<a id="sw_4_4_4_04"></a>
#### 4.4.4.04 PipeMetrics and buffer accounting [design]

<a id="sw_4_5"></a>
## 4.5 Binary Framing Ring Buffers and Real Time UI Streams

<a id="sw_4_5_1"></a>
### 4.5.1 Protocol envelope and size validation

<a id="sw_4_5_1_01"></a>
#### 4.5.1.01 FrameHeader with version kind length and sequence [design]

<a id="sw_4_5_1_02"></a>
#### 4.5.1.02 LengthPrefixCodec and maximum payload budget [design]

<a id="sw_4_5_1_03"></a>
#### 4.5.1.03 FrameDecoder and partial prefix state [design]

<a id="sw_4_5_1_04"></a>
#### 4.5.1.04 ChecksumPolicy versus authenticated integrity [design]

<a id="sw_4_5_1_05"></a>
#### 4.5.1.05 ProtocolNegotiation and incompatible version errors [design]

<a id="sw_4_5_2"></a>
### 4.5.2 Ring buffer storage and synchronization

<a id="sw_4_5_2_01"></a>
#### 4.5.2.01 ByteRingBuffer and wraparound segments [design]

<a id="sw_4_5_2_02"></a>
#### 4.5.2.02 SPSCRing and acquire release publication [design]

<a id="sw_4_5_2_03"></a>
#### 4.5.2.03 CrossProcessAtomicABI and supported platform assumptions [design]

<a id="sw_4_5_2_04"></a>
#### 4.5.2.04 RingBackpressure and producer admission [design]

<a id="sw_4_5_2_05"></a>
#### 4.5.2.05 RingModelTests and overflow boundaries [design]

<a id="sw_4_5_3"></a>
### 4.5.3 Swift decoding and UI delivery

<a id="sw_4_5_3_01"></a>
#### 4.5.3.01 BorrowedFrame and retained storage lifetime [design]

<a id="sw_4_5_3_02"></a>
#### 4.5.3.02 BinaryEventDecoder and alignment independent loads [design]

<a id="sw_4_5_3_03"></a>
#### 4.5.3.03 UIEventCoalescer on MainActor [design]

<a id="sw_4_5_3_04"></a>
#### 4.5.3.04 FrameDropPolicy and newest state semantics [design]

<a id="sw_4_5_3_05"></a>
#### 4.5.3.05 StreamTimeline and presentation age [design]

<a id="sw_4_5_4"></a>
### 4.5.4 Latency measurement and malformed inputs

<a id="sw_4_5_4_01"></a>
#### 4.5.4.01 ContinuousClock and monotonic latency intervals

<a id="sw_4_5_4_02"></a>
#### 4.5.4.02 LatencyHistogram and p50 p95 p99 [design]

<a id="sw_4_5_4_03"></a>
#### 4.5.4.03 FramingFuzzHarness and bounded allocation checks [design]

<a id="sw_4_5_4_04"></a>
#### 4.5.4.04 CrossLanguageWireTests and golden byte fixtures [design]

<a id="sw_4_5_4_05"></a>
#### 4.5.4.05 ShutdownDrainTests and incomplete final frames [design]

<a id="sw_05"></a>
# Pillar 05 Direct Swift C and C++ Interoperability and Native Bridges

<a id="sw_5_1"></a>
## 5.1 C ABI Imports Opaque Handles and Ownership

<a id="sw_5_1_1"></a>
### 5.1.1 Exported C contract

<a id="sw_5_1_1_01"></a>
#### 5.1.1.01 extern "C" and C17 public headers

<a id="sw_5_1_1_02"></a>
#### 5.1.1.02 stdint size_t nullability and fixed width ABI fields

<a id="sw_5_1_1_03"></a>
#### 5.1.1.03 C enums status codes and bounded error buffers

<a id="sw_5_1_1_04"></a>
#### 5.1.1.04 C allocator and deallocator pairs

<a id="sw_5_1_1_05"></a>
#### 5.1.1.05 NativeApiV1 size and version negotiation [design]

<a id="sw_5_1_2"></a>
### 5.1.2 Clang imports and module boundaries

<a id="sw_5_1_2_01"></a>
#### 5.1.2.01 bridging headers and import visibility

<a id="sw_5_1_2_02"></a>
#### 5.1.2.02 module.modulemap and umbrella headers

<a id="sw_5_1_2_03"></a>
#### 5.1.2.03 Clang module name and header search paths

<a id="sw_5_1_2_04"></a>
#### 5.1.2.04 OpaquePointer and imported incomplete structs

<a id="sw_5_1_2_05"></a>
#### 5.1.2.05 UnsafeMutableRawPointer user contexts

<a id="sw_5_1_3"></a>
### 5.1.3 Swift wrappers around native ownership

<a id="sw_5_1_3_01"></a>
#### 5.1.3.01 NativeHandle create retain release and close [design]

<a id="sw_5_1_3_02"></a>
#### 5.1.3.02 NativeOwnedBytes and copied result ownership [design]

<a id="sw_5_1_3_03"></a>
#### 5.1.3.03 withCString and pointer plus count arguments

<a id="sw_5_1_3_04"></a>
#### 5.1.3.04 Data(bytes:count:) and explicit byte copying

<a id="sw_5_1_3_05"></a>
#### 5.1.3.05 NativeStatusError and errno translation [design]

<a id="sw_5_1_4"></a>
### 5.1.4 Swift exports and ABI verification

<a id="sw_5_1_4_01"></a>
#### 5.1.4.01 @c and generated C declarations [Swift 6.4+]

<a id="sw_5_1_4_02"></a>
#### 5.1.4.02 @implementation and header defined exports [Swift 6.4+]

<a id="sw_5_1_4_03"></a>
#### 5.1.4.03 @_cdecl compatibility surface and underscored API limits

<a id="sw_5_1_4_04"></a>
#### 5.1.4.04 symbol visibility nm and exported symbol lists

<a id="sw_5_1_4_05"></a>
#### 5.1.4.05 CABISmokeTests and no exception crossing [design]

<a id="sw_5_2"></a>
## 5.2 Native Swift and C++20 Interoperability

<a id="sw_5_2_1"></a>
### 5.2.1 Interop compiler and import configuration

<a id="sw_5_2_1_01"></a>
#### 5.2.1.01 -cxx-interoperability-mode=default

<a id="sw_5_2_1_02"></a>
#### 5.2.1.02 SwiftSetting.interoperabilityMode(.Cxx)

<a id="sw_5_2_1_03"></a>
#### 5.2.1.03 cxxLanguageStandard and -Xcc -std=c++20

<a id="sw_5_2_1_04"></a>
#### 5.2.1.04 Clang modules versus C++20 named modules

<a id="sw_5_2_1_05"></a>
#### 5.2.1.05 CxxStdlib and consistent standard library selection

<a id="sw_5_2_2"></a>
### 5.2.2 C++ values and container ownership

<a id="sw_5_2_2_01"></a>
#### 5.2.2.01 imported class constructors destructors and value semantics

<a id="sw_5_2_2_02"></a>
#### 5.2.2.02 copy move and returned value lifetime rules

<a id="sw_5_2_2_03"></a>
#### 5.2.2.03 std::string and explicit Swift String conversion

<a id="sw_5_2_2_04"></a>
#### 5.2.2.04 std::vector and mutation invalidation

<a id="sw_5_2_2_05"></a>
#### 5.2.2.05 container iteration and hidden deep copy diagnostics

<a id="sw_5_2_3"></a>
### 5.2.3 Borrowed references and shared native objects

<a id="sw_5_2_3_01"></a>
#### 5.2.3.01 const references and lifetime annotations

<a id="sw_5_2_3_02"></a>
#### 5.2.3.02 swift bridging annotations and imported reference types

<a id="sw_5_2_3_03"></a>
#### 5.2.3.03 std::span and Swift Span bridging [Swift 6.4+]

<a id="sw_5_2_3_04"></a>
#### 5.2.3.04 NativeSharedOwner and retain release adapters [design]

<a id="sw_5_2_3_05"></a>
#### 5.2.3.05 BorrowedViewAudit and owner lifetime tests [design]

<a id="sw_5_2_4"></a>
### 5.2.4 Errors reverse interop and versioning

<a id="sw_5_2_4_01"></a>
#### 5.2.4.01 C++ exceptions and explicit noexcept bridge boundaries

<a id="sw_5_2_4_02"></a>
#### 5.2.4.02 generated Swift C++ header and exportable type constraints

<a id="sw_5_2_4_03"></a>
#### 5.2.4.03 -emit-clang-header-path and header include order

<a id="sw_5_2_4_04"></a>
#### 5.2.4.04 SwiftPM reverse interop constraints and Xcode alternatives

<a id="sw_5_2_4_05"></a>
#### 5.2.4.05 CxxInteropMatrixTests and ABI compatibility fixtures [design]

<a id="sw_5_3"></a>
## 5.3 Native Callbacks Worker Threads and Swift Async Bridges

<a id="sw_5_3_1"></a>
### 5.3.1 C callbacks and context ownership

<a id="sw_5_3_1_01"></a>
#### 5.3.1.01 @convention(c) and noncapturing function pointers

<a id="sw_5_3_1_02"></a>
#### 5.3.1.02 Unmanaged callback context handoff

<a id="sw_5_3_1_03"></a>
#### 5.3.1.03 CallbackRegistration and unregister ordering [design]

<a id="sw_5_3_1_04"></a>
#### 5.3.1.04 CallbackToken generation and stale callback rejection [design]

<a id="sw_5_3_1_05"></a>
#### 5.3.1.05 NativeWorker ownership and deterministic join [design]

<a id="sw_5_3_2"></a>
### 5.3.2 Exactly once continuation completion

<a id="sw_5_3_2_01"></a>
#### 5.3.2.01 withCheckedThrowingContinuation at native boundaries

<a id="sw_5_3_2_02"></a>
#### 5.3.2.02 ContinuationGate with cancellation arbitration [design]

<a id="sw_5_3_2_03"></a>
#### 5.3.2.03 ImmediateCompletionFixture and synchronous callback races [design]

<a id="sw_5_3_2_04"></a>
#### 5.3.2.04 CancellationBeforeRegistrationFixture [design]

<a id="sw_5_3_2_05"></a>
#### 5.3.2.05 NativeErrorMapping and asynchronous completion [design]

<a id="sw_5_3_3"></a>
### 5.3.3 Streaming callbacks and actor hops

<a id="sw_5_3_3_01"></a>
#### 5.3.3.01 AsyncThrowingStream.Continuation bufferingPolicy

<a id="sw_5_3_3_02"></a>
#### 5.3.3.02 yield result finish and onTermination

<a id="sw_5_3_3_03"></a>
#### 5.3.3.03 NativeStreamAdapter and callback thread isolation [design]

<a id="sw_5_3_3_04"></a>
#### 5.3.3.04 MainActorEventSink and UI ownership [design]

<a id="sw_5_3_3_05"></a>
#### 5.3.3.05 BoundedCallbackQueue and dropped event metrics [design]

<a id="sw_5_3_4"></a>
### 5.3.4 Teardown ordering and verification

<a id="sw_5_3_4_01"></a>
#### 5.3.4.01 CallbackQuiescence and no callbacks after release [design]

<a id="sw_5_3_4_02"></a>
#### 5.3.4.02 WorkerShutdown without callback lock inversion [design]

<a id="sw_5_3_4_03"></a>
#### 5.3.4.03 CallbackRaceTests and repeated cancellation [design]

<a id="sw_5_3_4_04"></a>
#### 5.3.4.04 Address Sanitizer and Thread Sanitizer boundary checks

<a id="sw_5_3_4_05"></a>
#### 5.3.4.05 Sendable audit for native handles and context boxes

<a id="sw_5_4"></a>
## 5.4 Swift Package Manager CMake and XCFramework Distribution

<a id="sw_5_4_1"></a>
### 5.4.1 Source package and mixed language targets

<a id="sw_5_4_1_01"></a>
#### 5.4.1.01 Package.swift and swift tools version

<a id="sw_5_4_1_02"></a>
#### 5.4.1.02 Swift C and C++ target separation

<a id="sw_5_4_1_03"></a>
#### 5.4.1.03 publicHeadersPath cSettings cxxSettings and linkerSettings

<a id="sw_5_4_1_04"></a>
#### 5.4.1.04 cLanguageStandard .c17 and cxxLanguageStandard .cxx20

<a id="sw_5_4_1_05"></a>
#### 5.4.1.05 binaryTarget and artifact checksums

<a id="sw_5_4_2"></a>
### 5.4.2 CMake and compiler contract

<a id="sw_5_4_2_01"></a>
#### 5.4.2.01 CMAKE_OSX_SYSROOT and platform SDK selection

<a id="sw_5_4_2_02"></a>
#### 5.4.2.02 CMAKE_OSX_ARCHITECTURES and deployment targets

<a id="sw_5_4_2_03"></a>
#### 5.4.2.03 CMakePresets and reproducible native configurations

<a id="sw_5_4_2_04"></a>
#### 5.4.2.04 visibility compile definitions and transitive linkage

<a id="sw_5_4_2_05"></a>
#### 5.4.2.05 NativeBuildManifest and toolchain provenance [design]

<a id="sw_5_4_3"></a>
### 5.4.3 Apple archives and platform variants

<a id="sw_5_4_3_01"></a>
#### 5.4.3.01 xcodebuild archive and generic destinations

<a id="sw_5_4_3_02"></a>
#### 5.4.3.02 xcodebuild -create-xcframework

<a id="sw_5_4_3_03"></a>
#### 5.4.3.03 device simulator and macOS variant separation

<a id="sw_5_4_3_04"></a>
#### 5.4.3.04 lipo within one platform variant

<a id="sw_5_4_3_05"></a>
#### 5.4.3.05 dSYM module interfaces and BUILD_LIBRARY_FOR_DISTRIBUTION

<a id="sw_5_4_4"></a>
### 5.4.4 Packaging signing and runtime loading

<a id="sw_5_4_4_01"></a>
#### 5.4.4.01 install_name_tool @rpath and dynamic dependency inspection

<a id="sw_5_4_4_02"></a>
#### 5.4.4.02 codesign verification and hardened runtime [macOS distribution scope]

<a id="sw_5_4_4_03"></a>
#### 5.4.4.03 notarization and helper embedding [macOS distribution scope]

<a id="sw_5_4_4_04"></a>
#### 5.4.4.04 SwiftPM compute-checksum and immutable binary releases

<a id="sw_5_4_4_05"></a>
#### 5.4.4.05 ArtifactManifest and supported slice validation [design]

<a id="sw_5_4_5"></a>
### 5.4.5 Integration testing and release acceptance

<a id="sw_5_4_5_01"></a>
#### 5.4.5.01 swift test Swift Testing and XCTest

<a id="sw_5_4_5_02"></a>
#### 5.4.5.02 xcodebuild test and simulator destinations

<a id="sw_5_4_5_03"></a>
#### 5.4.5.03 NativeABIContractTests and sample consumer builds [design]

<a id="sw_5_4_5_04"></a>
#### 5.4.5.04 ConcurrencySanitizerMatrix and stress fixtures [design]

<a id="sw_5_4_5_05"></a>
#### 5.4.5.05 ReleaseChecklist with dependency licenses and debug symbols [design]

