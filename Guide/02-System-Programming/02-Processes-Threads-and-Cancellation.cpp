//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.02] Processes, Threads and Cancellation
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Process Creation

//! ================================================================
//! [2.02.01] CreateProcessW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI CreateProcessW(LPCWSTR app, LPWSTR commandLine, LPSECURITY_ATTRIBUTES processAttributes, LPSECURITY_ATTRIBUTES threadAttributes, BOOL inherit, DWORD flags, LPVOID environment, LPCWSTR cwd, LPSTARTUPINFOW startup, LPPROCESS_INFORMATION process);
///
//! Core Definition
/// Creates a process and primary thread. The system can modify the command-line buffer. The new
/// process parses its own command line.
//! Parameters and Return Value
/// Pass an explicit executable path, writable command line, optional environment and current
/// directory, and initialized startup structures.
/// Nonzero means launch succeeded. Close both returned handles. The process exit code is retrieved
/// separately.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [2.02.02] posix_spawn
/// Header / Library  <spawn.h> and <unistd.h> · POSIX libc
///
//! Signature / Prototype
/// int posix_spawn(pid_t* pid, const char* path, const posix_spawn_file_actions_t* actions, const posix_spawnattr_t* attr, char* const argv[], char* const envp[]);
///
//! Core Definition
/// Starts a program with specified descriptor and attribute actions. It reduces child-side code in
/// a multithreaded launcher.
//! Parameters and Return Value
/// Supply a path, null-terminated argv and envp arrays and optional initialized actions and
/// attributes.
/// Returns 0 and writes pid, or an error number directly. Wait for the child and handle
/// startup-related exit status.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! ================================================================
//! [2.02.03] posix_spawnp
/// Header / Library  <spawn.h> and <unistd.h> · POSIX libc
///
//! Signature / Prototype
/// int posix_spawnp(pid_t* pid, const char* file, const posix_spawn_file_actions_t* actions, const posix_spawnattr_t* attr, char* const argv[], char* const envp[]);
///
//! Core Definition
/// Like posix_spawn, with an executable search when the file operand has no slash.
//! Parameters and Return Value
/// Use a trusted PATH. Pass explicit arrays and optional initialized actions.
/// Returns 0 or a direct error number. Reap the child after a successful spawn.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! ================================================================
//! [2.02.04] fork
/// Header / Library  <spawn.h> and <unistd.h> · POSIX libc
///
//! Signature / Prototype
/// pid_t fork(void);
///
//! Core Definition
/// Creates a child with inherited process state and descriptor references. In a multithreaded
/// process the child begins with only the calling thread.
//! Parameters and Return Value
/// Takes no arguments. Restrict the child to async-signal-safe actions before exec or _exit in the
/// multithreaded case.
/// Returns the child PID in the parent, 0 in the child, or -1 with errno on failure.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! ================================================================
//! [2.02.05] execve
/// Header / Library  <spawn.h> and <unistd.h> · POSIX libc
///
//! Signature / Prototype
/// int execve(const char* path, char* const argv[], char* const envp[]);
///
//! Core Definition
/// Replaces the calling process image. Descriptors survive unless configured close-on-exec or
/// otherwise affected by exec.
//! Parameters and Return Value
/// Pass an executable path and null-terminated argument and environment arrays. Ensure the error
/// branch exits or recovers explicitly.
/// Returns only on failure, with -1 and errno. Success keeps the PID and starts the new program.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! Exit Status and Reaping

