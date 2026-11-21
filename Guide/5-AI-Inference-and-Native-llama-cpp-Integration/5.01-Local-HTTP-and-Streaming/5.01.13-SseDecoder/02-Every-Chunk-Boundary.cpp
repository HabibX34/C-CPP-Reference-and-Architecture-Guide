//! [5.01.13] Feed an SSE stream at every possible two-chunk boundary
/// Build: cmake --build build --target guide_extra_fragmented_sse
/// Network callbacks can split a field name, a CRLF pair or a UTF-8 code point.
/// The parser therefore buffers bytes until a complete event is delimited.

#include "sse.hpp"
#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

int main() {
    /// These are UTF-8 bytes for delta; their split position is deliberately unrestricted.
    const std::string wire = ": heartbeat\r\ndata: token " "\xCE\xB4" "\r\n\r\ndata: [DONE]\n\n";
    const std::vector<std::string> expected{"token " "\xCE\xB4", "[DONE]"};
    for (std::size_t split = 0; split <= wire.size(); ++split) {
        SseDecoder decoder; /// Each trial owns independent partial-line state.
        std::vector<std::string> events;
        auto sink = [&](std::string_view event) {
            /// Copy the borrowed view before the parser reuses its internal event buffer.
            events.emplace_back(event);
        };
        const std::string_view bytes(wire);
        decoder.feed(bytes.substr(0, split), sink);
        decoder.feed(bytes.substr(split), sink);
        decoder.finish(); /// Reject a truncated event even if the transport reported EOF.
        if (events != expected)
            return 1;
    }
    //# Repeat with uniformly tiny chunks to cross many boundaries in one stream.
    for (std::size_t width : {1u, 2u, 3u, 7u}) {
        SseDecoder decoder;
        std::vector<std::string> events;
        auto sink = [&](std::string_view event) { events.emplace_back(event); };
        for (std::size_t offset = 0; offset < wire.size(); offset += width)
            decoder.feed(std::string_view(wire).substr(offset, std::min(width, wire.size() - offset)), sink);
        decoder.finish();
        if (events != expected)
            return 1;
    }
    return 0;
}
