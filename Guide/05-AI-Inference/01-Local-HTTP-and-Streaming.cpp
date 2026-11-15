//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.01] Local HTTP and Streaming
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! libcurl Global and Easy Handles

//! ================================================================
//! [5.01.01] curl_global_init
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// CURLcode curl_global_init(long flags);
///
//! Core Definition
/// Initializes process-wide libcurl state and selected global dependencies.
//! Parameters and Return Value
/// Call with CURL_GLOBAL_DEFAULT before creating easy handles and before worker startup in this
/// example.
/// Returns CURLE_OK or an error. Balance each successful global initialization with cleanup.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.02] curl_global_cleanup
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// void curl_global_cleanup(void);
///
//! Core Definition
/// Releases a global initialization reference. Library state can be used by active transfers and
/// callbacks.
//! Parameters and Return Value
/// Call after all easy handles and transfer threads are done.
/// Returns void. Keep global lifecycle outside per-request objects.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.03] curl_easy_init
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// CURL* curl_easy_init(void);
///
//! Core Definition
/// Creates a configurable easy handle for one sequential transfer context.
//! Parameters and Return Value
/// Call after global initialization. Give the handle one active owner at a time.
/// Returns a handle or null. Clean it up even after a transfer fails.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.04] curl_easy_cleanup
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// void curl_easy_cleanup(CURL* handle);
///
//! Core Definition
/// Releases an easy handle and its resources. Protocol teardown can interact with callbacks as
/// documented.
//! Parameters and Return Value
/// Pass the owned inactive handle. Keep callback context and option-owned resources alive until
/// cleanup.
/// Returns void. The handle becomes invalid.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! Configure and Execute

//! ================================================================
//! [5.01.05] curl_easy_setopt
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// CURLcode curl_easy_setopt(CURL* handle, CURLoption option, ...);
///
//! Core Definition
/// Configures an option using an option-dependent variadic argument type. Some options copy data
/// and others borrow it.
//! Parameters and Return Value
/// Pass exactly the documented type and keep borrowed pointers valid through use. Check every
/// option result.
/// Returns CURLE_OK or a CURLcode. A successful set does not guarantee successful transfer.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.06] curl_easy_perform
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// CURLcode curl_easy_perform(CURL* handle);
///
//! Core Definition
/// Runs the configured transfer synchronously on the calling thread. Streaming callbacks can
/// execute many times.
//! Parameters and Return Value
/// Use a fully configured easy handle. Put blocking inference I/O on a worker when serving a GUI.
/// Returns the transport result. Check the HTTP status separately.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.07] curl_easy_getinfo
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// CURLcode curl_easy_getinfo(CURL* handle, CURLINFO info, ...);
///
//! Core Definition
/// Extracts typed transfer metadata, such as the HTTP response code. Output argument type depends
/// on the requested info.
//! Parameters and Return Value
/// Supply the right output pointer, such as long* for CURLINFO_RESPONSE_CODE.
/// Returns CURLcode and populates the output on success.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! Headers and Error Detail

//! ================================================================
//! [5.01.08] curl_slist_append
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// struct curl_slist* curl_slist_append(struct curl_slist* list, const char* string);
///
//! Core Definition
/// Adds a copy of a string to a libcurl list used for headers and similar options.
//! Parameters and Return Value
/// Pass the old list or null and a C string. Keep the old pointer until append succeeds.
/// Returns the updated list or null on failure. Existing list ownership remains with the caller.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.09] curl_slist_free_all
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// void curl_slist_free_all(struct curl_slist* list);
///
//! Core Definition
/// Releases all nodes and strings in a libcurl list.
//! Parameters and Return Value
/// Pass the list after every handle that borrows it has finished using it.
/// Returns void. Release each list once.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.10] curl_easy_strerror
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// const char* curl_easy_strerror(CURLcode errornum);
///
//! Core Definition
/// Maps a libcurl result to diagnostic text. Transfer-specific context can also be recorded through
/// an error buffer.
//! Parameters and Return Value
/// Pass the CURLcode from the failed operation.
/// Returns borrowed text. Do not free it.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! Callbacks and Cancellation

//! ================================================================
//! [5.01.11] CURLOPT_WRITEFUNCTION
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// size_t callback(char* ptr, size_t size, size_t nmemb, void* userdata);
///
//! Core Definition
/// Supplies arbitrary chunks of response bytes. Chunk boundaries can split UTF-8, lines and JSON
/// objects.
//! Parameters and Return Value
/// Set the callback and CURLOPT_WRITEDATA. Treat its input as a bounded byte range. Catch all C++
/// exceptions before returning to libcurl.
/// Return exactly size*nmemb to accept the data or a short result to abort. Parse full SSE events
/// after framing.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.12] CURLOPT_XFERINFOFUNCTION
/// Header / Library  <curl/curl.h> · CURL::libcurl
///
//! Signature / Prototype
/// int callback(void* userdata, curl_off_t dltotal, curl_off_t dlnow, curl_off_t ultotal, curl_off_t ulnow);
///
//! Core Definition
/// Receives progress updates and can request cancellation. Totals can be unknown.
//! Parameters and Return Value
/// Set CURLOPT_NOPROGRESS to 0L and the progress userdata. Keep callback work short.
/// Return zero to continue or nonzero to abort, typically yielding CURLE_ABORTED_BY_CALLBACK.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.13] SseDecoder
/// Header / Library  sse.hpp · guide SSE parser, C++20
///
//! Signature / Prototype
/// class SseDecoder;
///
//! Core Definition
/// Buffers incomplete lines, combines data fields and emits complete server-sent events only at
/// blank boundaries.
//! Parameters and Return Value
/// Supply arbitrary chunks and a sink. Set a per-line and event size budget and handle CRLF.
/// Emits complete messages. Oversize and truncated streams report errors. The test covers split
/// events.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! Typed JSON and Serialization

