//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Asynchronous wrapper for a one direction CRT pipe
//! ============================================================================
/// Target  Windows console, Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// A worker reads READY from fixed shell text and validates the command status.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include <array>
#include <cstdio>
#include <future>
#include <iostream>
#include <stdexcept>
#include <string>
#ifndef _WIN32
#include <sys/wait.h>
#endif

std::string run(bool wide) {
#ifdef _WIN32
    FILE *stream = wide ? _wpopen(L"echo READY", L"r") : _popen("echo READY", "r");
    const auto close = &_pclose;
#else
    (void)wide;
    FILE *stream = popen("printf 'READY\\n'", "r");
    const auto close = &pclose;
#endif
    if (!stream)
        throw std::runtime_error("open CRT pipe");
    std::array<char, 64> line{};
    const bool ok = std::fgets(line.data(), static_cast<int>(line.size()), stream);
    const bool error = std::ferror(stream) != 0;
    const int status = close(stream);
#ifdef _WIN32
    const bool exited = status == 0;
#else
    const bool exited = status >= 0 && WIFEXITED(status) && WEXITSTATUS(status) == 0;
#endif
    if (!ok || error || !exited)
        throw std::runtime_error("command failed");
    return line.data();
}

int main() try {
    auto first = std::async(std::launch::async, run, false);
    if (!first.get().starts_with("READY"))
        return 1;
#ifdef _WIN32
    auto second = std::async(std::launch::async, run, true);
    if (!second.get().starts_with("READY"))
        return 1;
#endif
    return 0;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
