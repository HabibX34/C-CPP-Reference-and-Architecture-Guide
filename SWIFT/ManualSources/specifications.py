"""Specification tables and complete listing groups for all 22 numbered sections."""
FILES = {
'1.1':['01-Core/Memory.swift'], '1.2':['01-Core/ARC.swift'],
'1.3':['01-Core/Buffers.swift','01-Core/NewMemory.swift'], '1.4':['01-Core/Concurrency.swift'],
'2.1':['02-App/Application.swift','02-App/Lifecycle.swift'],
'2.2':['02-App/Application.swift'], '2.3':['02-App/Application.swift'],
'2.4':['02-App/Rendering.swift','02-App/NativeControllers.swift'],
'2.5':['02-App/Persistence.swift','02-App/PersistenceFixture.swift'],
'3.1':['03-Network/HTTPClient.swift','03-Network/HTTPFixture.swift'],
'3.2':['03-Network/Serialization.swift'],
'3.3':['03-Network/Framing.swift','03-Network/WebSocket.swift','03-Network/GRPC/Package.swift',
       '03-Network/GRPC/Sources/MeterDemo/Protos/meter.proto',
       '03-Network/GRPC/Sources/MeterDemo/Protos/grpc-swift-proto-generator-config.json',
       '03-Network/GRPC/Sources/MeterDemo/Demo.swift'],
'3.4':['03-Network/Authentication.swift','03-Network/AuthFixture.swift'],
'4.1':['04-Native/server.cpp','04-Native/NetworkConnection.swift'],
'4.2':['04-Native/ipc.c'], '4.3':['04-Native/Process.swift','04-Native/flood.py'],
'4.4':['04-Native/Process.swift','04-Native/PipeWriter.swift'],
'4.5':['04-Native/ring.cpp','03-Network/Framing.swift'],
'5.1':['05-Interop/NativePackage/Native/include/guide.h','05-Interop/NativePackage/Native/guide.cpp',
       '05-Interop/NativePackage/Native/include/module.modulemap','05-Interop/native_smoke.c'],
'5.2':['05-Interop/CppPackage/Package.swift','05-Interop/CppPackage/Native/include/Samples.hpp',
       '05-Interop/CppPackage/Native/include/module.modulemap','05-Interop/CppPackage/Native/Samples.cpp',
       '05-Interop/CppPackage/Sources/CppDemo/Demo.swift'],
'5.3':['05-Interop/NativePackage/Sources/NativeBridge/NativeBridge.swift',
       '05-Interop/NativePackage/Sources/NativeBridgeDemo/Demo.swift','05-Interop/worker_smoke.cpp'],
'5.4':['05-Interop/NativePackage/Package.swift','05-Interop/NativePackage/Native/CMakeLists.txt',
       '05-Interop/NativePackage/Native/include/GuideNative.h','05-Interop/build_xcframework.sh']}

MODULES = {
'1.1':'Swift standard library; Foundation for Data and process I/O',
'1.2':'Swift ARC runtime; Foundation/CoreFoundation on Apple platforms',
'1.3':'Swift standard library; Foundation; Darwin/Glibc for C string functions',
'1.4':'Swift concurrency runtime; Foundation NSLock; Testing/XCTest',
'2.1':'SwiftUI, UIKit/AppKit, BackgroundTasks, ServiceManagement, OSLog, MetricKit',
'2.2':'SwiftUI, Observation; Combine for compatibility models',
'2.3':'SwiftUI, Foundation; Swift Package Manager',
'2.4':'SwiftUI, Metal, MetalKit, UIKit/AppKit, OSLog',
'2.5':'SwiftData, SQLite3 (-lsqlite3), Security, Foundation',
'3.1':'Foundation URLSession; Darwin Apple networking stack',
'3.2':'Foundation Codable; optional SwiftProtobuf generated module',
'3.3':'Foundation, Network; GRPCCore, GRPCNIOTransportHTTP2, GRPCProtobuf',
'3.4':'Foundation, Security, CryptoKit, AuthenticationServices',
'4.1':'C++20; sys/socket.h, fcntl.h, sys/event.h or sys/epoll.h; Swift Network',
'4.2':'C17/POSIX; sys/un.h, sys/mman.h, sys/stat.h; Foundation XPC on macOS',
'4.3':'Foundation Process on macOS; POSIX spawn/wait/signal APIs',
'4.4':'Foundation, Dispatch, Darwin/Glibc; unistd.h and poll.h',
'4.5':'C++20 <atomic> <thread> (-pthread); Swift Foundation',
'5.1':'guide.h / CNative Clang module; C++ implementation; Foundation wrapper',
'5.2':'NativeCpp, CxxStdlib; <string> <vector> <span>; compatible C++ runtime',
'5.3':'CNative, NativeBridge, Foundation, Dispatch; C++20 worker (-pthread)',
'5.4':'PackageDescription; CMake 3.24+; Xcode; Apple platform SDKs'}

