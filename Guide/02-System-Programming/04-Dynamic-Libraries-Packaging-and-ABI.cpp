//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04] Dynamic Libraries, Packaging and ABI
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Windows DLL Loading

//! ================================================================
//! [2.04.01] LoadLibraryExW
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// HMODULE WINAPI LoadLibraryExW(LPCWSTR name, HANDLE file, DWORD flags);
///
//! Core Definition
/// Loads a module and its dependencies under the specified loader policy. Initialization can run
/// during load.
//! Parameters and Return Value
/// Use an absolute trusted path, null reserved file handle and controlled dependency-search flags.
/// Returns a module handle or null. Hold the module while code or objects from it are reachable.
//# Complete example  Guide/Examples/plugins/plugin_api.h

//! ================================================================
//! [2.04.02] GetProcAddress
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// FARPROC WINAPI GetProcAddress(HMODULE module, LPCSTR name);
///
//! Core Definition
/// Resolves a module export by exact narrow name or documented ordinal.
//! Parameters and Return Value
/// Use an owned loaded module and a known ABI symbol. Match the calling convention and full
/// function type.
/// Returns the address or null. A wrong cast can corrupt the call boundary.
//# Complete example  Guide/Examples/plugins/plugin_api.h

//! ================================================================
//! [2.04.03] FreeLibrary
/// Header / Library  <windows.h> · Kernel32.lib
///
//! Signature / Prototype
/// BOOL WINAPI FreeLibrary(HMODULE module);
///
//! Core Definition
/// Decrements the loader reference count and can unload the module.
//! Parameters and Return Value
/// Release after destroying plugin objects and quiescing callbacks. Release only a load reference
/// this code owns.
/// Returns BOOL. Addresses from the module become invalid when it unloads.
//# Complete example  Guide/Examples/plugins/plugin_api.h

//! POSIX Library Loading

//! ================================================================
//! [2.04.04] dlopen
/// Header / Library  <dlfcn.h> · Linux -ldl where required, macOS libSystem
///
//! Signature / Prototype
/// void* dlopen(const char* file, int mode);
///
//! Core Definition
/// Loads a shared object into the process under the selected resolution and visibility policy.
/// Initializers can execute.
//! Parameters and Return Value
/// Use an absolute trusted path with RTLD_NOW and RTLD_LOCAL for this example. Package dependencies
/// deliberately.
/// Returns a loader handle or null. Read dlerror for the diagnostic.
//# Complete example  Guide/Examples/plugins/plugin_api.h

//! ================================================================
//! [2.04.05] dlsym
/// Header / Library  <dlfcn.h> · Linux -ldl where required, macOS libSystem
///
//! Signature / Prototype
/// void* dlsym(void* handle, const char* name);
///
//! Core Definition
/// Resolves a symbol in the loader's lookup scope. Its address can be null without reporting a
/// lookup error in some cases.
//! Parameters and Return Value
/// Clear dlerror, call dlsym with the exact exported name, then read dlerror. Use the POSIX
/// function pointer conversion supported on this target.
/// Returns a symbol address. A nonnull dlerror string indicates failure.
//# Complete example  Guide/Examples/plugins/plugin_api.h

//! ================================================================
//! [2.04.06] dlerror
/// Header / Library  <dlfcn.h> · Linux -ldl where required, macOS libSystem
///
//! Signature / Prototype
/// char* dlerror(void);
///
//! Core Definition
/// Obtains and clears the pending dynamic-loader error diagnostic. Later calls can invalidate its
/// storage.
//! Parameters and Return Value
/// Call after the loader operation or before dlsym to clear stale state. Copy the text if storing
/// it.
/// Returns a borrowed message or null when there is no pending error.
//# Complete example  Guide/Examples/plugins/plugin_api.h

//! ================================================================
//! [2.04.07] dlclose
/// Header / Library  <dlfcn.h> · Linux -ldl where required, macOS libSystem
///
//! Signature / Prototype
/// int dlclose(void* handle);
///
//! Core Definition
/// Releases a dynamic-loader reference. Unloading is contingent on remaining references and
/// implementation behavior.
//! Parameters and Return Value
/// Use the handle after all plugin-owned objects and code references have been released.
/// Returns 0 or nonzero on failure. Treat resolved addresses as unusable after releasing your load
/// reference.
//# Complete example  Guide/Examples/plugins/plugin_api.h

//! Plugin ABI and Search Paths

//! ================================================================
//! [2.04.08] PluginApiV1
/// Header / Library  plugin_api.h · guide C ABI
///
//! Signature / Prototype
/// typedef struct PluginApiV1 PluginApiV1;
///
//! Core Definition
/// A size-and-version-prefixed table of C-callable function pointers. The host checks the supported
/// prefix before reading callbacks.
//! Parameters and Return Value
/// Export one version-negotiation symbol. Define the calling convention and allocator ownership in
/// the shared header.
/// Reject incompatible major versions or undersized tables. Keep reserved fields available for
/// additive changes.
//# Complete example  Guide/Examples/plugins/plugin_api.h

//! ================================================================
//! [2.04.09] OpaqueHandleABI
/// Header / Library  plugin_api.h · guide C ABI
///
//! Signature / Prototype
/// typedef void* OpaqueHandleABI;
///
//! Core Definition
/// An opaque token hides plugin-private representation. Memory is allocated and released by the
/// plugin that owns it.
//! Parameters and Return Value
/// Return a token only on successful creation. Pass it to compatible plugin operations and destroy
/// exactly once.
/// Null denotes acquisition failure in this example. The host does not dereference or free the
/// token.
//# Complete example  Guide/Examples/plugins/plugin_api.h

//! ================================================================
//! [2.04.10] LibrarySearchPolicy
/// Header / Library  plugin_api.h · guide C ABI
///
//! Signature / Prototype
/// struct LibrarySearchPolicy;
///
//! Core Definition
/// Validates the host's explicit module pathname and chooses safe loader flags. A deployment policy
/// controls dependency paths separately.
//! Parameters and Return Value
/// Provide an absolute path from trusted configuration. On ELF and Mach-O, audit RUNPATH or @rpath
/// and install names.
/// Rejects an invalid path and returns a loadable location or reports a loader failure.
//# Complete example  Guide/Examples/plugins/plugin_api.h
