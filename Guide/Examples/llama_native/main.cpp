//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Native GGUF chat and sampling loop
//! ============================================================================
/// Target  Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// Use an instruction model with a template supported by the pinned native helper. Output is
/// bounded and model-dependent.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <llama.h>
#include <memory>
#include <stdexcept>
#include <stop_token>
#include <string>
#include <vector>

struct Backend {
    Backend() {
        llama_backend_init();
    }
    Backend(const Backend &) = delete;
    ~Backend() {
        llama_backend_free();
    }
};
struct NativeGenerationLoop {
    static std::string run(const char *path, const std::string &prompt, std::stop_token stop = {}) {
        constexpr int cap = 512;
        constexpr int steps = 64;
        if (prompt.empty() || prompt.size() > 8192)
            throw std::length_error("prompt");
        auto model_params = llama_model_default_params();
        model_params.n_gpu_layers = 0;
        std::unique_ptr<llama_model, decltype(&llama_model_free)> model(
            llama_model_load_from_file(path, model_params), llama_model_free);
        if (!model)
            throw std::runtime_error("load GGUF");
        const auto *vocab = llama_model_get_vocab(model.get());
        const auto *tmpl = llama_model_chat_template(model.get(), nullptr);
        if (!vocab || !tmpl)
            throw std::runtime_error("model chat metadata missing");

        llama_chat_message message{"user", prompt.c_str()};
        const auto required = llama_chat_apply_template(tmpl, &message, 1, true, nullptr, 0);
        if (required <= 0 || required > 32768)
            throw std::runtime_error("chat template");
        std::vector<char> formatted(static_cast<std::size_t>(required) + 1);
        const auto bytes = llama_chat_apply_template(tmpl, &message, 1, true, formatted.data(),
                                                     static_cast<int32_t>(formatted.size()));
        if (bytes != required)
            throw std::runtime_error("chat template size");

        std::vector<llama_token> tokens(cap);
        const auto n =
            llama_tokenize(vocab, formatted.data(), bytes, tokens.data(), cap, true, true);
        if (n <= 0 || n > cap)
            throw std::runtime_error("prompt token budget");
        auto parameters = llama_context_default_params();
        parameters.n_ctx = 1024;
        parameters.n_batch = cap;
        std::unique_ptr<llama_context, decltype(&llama_free)> context(
            llama_init_from_model(model.get(), parameters), llama_free);
        if (!context || llama_n_ctx(context.get()) < static_cast<uint32_t>(n + steps))
            throw std::runtime_error("context capacity");

        std::unique_ptr<llama_sampler, decltype(&llama_sampler_free)> sampler(
            llama_sampler_chain_init(llama_sampler_chain_default_params()), llama_sampler_free);
        if (!sampler)
            throw std::runtime_error("sampler chain");
        auto add = [&](llama_sampler *stage) {
            if (!stage)
                throw std::runtime_error("sampler allocation");
            llama_sampler_chain_add(sampler.get(), stage);
        };
        add(llama_sampler_init_top_k(40));
        add(llama_sampler_init_temp(0.7f));
        add(llama_sampler_init_dist(19));

        auto decode = [&](llama_token *data, int32_t count) {
            const auto status = llama_decode(context.get(), llama_batch_get_one(data, count));
            if (status != 0)
                throw std::runtime_error("decode " + std::to_string(status));
        };
        if (stop.stop_requested())
            return {};
        decode(tokens.data(), n);
        std::string output;
        for (int step = 0; step < steps && !stop.stop_requested(); ++step) {
            auto token = llama_sampler_sample(sampler.get(), context.get(), -1);
            if (llama_vocab_is_eog(vocab, token))
                break;
            char small[256];
            auto size = llama_token_to_piece(vocab, token, small, sizeof small, 0, false);
            if (size >= 0)
                output.append(small, static_cast<std::size_t>(size));
            else {
                if (size < -16384)
                    throw std::length_error("token piece");
                std::string piece(static_cast<std::size_t>(-size), '\0');
                size = llama_token_to_piece(vocab, token, piece.data(),
                                            static_cast<int32_t>(piece.size()), 0, false);
                if (size < 0 || static_cast<std::size_t>(size) > piece.size())
                    throw std::runtime_error("token piece");
                output.append(piece.data(), static_cast<std::size_t>(size));
            }
            if (step + 1 < steps && !stop.stop_requested())
                decode(&token, 1);
        }
        return output;
    }
};
int main(int argc, char **argv) try {
    if (argc != 3)
        return 2;
    const Backend backend;
    std::cout << NativeGenerationLoop::run(argv[1], argv[2]) << '\n';
    return std::cout ? 0 : 1;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
