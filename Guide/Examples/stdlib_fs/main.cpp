//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Portable filesystem traversal and publish
//! ============================================================================
/// Target  Windows, Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// A regular four-byte file is discovered and renamed, then the scratch tree is removed.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

int main(int argc, char **argv) try {
    if (argc != 2)
        return 2;
    const fs::path root{argv[1]};
    if (!fs::create_directory(root))
        throw std::runtime_error("choose a new directory");
    const fs::path input = root / "input" / "nested";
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
    const auto kind = fs::status(staged, ec);
    if (ec || !fs::is_regular_file(kind))
        return 1;
    const auto size = fs::file_size(staged, ec);
    if (ec || size != 4)
        return 1;
    std::size_t children = 0;
    for (const auto &entry : fs::directory_iterator(root)) {
        if (entry.is_directory())
            ++children;
    }
    std::size_t regular = 0;
    for (const auto &entry : fs::recursive_directory_iterator(root)) {
        if (entry.is_regular_file())
            ++regular;
    }
    const auto published = input / "record";
    fs::rename(staged, published, ec);
    if (ec || children != 1 || regular != 1)
        return 1;
    if (!fs::remove(published, ec) || ec)
        return 1;
    fs::remove(input);
    fs::remove(input.parent_path());
    fs::remove(root);
    return 0;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
