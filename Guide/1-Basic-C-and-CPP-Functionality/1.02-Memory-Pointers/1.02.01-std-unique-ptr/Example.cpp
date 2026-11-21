//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.01] std::unique_ptr
//! ============================================================================
/// <memory> · C++ standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Owns one pointer with a deleter. Move transfers that ownership. The managed pointer and the
/// deleter determine representation. The array specialization uses array destruction and provides
/// indexing.
//! Parameters and outcome
/// Input. Wrap a pointer only when this instance takes ownership and the deleter matches its
/// acquisition API. Deleters used during cleanup must avoid throwing.
/// Outcome. get borrows. release relinquishes ownership and returns the pointer without invoking
/// the deleter. reset replaces and disposes of the previous object.
/// Language  C++20
/// Run arguments  scratch.txt

//# Standalone source

#include <cstdio>
#include <memory>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    //# [1.02.01] std::unique_ptr: Owns one pointer with a deleter. Move transfers that ownership. The
    //# managed pointer and the deleter determine representation. The array specialization uses array
    //# destruction and provides indexing.
    using File = std::unique_ptr<std::FILE, int (*)(std::FILE *)>;
    File file{std::fopen(argv[1], "wb"), &std::fclose};
    if (!file)
        return 1;
    if (std::fputs("record\n", file.get()) == EOF)
        return 1;
    return std::fclose(file.release()) == 0 ? 0 : 1;
}
