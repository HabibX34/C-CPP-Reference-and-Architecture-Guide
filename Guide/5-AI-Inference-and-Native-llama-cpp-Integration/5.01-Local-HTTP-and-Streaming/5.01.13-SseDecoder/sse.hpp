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

#pragma once
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

//# [5.01.13] SseDecoder: Buffers incomplete lines, combines data fields and emits complete
//# server-sent events only at blank boundaries.
class SseDecoder {
  public:
    template <class Sink> void feed(std::string_view bytes, Sink &&sink) {
        for (char c : bytes) {
            if (c == '\n') {
                if (!line_.empty() && line_.back() == '\r')
                    line_.pop_back();
                if (line_.empty()) {
                    if (has_data_)
                        sink(std::string_view(data_));
                    data_.clear();
                    has_data_ = false;
                } else if (line_ == "data" || line_.starts_with("data:")) {
                    std::string_view field(line_);
                    field.remove_prefix(line_ == "data" ? 4 : 5);
                    if (field.starts_with(' '))
                        field.remove_prefix(1);
                    if (data_.size() + field.size() + std::size_t(has_data_) > limit)
                        throw std::length_error("SSE event budget");
                    if (has_data_)
                        data_.push_back('\n');
                    data_.append(field);
                    has_data_ = true;
                }
                line_.clear();
            } else {
                if (line_.size() == limit)
                    throw std::length_error("SSE line budget");
                line_.push_back(c);
            }
        }
    }
    void finish() const {
        if (!line_.empty() || has_data_)
            throw std::runtime_error("truncated SSE event");
    }

  private:
    static constexpr std::size_t limit = 128 * 1024;
    std::string line_, data_;
    bool has_data_{};
};
