//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.03] _pclose — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: popen and _popen create a shell-connected stream; their calls are synchronous at the
/// caller. Waiting on pclose can block. Use the explicit asynchronous process runner for
/// cancellation and independent stdin, stdout and stderr.
/// Expected result: A worker reads READY from fixed shell text and validates the command status.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/crt_pipes/main.cpp
/// Platform: Windows console, Linux and macOS
/// Build target: guide_3_01_03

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
    /// [3.01.01] _popen: Runs a command through the CRT command processor and returns one direction
    /// of a pipe. Opening, reading and close/wait can block.
    /// [3.01.02] _wpopen: Provides the wide Windows CRT command and mode entry point. Its stream
    /// still transfers data according to its selected text or binary mode.
    FILE *stream = wide ? _wpopen(L"echo READY", L"r") : _popen("echo READY", "r");
    //# [3.01.03] _pclose: Closes the CRT pipe stream and waits for the command processor associated
    //# with it.
    const auto close = &_pclose;
#else
    (void)wide;
    /// [3.01.04] popen: Starts a POSIX shell command and exposes one direction of its standard
    /// stream. The command string is shell syntax.
    FILE *stream = popen("printf 'READY\\n'", "r");
    /// [3.01.05] pclose: Closes the pipe and waits for the associated command processor.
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

/// Entry point: zero means success; nonzero reports usage or a failed contract.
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
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