//! ================================================================
//! [2.02.06] WaitForSingleObject
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// DWORD WINAPI WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
///
//! Core Definition
/// Waits for a waitable handle's state or a deadline. A signaled process handle indicates
/// termination.
//! Parameters and Return Value
/// Pass a valid handle with synchronization access and a millisecond timeout. A GUI thread needs
/// message-aware waiting or a worker.
/// WAIT_OBJECT_0, WAIT_TIMEOUT, WAIT_FAILED or a type-specific status such as WAIT_ABANDONED.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [2.02.07] GetExitCodeProcess
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI GetExitCodeProcess(HANDLE hProcess, LPDWORD lpExitCode);
///
//! Core Definition
/// Reads the process exit status, or STILL_ACTIVE while it is executing.
//! Parameters and Return Value
/// Pass a query-capable handle and writable DWORD. Wait first when distinguishing completion from a
/// process using the same numeric code.
/// Returns BOOL and fills the code on success. Capture last error on failure.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [2.02.08] waitpid
/// Header / Library  <sys/wait.h> and <signal.h> · POSIX libc
///
//! Signature / Prototype
/// pid_t waitpid(pid_t pid, int* stat_loc, int options);
///
//! Core Definition
/// Waits for or polls a child's state and can reap a terminated child. The status word encodes exit
/// or signal information.
//! Parameters and Return Value
/// Select a PID or group with documented semantics, and use WNOHANG for polling. Retry EINTR when
/// appropriate.
/// Returns the observed PID, 0 for no available state with WNOHANG, or -1 with errno.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! ================================================================
//! [2.02.09] kill
/// Header / Library  <sys/wait.h> and <signal.h> · POSIX libc
///
//! Signature / Prototype
/// int kill(pid_t pid, int sig);
///
//! Core Definition
/// Requests signal delivery to a process or process group. A negative group operand selects the
/// group according to POSIX rules.
//! Parameters and Return Value
/// Pass a known PID or an owned group and signal. Use a signal-0 probe only for its limited
/// existence and permission semantics.
/// Returns 0 or -1 with errno. Successful delivery does not establish process exit.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! Native Worker Threads

//! ================================================================
//! [2.02.10] _beginthreadex
/// Header / Library  <process.h> · Universal CRT
///
//! Signature / Prototype
/// uintptr_t __cdecl _beginthreadex(void* security, unsigned stackSize, unsigned (__stdcall *start)(void*), void* arg, unsigned flags, unsigned* threadId);
///
//! Core Definition
/// Starts a native thread with CRT initialization appropriate to the runtime.
//! Parameters and Return Value
/// Supply a compatible __stdcall entry point and owned argument state. Catch exceptions inside the
/// thread function.
/// Returns a handle as uintptr_t, or 0 on failure. The caller closes the handle after use.
//# Complete example  Guide/Examples/win_proc/main.cpp

//! ================================================================
//! [2.02.11] pthread_create
/// Header / Library  <pthread.h> · POSIX thread support
///
//! Signature / Prototype
/// int pthread_create(pthread_t* thread, const pthread_attr_t* attr, void* (*start)(void*), void* arg);
///
//! Core Definition
/// Starts a native thread in the process. The thread can run before the creator continues.
//! Parameters and Return Value
/// Pass result storage, optional attributes, a compatible entry function and state that outlives
/// the worker.
/// Returns 0 or an error number directly. Join or detach a joinable thread.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! ================================================================
//! [2.02.12] pthread_join
/// Header / Library  <pthread.h> · POSIX thread support
///
//! Signature / Prototype
/// int pthread_join(pthread_t thread, void** value_ptr);
///
//! Core Definition
/// Waits for a joinable thread and collects its result. Successful join synchronizes with thread
/// completion.
//! Parameters and Return Value
/// Pass the thread identifier and optionally result storage. Assign one joining owner.
/// Returns 0 or an error number directly.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! Environment and Signals

//! ================================================================
//! [2.02.13] GetEnvironmentVariableW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// DWORD WINAPI GetEnvironmentVariableW(LPCWSTR name, LPWSTR buffer, DWORD size);
///
//! Core Definition
/// Reads a value from the current process environment. A sizing call and value call can observe
/// different concurrent states.
//! Parameters and Return Value
/// Pass the variable name and a capacity measured in WCHAR units. Use a resize loop when changes
/// are possible.
/// Success returns copied characters excluding null. Insufficient capacity returns the required
/// count including null. Zero needs documented last-error handling.
//# Complete example  Guide/Examples/win_proc/main.cpp

