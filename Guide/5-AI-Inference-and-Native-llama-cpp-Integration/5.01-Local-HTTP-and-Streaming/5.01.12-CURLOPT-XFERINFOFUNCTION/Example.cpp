//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01.12] CURLOPT_XFERINFOFUNCTION — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: JSON serialization and parsing allocate; they are not zero-overhead operations. Keep
/// the request bytes alive through curl_easy_perform. The write callback receives arbitrary byte
/// fragments, not complete SSE records, and must not throw through libcurl's C stack.
/// Expected result: The standalone SSE test exercises chunk boundaries and rejection. The HTTP
/// client needs a compatible local chat server.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/http_inference/main.cpp
/// Platform: Windows, Linux and macOS · libcurl and nlohmann JSON
/// Build target: guide_5_01_12

#include "sse.hpp"
#include <charconv>
#include <curl/curl.h>
#include <exception>
#include <iostream>
#include <limits>
#include <memory>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <stop_token>
#include <string>

/// [5.01.14] nlohmann::json: A dynamically typed JSON value tree. Object keys, strings and
/// containers can allocate.
using Json = nlohmann::json;

void check(CURLcode code) {
    if (code != CURLE_OK)
        /// [5.01.10] curl_easy_strerror: Maps a libcurl result to diagnostic text. Transfer-specific
        /// context can also be recorded through an error buffer.
        throw std::runtime_error(curl_easy_strerror(code));
}
struct CurlRuntime {
    CurlRuntime() {
        /// [5.01.01] curl_global_init: Initializes process-wide libcurl state and selected global
        /// dependencies.
        check(curl_global_init(CURL_GLOBAL_DEFAULT));
    }
    CurlRuntime(const CurlRuntime &) = delete;
    ~CurlRuntime() {
        /// [5.01.02] curl_global_cleanup: Releases a global initialization reference. Library state can
        /// be used by active transfers and callbacks.
        curl_global_cleanup();
    }
};
/// [5.01.21] LoopbackEndpointPolicy: Builds a fixed loopback URL and keeps proxying and redirect
/// policy explicit.
struct LoopbackEndpointPolicy {
    static std::string url(unsigned port) {
        if (!port || port > 65535)
            throw std::invalid_argument("port");
        return "http://127.0.0.1:" + std::to_string(port) + "/v1/chat/completions";
    }
};
/// [5.01.18] ChatCompletionRequest: Owns model ID, prompt and generation budget and renders a
/// JSON request for the local chat API.
struct ChatCompletionRequest {
    std::string model, prompt;
    int max_tokens;
    std::string serialize() const {
        if (model.empty() || model.size() > 128 || prompt.size() > 32768 || max_tokens < 1 ||
            max_tokens > 1024)
            throw std::invalid_argument("request");
        return Json{{"model", model},
                    {"stream", true},
                    {"max_tokens", max_tokens},
                    {"messages", Json::array({{{"role", "user"}, {"content", prompt}}})}}
            /// [5.01.15] json::dump: Serializes the JSON value to an owned string. Compact formatting
            /// minimizes serialized characters.
            .dump();
    }
};
/// [5.01.19] StreamChunk: Holds a parsed delta or terminal event from the streaming protocol.
/// Chunk granularity follows the server.
struct StreamChunk {
    std::string delta;
    bool done = false;
    /// [5.01.16] json::parse: Parses a complete JSON value. The shown overload is pinned to
    /// nlohmann/json 3.11.3.
    static StreamChunk parse(std::string_view data) {
        if (data == "[DONE]")
            return {{}, true};
        const auto parsed = Json::parse(data);
        if (!parsed.is_object() || parsed.contains("error"))
            throw std::runtime_error("server error event");
        const auto &choices = parsed.at("choices");
        if (!choices.is_array())
            throw std::runtime_error("invalid choices");
        if (choices.empty())
            return {};
        const auto &delta = choices.at(0).at("delta");
        if (!delta.is_object())
            throw std::runtime_error("invalid delta");
        const auto item = delta.find("content");
        if (item == delta.end() || item->is_null())
            return {};
        if (!item->is_string())
            throw std::runtime_error("invalid content");
        /// [5.01.17] json::get: Converts the value using the requested JSON serializer path. The pinned
        /// declaration uses internal overload resolution.
        return {item->get<std::string>(), false};
    }
};
struct Receiver {
    static constexpr std::size_t budget = 2 * 1024 * 1024;
    /// [5.01.13] SseDecoder: Buffers incomplete lines, combines data fields and emits complete
    /// server-sent events only at blank boundaries.
    SseDecoder decoder;
    std::string output;
    std::exception_ptr failure;
    std::size_t received{};
    bool done{};
    std::stop_token stop;
    static std::size_t write(char *ptr, std::size_t size, std::size_t nmemb,
                             void *opaque) noexcept {
        auto &r = *static_cast<Receiver *>(opaque);
        try {
            if (size && nmemb > (budget - r.received) / size)
                throw std::length_error("response budget");
            const auto count = size * nmemb;
            r.received += count;
            r.decoder.feed({ptr, count}, [&](std::string_view event) {
                if (r.done)
                    throw std::runtime_error("event after completion");
                auto chunk = StreamChunk::parse(event);
                r.done = chunk.done;
                r.output += chunk.delta;
            });
            return count;
        } catch (...) {
            r.failure = std::current_exception();
            return 0;
        }
    }
    static int progress(void *opaque, curl_off_t, curl_off_t, curl_off_t, curl_off_t) noexcept {
        return static_cast<const Receiver *>(opaque)->stop.stop_requested() ? 1 : 0;
    }
};
/// [5.01.20] InferenceClient: Runs a loopback HTTP POST, frames streaming data and enforces
/// transport, body and request budgets.
struct InferenceClient {
    static std::string run(unsigned port, const ChatCompletionRequest &request,
                           std::stop_token stop = {}) {
        const auto url = LoopbackEndpointPolicy::url(port);
        const auto payload = request.serialize();
        Receiver receiver;
        receiver.stop = stop;
        /// [5.01.09] curl_slist_free_all: Releases all nodes and strings in a libcurl list.
        using Headers = std::unique_ptr<curl_slist, decltype(&curl_slist_free_all)>;
        /// [5.01.08] curl_slist_append: Adds a copy of a string to a libcurl list used for headers and
        /// similar options.
        Headers headers(curl_slist_append(nullptr, "Content-Type: application/json"),
                        curl_slist_free_all);
        if (!headers)
            throw std::bad_alloc();
        auto *extended = curl_slist_append(headers.get(), "Accept: text/event-stream");
        if (!extended)
            throw std::bad_alloc();
        (void)headers.release();
        headers.reset(extended);
        /// [5.01.03] curl_easy_init: Creates a configurable easy handle for one sequential transfer
        /// context.
        /// [5.01.04] curl_easy_cleanup: Releases an easy handle and its resources. Protocol teardown can
        /// interact with callbacks as documented.
        std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> easy(curl_easy_init(),
                                                                 curl_easy_cleanup);
        if (!easy)
            throw std::bad_alloc();
        auto *c = easy.get();
        /// [5.01.05] curl_easy_setopt: Configures an option using an option-dependent variadic argument
        /// type. Some options copy data and others borrow it.
        check(curl_easy_setopt(c, CURLOPT_URL, url.c_str()));
        check(curl_easy_setopt(c, CURLOPT_PROTOCOLS_STR, "http"));
        check(curl_easy_setopt(c, CURLOPT_NOPROXY, "*"));
        check(curl_easy_setopt(c, CURLOPT_FOLLOWLOCATION, 0L));
        check(curl_easy_setopt(c, CURLOPT_HTTPHEADER, headers.get()));
        check(curl_easy_setopt(c, CURLOPT_POSTFIELDS, payload.data()));
        check(curl_easy_setopt(c, CURLOPT_POSTFIELDSIZE_LARGE,
                               static_cast<curl_off_t>(payload.size())));
        check(curl_easy_setopt(c, CURLOPT_NOSIGNAL, 1L));
        check(curl_easy_setopt(c, CURLOPT_CONNECTTIMEOUT_MS, 2000L));
        check(curl_easy_setopt(c, CURLOPT_TIMEOUT_MS, 120000L));
        /// [5.01.11] CURLOPT_WRITEFUNCTION: Supplies arbitrary chunks of response bytes. Chunk boundaries
        /// can split UTF-8, lines and JSON objects.
        check(curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, &Receiver::write));
        check(curl_easy_setopt(c, CURLOPT_WRITEDATA, &receiver));
        check(curl_easy_setopt(c, CURLOPT_NOPROGRESS, 0L));
        //# [5.01.12] CURLOPT_XFERINFOFUNCTION: Receives progress updates and can request cancellation.
        //# Totals can be unknown.
        check(curl_easy_setopt(c, CURLOPT_XFERINFOFUNCTION, &Receiver::progress));
        check(curl_easy_setopt(c, CURLOPT_XFERINFODATA, &receiver));
        /// [5.01.06] curl_easy_perform: Runs the configured transfer synchronously on the calling thread.
        /// Streaming callbacks can execute many times.
        const auto outcome = curl_easy_perform(c);
        long status = 0;
        /// [5.01.07] curl_easy_getinfo: Extracts typed transfer metadata, such as the HTTP response code.
        /// Output argument type depends on the requested info.
        check(curl_easy_getinfo(c, CURLINFO_RESPONSE_CODE, &status));
        if (status && (status < 200 || status >= 300))
            throw std::runtime_error("HTTP " + std::to_string(status));
        if (receiver.failure)
            std::rethrow_exception(receiver.failure);
        check(outcome);
        if (!status)
            throw std::runtime_error("missing HTTP status");
        receiver.decoder.finish();
        if (!receiver.done)
            throw std::runtime_error("missing completion marker");
        return std::move(receiver.output);
    }
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) try {
    if (argc != 4)
        return 2;
    const std::string_view port(argv[1]);
    unsigned number{};
    const auto end = port.data() + port.size();
    const auto parsed = std::from_chars(port.data(), end, number);
    if (parsed.ec != std::errc{} || parsed.ptr != end)
        return 2;
    const CurlRuntime runtime;
    std::cout << InferenceClient::run(number, {argv[2], argv[3], 128}) << '\n';
    return std::cout ? 0 : 1;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
