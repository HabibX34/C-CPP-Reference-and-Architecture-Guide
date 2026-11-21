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
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#ifdef _WIN32
#include "win_handle.hpp"
#else
#include <dlfcn.h>
#endif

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
        h = LoadLibraryExW(path.c_str(), nullptr,
                           LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
        if (!h)
            win_error("LoadLibraryExW");
#else
        h = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
        if (!h)
            throw std::runtime_error(dlerror());
#endif
    }
    Library(const Library &) = delete;
    ~Library() {
#ifdef _WIN32
        FreeLibrary(h);
#else
        dlclose(h);
#endif
    }
    CcrefGetApi find() const {
#ifdef _WIN32
        auto address = GetProcAddress(h, "ccref_plugin_api");
        if (!address)
            win_error("GetProcAddress");
#else
        (void)dlerror();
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
    if (!api || api->version != 1 || api->size < sizeof(PluginApiV1) || !api->create ||
        !api->read || !api->destroy)
        return 1;
    std::unique_ptr<void, decltype(api->destroy)> item(api->create(41), api->destroy);
    return item && api->read(item.get()) == 41 ? 0 : 1;
}

#ifdef _WIN32
int wmain(int argc, wchar_t **argv) try {
#else
int main(int argc, char **argv) try {
#endif
    return argc == 2 ? verify(argv[1]) : 2;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