//! ================================================================
//! [2.02.14] SetEnvironmentVariableW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI SetEnvironmentVariableW(LPCWSTR name, LPCWSTR value);
///
//! Core Definition
/// Updates the current process environment. A null value deletes the variable.
//! Parameters and Return Value
/// Pass a validated name and optional wide value. Serialize process-global mutation with other
/// environment users.
/// Returns BOOL. Existing child processes retain their own environment.
//# Complete example  Guide/Examples/win_proc/main.cpp

//! ================================================================
//! [2.02.15] getenv
/// Header / Library  <cstdlib>, <stdlib.h>, <signal.h> · POSIX libc
///
//! Signature / Prototype
/// char* getenv(const char* name);
///
//! Core Definition
/// Returns a borrowed string in the process environment. Later environment mutation can invalidate
/// the result.
//! Parameters and Return Value
/// Use a null-terminated variable name. Copy the returned value when you need independent lifetime.
/// Returns a pointer or null for absence. Avoid modifying the returned storage.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! ================================================================
//! [2.02.16] setenv
/// Header / Library  <cstdlib>, <stdlib.h>, <signal.h> · POSIX libc
///
//! Signature / Prototype
/// int setenv(const char* envname, const char* envval, int overwrite);
///
//! Core Definition
/// Copies a value into the process environment. Unlike putenv, it does not borrow the caller's
/// input buffer.
//! Parameters and Return Value
/// Pass a valid name without equals, a value and an overwrite flag. Mutate before launching other
/// environment readers.
/// Returns 0 or -1 with errno.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! ================================================================
//! [2.02.17] sigaction
/// Header / Library  <cstdlib>, <stdlib.h>, <signal.h> · POSIX libc
///
//! Signature / Prototype
/// int sigaction(int sig, const struct sigaction* act, struct sigaction* oact);
///
//! Core Definition
/// Installs or queries a signal disposition with explicit masking and flags.
//! Parameters and Return Value
/// Pass a signal, optional new action and optional previous-action output. Keep asynchronous
/// handlers restricted to safe operations.
/// Returns 0 or -1 with errno. SIGKILL and SIGSTOP cannot be caught or ignored.
//# Complete example  Guide/Examples/posix_process/main.cpp

//! Process Supervision

//! ================================================================
//! [2.02.18] CreateJobObjectW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// HANDLE WINAPI CreateJobObjectW(LPSECURITY_ATTRIBUTES attributes, LPCWSTR name);
///
//! Core Definition
/// Creates or opens a Job object used to manage a set of processes. An unnamed job avoids a
/// named-object lookup.
//! Parameters and Return Value
/// Pass optional security attributes and name. Set a deliberate lifetime policy before assigning
/// children.
/// Returns a handle or null. Closing the last handle with KILL_ON_JOB_CLOSE configured terminates
/// associated processes.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [2.02.19] AssignProcessToJobObject
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI AssignProcessToJobObject(HANDLE job, HANDLE process);
///
//! Core Definition
/// Associates a process with a Job. Nested jobs and process restrictions can affect assignment.
//! Parameters and Return Value
/// Pass the job and a process handle with required rights. Assign a suspended child before allowing
/// it to create descendants.
/// Returns BOOL. Handle assignment failure and terminate or release the suspended child safely.
//# Complete example  Guide/Examples/win_launch/main.cpp

//! ================================================================
//! [2.02.20] ProcessGroupPolicy
/// Header / Library  <spawn.h>, <signal.h> · guide implementation
///
//! Signature / Prototype
/// struct ProcessGroupPolicy;
///
//! Core Definition
/// Creates a child-owned process group before execution so shutdown can address related processes
/// by group. Descendants can deliberately leave the group.
//! Parameters and Return Value
/// Supply the spawn attributes and retain the child identity until reaped. Signal only a positively
/// identified group.
/// Returns a configured attribute object or throws on an OS error. Reap the leader even after
/// cancellation.
//# Complete example  Guide/Examples/posix_process/main.cpp
