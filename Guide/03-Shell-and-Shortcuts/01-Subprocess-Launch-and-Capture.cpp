//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01] Subprocess Launch and Capture
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! CRT Shell Pipe

//! ================================================================
//! [3.01.01] _popen
/// Header / Library  <cstdio> / <stdio.h> · UCRT or POSIX libc as indicated
///
//! Signature / Prototype
/// FILE* __cdecl _popen(const char* command, const char* mode);
///
//! Core Definition
/// Runs a command through the CRT command processor and returns one direction of a pipe. Opening,
/// reading and close/wait can block.
//! Parameters and Return Value
/// Pass a trusted command string and a mode such as r or w. Run the blocking operation on a worker
/// when a console caller needs asynchronous control.
/// Returns a FILE* or null. The Microsoft CRT documents GUI subsystem restrictions. Use direct
/// process creation for GUI capture.
//# Complete example  Guide/Examples/crt_pipes/main.cpp

//! ================================================================
//! [3.01.02] _wpopen
/// Header / Library  <cstdio> / <stdio.h> · UCRT or POSIX libc as indicated
///
//! Signature / Prototype
/// FILE* __cdecl _wpopen(const wchar_t* command, const wchar_t* mode);
///
//! Core Definition
/// Provides the wide Windows CRT command and mode entry point. Its stream still transfers data
/// according to its selected text or binary mode.
//! Parameters and Return Value
/// Pass wide null-terminated strings. Treat shell text as code and keep the arguments fixed or
/// separately validated.
/// Returns a stream or null. Close it with _pclose.
//# Complete example  Guide/Examples/crt_pipes/main.cpp

//! ================================================================
//! [3.01.03] _pclose
/// Header / Library  <cstdio> / <stdio.h> · UCRT or POSIX libc as indicated
///
//! Signature / Prototype
/// int __cdecl _pclose(FILE* stream);
///
//! Core Definition
/// Closes the CRT pipe stream and waits for the command processor associated with it.
//! Parameters and Return Value
/// Pass the stream obtained from _popen or _wpopen exactly once. Drain or finish writing the stream
/// before closing.
/// Returns the termination status or -1 on failure. This call can block until the child exits.
//# Complete example  Guide/Examples/crt_pipes/main.cpp

//! ================================================================
//! [3.01.04] popen
/// Header / Library  <cstdio> / <stdio.h> · UCRT or POSIX libc as indicated
///
//! Signature / Prototype
/// FILE* popen(const char* command, const char* mode);
///
//! Core Definition
/// Starts a POSIX shell command and exposes one direction of its standard stream. The command
/// string is shell syntax.
//! Parameters and Return Value
/// Supply trusted shell text and portable r or w mode. Serialize around inherited-descriptor policy
/// as appropriate.
/// Returns a stream or null with errno. Dispose of it through pclose.
//# Complete example  Guide/Examples/crt_pipes/main.cpp

//! ================================================================
//! [3.01.05] pclose
/// Header / Library  <cstdio> / <stdio.h> · UCRT or POSIX libc as indicated
///
//! Signature / Prototype
/// int pclose(FILE* stream);
///
//! Core Definition
/// Closes the pipe and waits for the associated command processor.
//! Parameters and Return Value
/// Pass one popen-owned stream. A completed read and command success are separate facts.
/// Returns a wait status or -1 with errno. Decode it with WIFEXITED and WEXITSTATUS where
/// applicable.
//# Complete example  Guide/Examples/crt_pipes/main.cpp

//! Win32 Launch and Handle Whitelist

//! ================================================================
//! [3.01.06] CreateProcessW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI CreateProcessW(LPCWSTR app, LPWSTR commandLine, LPSECURITY_ATTRIBUTES processAttributes, LPSECURITY_ATTRIBUTES threadAttributes, BOOL inherit, DWORD flags, LPVOID environment, LPCWSTR cwd, LPSTARTUPINFOW startup, LPPROCESS_INFORMATION process);
///
//! Core Definition
/// Launches the chosen program with redirected standard handles and a constrained inherited-handle
/// set in this runner.
//! Parameters and Return Value
/// Use EXTENDED_STARTUPINFO_PRESENT, TRUE for inherit and a writable CRT-encoded command line.
/// Start suspended when assigning a Job before execution.
/// Returns BOOL. Successful launch returns distinct process and thread handles. Exit status and
/// captured output are separate results.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [3.01.07] STARTUPINFOEXW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// typedef struct _STARTUPINFOEXW { STARTUPINFOW StartupInfo; LPPROC_THREAD_ATTRIBUTE_LIST lpAttributeList; } STARTUPINFOEXW, *LPSTARTUPINFOEXW;
///
//! Core Definition
/// Extends startup information with a process/thread attribute list. The base structure carries
/// redirected standard handles.
//! Parameters and Return Value
/// Zero-initialize, set StartupInfo.cb to sizeof(STARTUPINFOEXW), set STARTF_USESTDHANDLES and
/// provide the initialized list.
/// Its storage and pointed-to handles must remain valid for the create call. The attribute list has
/// a separate teardown.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [3.01.08] PROC_THREAD_ATTRIBUTE_HANDLE_LIST
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// // Process/thread attribute identifier macro from the Windows SDK.
///
//! Core Definition
/// Selects an explicit array of inheritable handles for the child. It limits this launch's
/// inheritance independently of unrelated inheritable handles in the parent.
//! Parameters and Return Value
/// Pass HANDLE array and its byte length to UpdateProcThreadAttribute. Use real inheritable handles
/// and bInheritHandles TRUE.
/// The attribute call returns BOOL. Pseudo-handles are invalid entries.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! Attribute List Lifecycle

