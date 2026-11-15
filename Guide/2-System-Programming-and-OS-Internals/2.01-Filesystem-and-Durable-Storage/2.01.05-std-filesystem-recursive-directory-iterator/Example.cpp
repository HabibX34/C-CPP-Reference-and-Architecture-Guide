//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.01.05] std::filesystem::recursive_directory_iterator — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Use a fresh fixture directory. The program writes a four-byte record, inspects it,
/// publishes it by rename and removes its own files. A filesystem path is lexical data until an
/// operation uses it.
/// Expected result: A regular four-byte file is discovered and renamed, then the scratch tree is
/// removed.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/stdlib_fs/main.cpp
/// Platform: Windows, Linux and macOS
/// Build target: guide_2_01_05

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) try {
    if (argc != 2)
        return 2;
    /// [2.01.01] std::filesystem::path: Stores a pathname in the platform's native representation and
    /// provides lexical component operations. Construction does not open the path.
    const fs::path root{argv[1]};
    if (!fs::create_directory(root))
        throw std::runtime_error("choose a new directory");
    const fs::path input = root / "input" / "nested";
    /// [2.01.06] std::filesystem::create_directories: Creates missing path components, potentially
    /// through multiple filesystem calls.
    fs::create_directories(input);
    const fs::path staged = input / "stage";
    {
        std::ofstream stream(staged, std::ios::binary);
        stream << "R001";
        stream.close();
        if (!stream)
            throw std::runtime_error("write");
    }
    std::error_code ec;
    /// [2.01.02] std::filesystem::status: Obtains file type and permission information after
    /// following symlinks.
    const auto kind = fs::status(staged, ec);
    if (ec || !fs::is_regular_file(kind))
        return 1;
    /// [2.01.03] std::filesystem::file_size: Gets a regular file's logical size through filesystem
    /// metadata.
    const auto size = fs::file_size(staged, ec);
    if (ec || size != 4)
        return 1;
    std::size_t children = 0;
    /// [2.01.04] std::filesystem::directory_iterator: Traverses immediate directory entries using an
    /// input iterator. Enumeration order depends on the filesystem.
    for (const auto &entry : fs::directory_iterator(root)) {
        if (entry.is_directory())
            ++children;
    }
    std::size_t regular = 0;
    //# [2.01.05] std::filesystem::recursive_directory_iterator: Walks nested directories. Default
    //# options avoid descending through directory symlinks.
    for (const auto &entry : fs::recursive_directory_iterator(root)) {
        if (entry.is_regular_file())
            ++regular;
    }
    const auto published = input / "record";
    /// [2.01.08] std::filesystem::rename: Changes a namespace entry with POSIX-like rename semantics.
    /// A single-filesystem rename can provide atomic name visibility.
    fs::rename(staged, published, ec);
    if (ec || children != 1 || regular != 1)
        return 1;
    /// [2.01.07] std::filesystem::remove: Removes a file, link or empty directory entry. A symlink
    /// removal acts on the link.
    if (!fs::remove(published, ec) || ec)
        return 1;
    fs::remove(input);
    fs::remove(input.parent_path());
    fs::remove(root);
    return 0;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