TABLES = {
'1.1':('Representation',['Form','Ownership and copying','Serialization rule'],[
('Struct value','Independent logical fields; references may share referents','Encode fields explicitly'),
('Array/String','Value semantics; shared storage until mutation as applicable','Specify encoding/counts'),
('Class reference','Shared identity with ARC lifetime','Serialize stable identifiers or DTOs'),
('Native ABI layout','Target/compiler representation with padding','Never persist arbitrary object bytes')]),
'1.2':('Reference edge policy',['Edge','Lifetime effect','Failure or cost'],[
('Strong','Keeps referent alive','Cycles can leak; retain/release traffic'),('Weak','Optional observation; zeroes on death','Bookkeeping and optional load'),
('Unowned','Assumes referent outlives access','Safe form traps if violated'),('Unmanaged','Explicit +1 transfer or borrow','Leak/use-after-free if pairing is wrong')]),
'1.3':('Storage state transitions',['State','Legal next operation','Invariant'],[
('Allocated raw','Bind or initialize under valid rules','No nontrivial object exists yet'),('Initialized','Read, assign, borrow or move','Valid type/alignment/extent'),
('Moved/deinitialized','Reinitialize or deallocate','No read of ended lifetime'),('Deallocated','No access','All pointers/views retired')]),
'1.4':('Concurrency ownership',['Primitive','Lifetime','Isolation rule'],[
('async let / TaskGroup','Joined at enclosing scope exit','Child payloads satisfy transfer constraints'),('Task initializer','Unstructured; retain a handle','Inherits relevant actor/task context'),
('Task.detached','Unstructured; explicit owner','No caller actor/task-local inheritance'),('Actor','Jobs serialize isolated access','await permits reentrancy')]),
'2.1':('Lifecycle boundaries',['Boundary','Owner','Completion rule'],[
('Process','App composition root','Explicit dependency teardown'),('Window/scene','Scene identity','Cancel scene-owned effects'),
('View task','View identity / task ID','Cooperative cancellation'),('BGTask grant','System-delivered finite task','Exactly one completion; expiry cancels')]),
'2.2':('State wrapper comparison',['Wrapper','Role','Lifetime owner'],[
('@State','Preserves local state/model','Current view identity'),('@Bindable','Writable projections','Existing observable model'),
('@Environment','Dependency lookup','Ancestor injection'),('@StateObject','Legacy ObservableObject owner','Current view identity')]),
'2.3':('Dependency direction',['Layer','Depends on','Avoid exposing'],[
('Domain','Stable values and protocols','UI, transport and database handles'),('Application','Domain interfaces','Concrete SDK lifecycle in use cases'),
('Infrastructure','Domain contracts and SDKs','Live model objects across actors'),('UI','Presentation/application interfaces','Credential or native-pointer routes')]),
'2.4':('Metal storage ownership',['Mode','CPU visibility','Synchronization contract'],[
('Shared','CPU and GPU can address bytes','No conflicting simultaneous access'),('Managed','Separate synchronized copies where supported','didModifyRange / GPU synchronization as required'),
('Private','GPU-oriented storage','Stage/copy via appropriate resources'),('Frame pool','Bounded writable regions','Retire slot after command completion')]),
'2.5':('SQLite statement outcomes',['Status','Meaning','Required action'],[
('SQLITE_OK','Operation setup succeeded','Continue state machine'),('SQLITE_ROW','One result row available','Copy borrowed column data now'),
('SQLITE_DONE','Execution completed','Reset/rebind or finalize'),('BUSY/LOCKED/error','No successful result yet','Apply bounded retry/error/rollback policy')]),
'3.1':('HTTP result classification',['Outcome','Meaning','Policy'],[
('Transport throw','No successful transfer result','Preserve cancellation and replay constraints'),('2xx','HTTP success','Validate media/schema/semantic bounds'),
('401','Credential rejected','One controlled refresh/replay'),('429 / 503','Selected transient status','Bounded Retry-After/backoff for replayable requests')]),
'3.2':('Wire format comparison',['Format','Schema and allocation','Compatibility rule'],[
('JSON/Codable','Text keys; decoding builds values','Explicit keys/numbers/dates and budgets'),('Protobuf','Numeric tags; generated messages','Reserve deleted fields; preserve unknowns'),
('Binary reference frame','10-byte header + counted payload','Fixed endian/width/version; checked extents')]),
'3.3':('Stream framing',['Transport','Application unit','Retained parser state'],[
('WebSocket','Text/binary message','Frames, fragmentation, close and controls'),('SSE','Blank-line-terminated event','Partial UTF8 line; data/id/event/retry'),
('gRPC','Schema RPC message','HTTP/2 flow control plus generated framing'),('Raw TCP/Unix stream','Chosen length-prefixed record','Partial header/payload and limits')]),
'3.4':('Authentication lifetime',['Material','Owner','Retirement'],[
('PKCE verifier/state','One login attempt','Consume on matching redirect or cancel'),('Access token','Session actor','Expiry/rejection/logout'),
('Refresh token','Keychain/session generation','Rotation or logout'),('Pins','Host-scoped release configuration','Planned overlap and recovery')]),
'4.1':('Kernel I/O outcomes',['Operation/result','Kernel meaning','Application transition'],[
('accept >= 0','New connected descriptor','Acquire owner; apply flags/budget'),('recv > 0','Bytes copied to caller storage','Append and parse incrementally'),
('recv == 0','Peer write side ended','Finish or reject partial frame'),('send short / EAGAIN','Only prefix accepted / would block','Retain suffix; request writable readiness')]),
'4.2':('IPC resource lifetimes',['Transport','Owned resources','Extra contract'],[
('Unix stream','Descriptors and pathname if named','Peer identity and framed bytes'),('FIFO','Named node + endpoints','Writer presence, EOF and SIGPIPE'),
('Shared memory','Name + descriptor + mapping','Extent, protocol and process-shared synchronization'),('XPC','Connection/service interface','Signed service deployment and allowed classes')]),
'4.3':('Supervisor transitions',['State','Possible outcome','Cleanup'],[
('Configured','Cancel or launch','Close unused pipe endpoints'),('Launching','Spawn error or child created','Never await nonexistent child'),
('Running','Ready, crash, output overflow, cancellation','Drain outputs and request stop'),('Retiring','Exit + stdout EOF + stderr EOF','Join completion then release lease')]),
'4.4':('Independent completion events',['Event','What it proves','What remains'],[
('Child exit','Immediate child stopped','Output bytes/descendant-held writers may remain'),('stdout EOF','All stdout writers closed','stderr and exit may still be pending'),
('stderr EOF','All stderr writers closed','stdout and exit may still be pending'),('Captured result','All required terminal events joined','Release parent resources')]),
'4.5':('SPSC publication proof',['Step','Memory order','Protected fact'],[
('Producer reads own index','relaxed','Only producer writes it'),('Producer publishes slot','release','Slot initialization precedes publication'),
('Consumer observes publication','acquire','Reads initialized slot'),('Consumer retires slot / producer observes','release / acquire','No overwrite before consumed')]),
'5.1':('C ABI mapping',['C surface','Swift use','Ownership'],[
('Incomplete struct pointer','OpaquePointer?','Explicit native create/release'),('Pointer + size_t','Scoped buffer/Data copy','Caller/callee contract states duration'),
('Status + bounded error','Owned typed Swift error','Copy error before return/storage reuse'),('Callback + void*','Noncapturing trampoline + retained box','Release after native join')]),
'5.2':('Interop value choices',['Native return','Swift consequence','Cost or precondition'],[
('Owning std::string/vector','Independent native value','Can allocate/copy'),('const reference','Borrowed access','Owner alive and stable'),
('std::span','Borrowed contiguous view','Compiler/lifetime gate; no invalidating mutation'),('Reference-imported class','Retain/release adapter','Correct annotations and synchronized lifetime')]),
'5.3':('Callback race arbitration',['Order','Required state','Terminal action'],[
('Complete before registration returns','Context already retained; early result allowed','Defer free until join'),('Cancel before handle installed','Pending cancellation flag','Stop after registration resolves'),
('Complete races cancel','One terminal gate/cleanup flag','Resume/retire once'),('Consumer ends','Subscription close','Await join then release retained context')]),
'5.4':('Apple artifact variants',['Variant','SDK / architectures','Minimum in sample'],[
('iPhone device','iphoneos / arm64','iOS 17'),('iPhone simulator','iphonesimulator / arm64 x86_64','iOS 17'),
('macOS','macosx / arm64 x86_64','macOS 14')])}