//! ================================================================
//! [3.01.09] InitializeProcThreadAttributeList
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI InitializeProcThreadAttributeList(LPPROC_THREAD_ATTRIBUTE_LIST list, DWORD count, DWORD flags, PSIZE_T size);
///
//! Core Definition
/// Sizes and initializes a caller-owned opaque attribute buffer. The initial null-buffer call is a
/// sizing probe.
//! Parameters and Return Value
/// Pass the attribute count and zero flags. Allocate aligned storage for the reported byte size and
/// call again.
/// Returns BOOL. The expected initial failure provides required bytes. Check the second result
/// independently.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [3.01.10] UpdateProcThreadAttribute
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI UpdateProcThreadAttribute(LPPROC_THREAD_ATTRIBUTE_LIST list, DWORD flags, DWORD_PTR attribute, PVOID value, SIZE_T size, PVOID previous, PSIZE_T returned);
///
//! Core Definition
/// Associates the specified startup attribute with caller-owned value storage.
//! Parameters and Return Value
/// Pass the initialized list, zero flags, valid attribute identifier, value and size. Pass null for
/// reserved outputs.
/// Returns BOOL. Keep value storage valid until the attribute list is deleted as documented.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [3.01.11] DeleteProcThreadAttributeList
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// VOID WINAPI DeleteProcThreadAttributeList(LPPROC_THREAD_ATTRIBUTE_LIST list);
///
//! Core Definition
/// Destroys the initialized list's internal state. It leaves responsibility for freeing the backing
/// allocation with the caller.
//! Parameters and Return Value
/// Pass an initialized list after process creation and all dependent calls complete.
/// Returns void. Free the caller's backing allocation separately.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! POSIX Spawn Actions

//! ================================================================
//! [3.01.12] posix_spawn_file_actions_init
/// Header / Library  <spawn.h> · POSIX libc
///
//! Signature / Prototype
/// int posix_spawn_file_actions_init(posix_spawn_file_actions_t* actions);
///
//! Core Definition
/// Initializes a mutable collection of actions the child applies before exec.
//! Parameters and Return Value
/// Pass uninitialized file-actions storage with the correct type. Destroy only after successful
/// initialization.
/// Returns 0 or a direct error number.
//# Complete example  Guide/Examples/posix_spawn_pipes/main.cpp

//! ================================================================
//! [3.01.13] posix_spawn_file_actions_adddup2
/// Header / Library  <spawn.h> · POSIX libc
///
//! Signature / Prototype
/// int posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t* actions, int fildes, int newfildes);
///
//! Core Definition
/// Records an ordered descriptor duplication, typically onto standard input, output or error.
//! Parameters and Return Value
/// Pass initialized actions and valid descriptor numbers for the intended child state. Place
/// duplications before conflicting closes.
/// Returns 0 or a direct error number for registration. Actual descriptor action failures can
/// surface at spawn or in the child exit status.
//# Complete example  Guide/Examples/posix_spawn_pipes/main.cpp

//! POSIX Descriptor Cleanup

//! ================================================================
//! [3.01.14] posix_spawn_file_actions_addclose
/// Header / Library  <spawn.h> · POSIX libc
///
//! Signature / Prototype
/// int posix_spawn_file_actions_addclose(posix_spawn_file_actions_t* actions, int fildes);
///
//! Core Definition
/// Records a child-side close. Closing unused writer descriptors is required for deterministic EOF
/// in the reader.
//! Parameters and Return Value
/// Pass initialized actions and a valid descriptor number. Preserve descriptors needed by later
/// actions.
/// Returns 0 or a direct error number for registration.
//# Complete example  Guide/Examples/posix_spawn_pipes/main.cpp

//! ================================================================
//! [3.01.15] posix_spawn_file_actions_destroy
/// Header / Library  <spawn.h> · POSIX libc
///
//! Signature / Prototype
/// int posix_spawn_file_actions_destroy(posix_spawn_file_actions_t* actions);
///
//! Core Definition
/// Releases resources belonging to the action object. It does not close the original descriptors
/// owned by the parent.
//! Parameters and Return Value
/// Pass an initialized action collection after the spawn attempt.
/// Returns 0 or a direct error number. Treat the destroyed collection as unusable until
/// reinitialized.
//# Complete example  Guide/Examples/posix_spawn_pipes/main.cpp

