//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Versioned C plugin and C++ loader
//! ============================================================================
/// Target  Windows, Linux and macOS · matching architecture
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The host validates the exported table and reads 41. Use matching MSVC x64 outputs in the Windows
/// recipe.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#ifndef CCREF_PLUGIN_API_H
#define CCREF_PLUGIN_API_H
#include <stdint.h>

#if defined(_WIN32)
#define CCREF_CALL __cdecl
#if defined(CCREF_PLUGIN_BUILD)
#define CCREF_EXPORT __declspec(dllexport)
#else
#define CCREF_EXPORT
#endif
#else
#define CCREF_CALL
#define CCREF_EXPORT __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

//# [2.04.09] OpaqueHandleABI: An opaque token hides plugin-private representation. Memory is
//# allocated and released by the plugin that owns it.
typedef void *OpaqueHandleABI;
/// [2.04.08] PluginApiV1: A size-and-version-prefixed table of C-callable function pointers. The
/// host checks the supported prefix before reading callbacks.
typedef struct PluginApiV1 PluginApiV1;
struct PluginApiV1 {
    uint32_t version;
    uint32_t size;
    OpaqueHandleABI(CCREF_CALL *create)(int32_t initial);
    int32_t(CCREF_CALL *read)(OpaqueHandleABI handle);
    void(CCREF_CALL *destroy)(OpaqueHandleABI handle);
};

CCREF_EXPORT const PluginApiV1 *CCREF_CALL ccref_plugin_api(uint32_t major);
typedef const PluginApiV1 *(CCREF_CALL *CcrefGetApi)(uint32_t major);

#ifdef __cplusplus
}
#endif
#endif
