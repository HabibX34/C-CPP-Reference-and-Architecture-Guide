//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.13] std::FILE
//! ============================================================================
/// <cstdio> · C standard I/O through the C++ library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Represents C stream state, which can include buffering, an orientation, position and error
/// indicators. Obtain pointers from the runtime. Copying an underlying FILE object cannot duplicate
/// the stream contract.
//! Parameters and outcome
/// Input. Pass a valid FILE* to a compatible operation while the stream is open.
/// Outcome. An owning caller closes a stream it opened. stdout, stdin and stderr are
/// runtime-provided streams.
/// Language  C++20
/// Run arguments  scratch.txt

//# Standalone source

#include <cstdio>
#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    //# [1.01.13] std::FILE: Represents C stream state, which can include buffering, an orientation,
    //# position and error indicators. Obtain pointers from the runtime. Copying an underlying FILE
    //# object cannot duplicate the stream contract.
    using File = std::unique_ptr<std::FILE, int (*)(std::FILE *)>;
    File log{std::fopen(argv[1], "wb"), &std::fclose};
    if (!log || std::fputs("ready\n", log.get()) == EOF)
        return 1;
    return std::fclose(log.release()) == 0 ? 0 : 1;
}