//! ================================================================
//! [5.01.14] nlohmann::json
/// Header / Library  <nlohmann/json.hpp> · nlohmann_json::nlohmann_json
///
//! Signature / Prototype
/// using json = basic_json<>;
///
//! Core Definition
/// A dynamically typed JSON value tree. Object keys, strings and containers can allocate.
//! Parameters and Return Value
/// Build a typed request at the application boundary and validate untrusted response types before
/// extraction.
/// Construction, parsing and access can throw JSON or allocation errors. Do not infer zero
/// allocation from move semantics.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.15] json::dump
/// Header / Library  <nlohmann/json.hpp> · nlohmann_json::nlohmann_json
///
//! Signature / Prototype
/// string_t dump(int indent = -1, char indent_char = ' ', bool ensure_ascii = false, error_handler_t error_handler = error_handler_t::strict) const;
///
//! Core Definition
/// Serializes the JSON value to an owned string. Compact formatting minimizes serialized
/// characters.
//! Parameters and Return Value
/// Select indentation and UTF-8 error policy. Hold the returned buffer through the curl transfer.
/// Returns a string. Invalid UTF-8 can throw under strict policy. Serialization can allocate.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.16] json::parse
/// Header / Library  <nlohmann/json.hpp> · nlohmann_json::nlohmann_json
///
//! Signature / Prototype
/// template<class InputType> static basic_json parse(InputType&& i, parser_callback_t cb = nullptr, bool allow_exceptions = true, bool ignore_comments = false);
///
//! Core Definition
/// Parses a complete JSON value. The shown overload is pinned to nlohmann/json 3.11.3.
//! Parameters and Return Value
/// Pass the entire framed data event. Set an explicit error policy for malformed content.
/// Returns JSON. With exceptions disabled, malformed input can yield a discarded value.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.17] json::get
/// Header / Library  <nlohmann/json.hpp> · nlohmann_json::nlohmann_json
///
//! Signature / Prototype
/// template<class ValueTypeCV, class ValueType = detail::uncvref_t<ValueTypeCV>> constexpr auto get() const noexcept(noexcept(std::declval<const basic_json_t&>().template get_impl<ValueType>(detail::priority_tag<4>{}))) -> decltype(std::declval<const basic_json_t&>().template get_impl<ValueType>(detail::priority_tag<4>{}));
///
//! Core Definition
/// Converts the value using the requested JSON serializer path. The pinned declaration uses
/// internal overload resolution.
//! Parameters and Return Value
/// Request a supported C++ type after validating JSON kind and any numerical range.
/// Returns a value of the selected type. Type errors can throw when conversion does not match the
/// JSON value.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! Local API and Policy

//! ================================================================
//! [5.01.18] ChatCompletionRequest
/// Header / Library  main.cpp · guide HTTP client
///
//! Signature / Prototype
/// struct ChatCompletionRequest;
///
//! Core Definition
/// Owns model ID, prompt and generation budget and renders a JSON request for the local chat API.
//! Parameters and Return Value
/// Supply bounded model and prompt strings and a positive token cap. Keep chat roles explicit.
/// Returns the serialized payload or throws validation or allocation errors.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.19] StreamChunk
/// Header / Library  main.cpp · guide HTTP client
///
//! Signature / Prototype
/// struct StreamChunk;
///
//! Core Definition
/// Holds a parsed delta or terminal event from the streaming protocol. Chunk granularity follows
/// the server.
//! Parameters and Return Value
/// Pass an SSE data record into the parser. Treat finish and error fields separately from content.
/// Produces a delta, terminal indication or a parse/contract error.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.20] InferenceClient
/// Header / Library  main.cpp · guide HTTP client
///
//! Signature / Prototype
/// struct InferenceClient;
///
//! Core Definition
/// Runs a loopback HTTP POST, frames streaming data and enforces transport, body and request
/// budgets.
//! Parameters and Return Value
/// Pass a validated endpoint, request and cancellation token. Keep it off a GUI thread.
/// Returns assembled text after HTTP and stream checks. Distinguishes cancellation, transport
/// failure and invalid data.
//# Complete example  Guide/Examples/http_inference/main.cpp

//! ================================================================
//! [5.01.21] LoopbackEndpointPolicy
/// Header / Library  main.cpp · guide HTTP client
///
//! Signature / Prototype
/// struct LoopbackEndpointPolicy;
///
//! Core Definition
/// Builds a fixed loopback URL and keeps proxying and redirect policy explicit.
//! Parameters and Return Value
/// Supply a nonzero loopback port in range. Keep scheme and route under program control.
/// Returns the URL or rejects the port. A local endpoint still has a user/process trust boundary.
//# Complete example  Guide/Examples/http_inference/main.cpp
