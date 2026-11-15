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

#include "plugin_api.h"
#include <stdlib.h>

/// [2.04.09] OpaqueHandleABI: An opaque token hides plugin-private representation. Memory is
/// allocated and released by the plugin that owns it.
static OpaqueHandleABI CCREF_CALL create(int32_t initial) {
    int32_t *object = malloc(sizeof *object);
    if (object)
        *object = initial;
    return object;
}

static int32_t CCREF_CALL read_value(OpaqueHandleABI object) {
    return *(const int32_t *)object;
}

static void CCREF_CALL destroy(OpaqueHandleABI object) {
    free(object);
}

/// [2.04.08] PluginApiV1: A size-and-version-prefixed table of C-callable function pointers. The
/// host checks the supported prefix before reading callbacks.
const PluginApiV1 *CCREF_CALL ccref_plugin_api(uint32_t major) {
    static const PluginApiV1 api = {1, sizeof(PluginApiV1), create, read_value, destroy};
    return major == 1 ? &api : NULL;
}
