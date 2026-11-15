//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.05] std::println
//! ============================================================================
/// <print> · C++23 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Writes a formatted record followed by a newline. The selected declarations are the formatted
/// overloads from the C++23 working draft. Buffering remains a property of the output stream and
/// implementation path.
//! Parameters and outcome
/// Input. A typed format plus its arguments. The FILE* form directs the record to the supplied
/// stream.
/// Outcome. Returns void. An output failure can throw system_error. Formatting and allocation
/// failures can propagate.
/// Language  C++23

//# Standalone source

#include <exception>
#include <print>

int main() {
    try {
        std::println("input={} output={}", 12, 18);
    } catch (const std::exception &) {
        return 1;
    }
}