//! Asynchronous Orchestration

//! ================================================================
//! [3.01.16] ProcessSpec
/// Header / Library  main.cpp · guide C++20 runner on Win32
///
//! Signature / Prototype
/// struct ProcessSpec;
///
//! Core Definition
/// Carries an executable, arguments, input bytes, optional cwd and cancellation policy as separate
/// fields. The default environment is inherited by explicit policy.
//! Parameters and Return Value
/// Supply an absolute path to a trusted executable and bounded input. Use Unicode strings for
/// Windows arguments.
/// Validation rejects embedded nulls, invalid paths and unsupported bounds before spawning.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [3.01.17] ProcessResult
/// Header / Library  main.cpp · guide C++20 runner on Win32
///
//! Signature / Prototype
/// struct ProcessResult;
///
//! Core Definition
/// Owns exit status, termination reason and bounded stdout and stderr captured by dedicated
/// drainers.
//! Parameters and Return Value
/// Read the result only after the asynchronous operation finishes. Treat truncated output as an
/// explicit state.
/// A timeout remains distinguishable from a nonzero child exit. Startup and I/O failures can
/// propagate separately.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [3.01.18] AsyncProcessRunner
/// Header / Library  main.cpp · guide C++20 runner on Win32
///
//! Signature / Prototype
/// struct AsyncProcessRunner;
///
//! Core Definition
/// Starts suspended, assigns a kill-on-close Job, resumes, feeds stdin and drains both outputs
/// independently. Worker ownership bridges blocking pipe operations.
//! Parameters and Return Value
/// Pass a ProcessSpec. Consume its future off the GUI thread or via a dispatcher. Own all writes
/// and reads until completion.
/// Returns a future. Cancellation terminates the Job and allows pipe cleanup. A failed launch
/// propagates an exception.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [3.01.19] CancellationPolicy
/// Header / Library  main.cpp · guide C++20 runner on Win32
///
//! Signature / Prototype
/// struct CancellationPolicy;
///
//! Core Definition
/// Carries the wall-time limit, output byte budget and a cooperative stop token. The supervising
/// loop observes cancellation while the I/O workers drain.
//! Parameters and Return Value
/// Supply a positive bounded timeout and maximum retained bytes per stream. Decide whether
/// truncation is acceptable to the caller.
/// Deadline or token activation marks the result and initiates Job termination. Output still drains
/// to avoid producer blockage.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! Shell Choice and Quoting

//! ================================================================
//! [3.01.20] WindowsArgvEncoder
/// Header / Library  main.cpp · guide C++20 runner on Win32
///
//! Signature / Prototype
/// struct WindowsArgvEncoder;
///
//! Core Definition
/// Encodes one argument for the Microsoft CRT-style parser. Backslashes preceding quotes or the
/// final closing quote are escaped according to that grammar.
//! Parameters and Return Value
/// Supply an individual argument, including empty arguments when meaningful. Pass lpApplicationName
/// separately.
/// Returns a quoted argument. It is for compatible argv parsers and does not define CMD or
/// PowerShell grammar.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [3.01.21] CmdEscaper
/// Header / Library  main.cpp · guide C++20 runner on Win32
///
//! Signature / Prototype
/// struct CmdEscaper;
///
//! Core Definition
/// Constructs an argument sequence for a fixed CMD command. The example uses an allowlisted
/// operation with /d.
//! Parameters and Return Value
/// Supply only the trusted operation exposed by the wrapper. Keep arbitrary external data outside
/// shell source.
/// Returns a fixed argv sequence. Shell quoting and variable expansion remain CMD-specific.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [3.01.22] PowerShellInvocation
/// Header / Library  main.cpp · guide C++20 runner on Win32
///
//! Signature / Prototype
/// struct PowerShellInvocation;
///
//! Core Definition
/// Constructs argv for a trusted script file using NoProfile, NonInteractive and File. Structured
/// process arguments reach the host before PowerShell binds script parameters.
//! Parameters and Return Value
/// Use an absolute script path and validated script arguments. Select the intended powershell.exe
/// or pwsh executable explicitly.
/// Returns argv for the runner. Execution policy and script errors still apply.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [3.01.23] PosixArgvPolicy
/// Header / Library  main.cpp · guide C++20 POSIX implementation
///
//! Signature / Prototype
/// struct PosixArgvPolicy;
///
//! Core Definition
/// Builds the mutable pointer array accepted by posix_spawn from owned string arguments. Direct
/// invocation bypasses shell interpretation.
//! Parameters and Return Value
/// Provide a nonempty argv array with no embedded nulls. Keep strings alive and unmoved until spawn
/// returns.
/// Produces the required null-terminated char* array or rejects invalid input.
//# Complete example  Guide/Examples/posix_spawn_pipes/main.cpp
