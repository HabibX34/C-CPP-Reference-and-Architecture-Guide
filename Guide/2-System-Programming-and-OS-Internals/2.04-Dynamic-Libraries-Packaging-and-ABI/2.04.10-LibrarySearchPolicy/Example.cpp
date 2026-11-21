//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.04.10] LibrarySearchPolicy — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Resolve a versioned C ABI table rather than a C++ class. Validate its size and
/// function pointers before calling. Destroy plugin-owned objects before unloading the module
/// that contains their code.
/// Expected result: The host validates the exported table and reads 41. Use matching MSVC x64
/// outputs in the Windows recipe.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/plugins/host.cpp
/// Platform: Windows, Linux and macOS · matching architecture
/// Build target: guide_2_04_10

#include "plugin_api.h"
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#ifdef _WIN32
#include "win_handle.hpp"
#else
#include <dlfcn.h>
#endif

//# [2.04.10] LibrarySearchPolicy: Validates the host's explicit module pathname and chooses safe
//# loader flags. A deployment policy controls dependency paths separately.
struct LibrarySearchPolicy {
    static std::filesystem::path check(std::filesystem::path p) {
        if (!p.is_absolute())
            throw std::invalid_argument("expected trusted absolute path");
        return p.lexically_normal();
    }
};

class Library {
  public:
    explicit Library(const std::filesystem::path &file) {
        const auto path = LibrarySearchPolicy::check(file);
#ifdef _WIN32
        /// [2.04.01] LoadLibraryExW: Loads a module and its dependencies under the specified loader
        /// policy. Initialization can run during load.
        h = LoadLibraryExW(path.c_str(), nullptr,
                           LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
        if (!h)
            win_error("LoadLibraryExW");
#else
        /// [2.04.04] dlopen: Loads a shared object into the process under the selected resolution and
        /// visibility policy. Initializers can execute.
        h = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
        if (!h)
            /// [2.04.06] dlerror: Obtains and clears the pending dynamic-loader error diagnostic. Later calls
            /// can invalidate its storage.
            throw std::runtime_error(dlerror());
#endif
    }
    Library(const Library &) = delete;
    ~Library() {
#ifdef _WIN32
        /// [2.04.03] FreeLibrary: Decrements the loader reference count and can unload the module.
        FreeLibrary(h);
#else
        /// [2.04.07] dlclose: Releases a dynamic-loader reference. Unloading is contingent on remaining
        /// references and implementation behavior.
        dlclose(h);
#endif
    }
    CcrefGetApi find() const {
#ifdef _WIN32
        /// [2.04.02] GetProcAddress: Resolves a module export by exact narrow name or documented ordinal.
        auto address = GetProcAddress(h, "ccref_plugin_api");
        if (!address)
            win_error("GetProcAddress");
#else
        (void)dlerror();
        /// [2.04.05] dlsym: Resolves a symbol in the loader's lookup scope. Its address can be null
        /// without reporting a lookup error in some cases.
        auto address = dlsym(h, "ccref_plugin_api");
        if (const char *diagnostic = dlerror())
            throw std::runtime_error(diagnostic);
        if (!address)
            throw std::runtime_error("null export");
#endif
        return reinterpret_cast<CcrefGetApi>(address);
    }

  private:
#ifdef _WIN32
    HMODULE h{};
#else
    void *h{};
#endif
};

int verify(const std::filesystem::path &file) {
    const Library library(file);
    const auto *api = library.find()(1);
    /// [2.04.08] PluginApiV1: A size-and-version-prefixed table of C-callable function pointers. The
    /// host checks the supported prefix before reading callbacks.
    if (!api || api->version != 1 || api->size < sizeof(PluginApiV1) || !api->create ||
        !api->read || !api->destroy)
        return 1;
    std::unique_ptr<void, decltype(api->destroy)> item(api->create(41), api->destroy);
    return item && api->read(item.get()) == 41 ? 0 : 1;
}

#ifdef _WIN32
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int wmain(int argc, wchar_t **argv) try {
#else
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) try {
#endif
    return argc == 2 ? verify(argv[1]) : 2;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
