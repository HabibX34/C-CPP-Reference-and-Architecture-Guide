//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Bounded loopback inference and SSE framing
//! ============================================================================
/// Target  Windows, Linux and macOS · libcurl and nlohmann JSON
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The standalone SSE test exercises chunk boundaries and rejection. The HTTP client needs a
/// compatible local chat server.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include "sse.hpp"
#include <string>
#include <vector>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    /// [5.01.13] SseDecoder: Buffers incomplete lines, combines data fields and emits complete
    /// server-sent events only at blank boundaries.
    SseDecoder parser;
    std::vector<std::string> events;
    auto sink = [&](std::string_view value) { events.emplace_back(value); };
    parser.feed(": comment\r\nda", sink);
    parser.feed("ta: a\r\ndata: b\r\n\r", sink);
    parser.feed("\ndata: [DONE]\n\n", sink);
    parser.finish();
    if (events != std::vector<std::string>{"a\nb", "[DONE]"})
        return 1;
    try {
        parser.feed("data: incomplete\n", sink);
        parser.finish();
        return 1;
    } catch (const std::runtime_error &) {
    }
    try {
        SseDecoder fresh;
        fresh.feed(std::string(128 * 1024 + 1, 'x'), sink);
        return 1;
    } catch (const std::length_error &) {
    }
    return 0;
}
