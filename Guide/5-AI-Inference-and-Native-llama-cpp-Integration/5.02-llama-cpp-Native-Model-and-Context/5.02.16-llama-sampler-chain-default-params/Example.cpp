//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.16] llama_sampler_chain_default_params — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Load a pinned-compatible model and context, apply the chat template, tokenize the
/// resulting text, then decode prompt and generated batches. The sampler chain owns added
/// samplers. Keep the model alive longer than the context and release both before the backend.
/// Expected result: Use an instruction model with a template supported by the pinned native
/// helper. Output is bounded and model-dependent.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/llama_native/main.cpp
/// Platform: Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// Build target: guide_5_02_16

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
        /// [5.02.01] llama_backend_init: Initializes backend support used by the process-wide llama
        /// runtime.
        llama_backend_init();
    }
    Backend(const Backend &) = delete;
    ~Backend() {
        /// [5.02.02] llama_backend_free: Shuts down backend state after inference objects are released.
        llama_backend_free();
    }
};
/// [5.02.24] NativeGenerationLoop: Formats chat, tokenizes, decodes the prompt, then samples and
/// decodes one token per step under explicit limits.
struct NativeGenerationLoop {
    static std::string run(const char *path, const std::string &prompt, std::stop_token stop = {}) {
        constexpr int cap = 512;
        constexpr int steps = 64;
        if (prompt.empty() || prompt.size() > 8192)
            throw std::length_error("prompt");
        /// [5.02.03] llama_model_default_params: Returns a default model-loading configuration. It
        /// includes device/offload and file-loading policy fields.
        auto model_params = llama_model_default_params();
        model_params.n_gpu_layers = 0;
        /// [5.02.06] llama_model_free: Releases the model and model-owned resources.
        std::unique_ptr<llama_model, decltype(&llama_model_free)> model(
            /// [5.02.04] llama_model_load_from_file: Loads or maps a GGUF model and initializes its tensors
            /// under the configured backend policy.
            llama_model_load_from_file(path, model_params), llama_model_free);
        if (!model)
            throw std::runtime_error("load GGUF");
        /// [5.02.05] llama_model_get_vocab: Borrows the vocabulary and tokenizer metadata from a loaded
        /// model.
        const auto *vocab = llama_model_get_vocab(model.get());
        const auto *tmpl = llama_model_chat_template(model.get(), nullptr);
        if (!vocab || !tmpl)
            throw std::runtime_error("model chat metadata missing");

        llama_chat_message message{"user", prompt.c_str()};
        /// [5.02.10] llama_chat_apply_template: Renders role/content messages with a supported chat
        /// template. The template is separate from tokenization.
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
            /// [5.02.11] llama_tokenize: Converts prompt bytes to vocabulary token IDs under the model's
            /// tokenizer.
            llama_tokenize(vocab, formatted.data(), bytes, tokens.data(), cap, true, true);
        if (n <= 0 || n > cap)
            throw std::runtime_error("prompt token budget");
        /// [5.02.07] llama_context_default_params: Returns default context configuration, including
        /// batching and memory policy.
        auto parameters = llama_context_default_params();
        parameters.n_ctx = 1024;
        parameters.n_batch = cap;
        /// [5.02.09] llama_free: Destroys context-owned evaluation resources.
        std::unique_ptr<llama_context, decltype(&llama_free)> context(
            /// [5.02.08] llama_init_from_model: Creates an inference context using a live model. A context
            /// holds mutable evaluation and sequence state.
            llama_init_from_model(model.get(), parameters), llama_free);
        if (!context || llama_n_ctx(context.get()) < static_cast<uint32_t>(n + steps))
            throw std::runtime_error("context capacity");

        /// [5.02.23] llama_sampler_free: Destroys a sampler or sampler chain with its owned stages.
        std::unique_ptr<llama_sampler, decltype(&llama_sampler_free)> sampler(
            //# [5.02.16] llama_sampler_chain_default_params: Returns defaults for a sampler chain.
            /// [5.02.17] llama_sampler_chain_init: Creates a chain to apply sampler stages in a specified
            /// order.
            llama_sampler_chain_init(llama_sampler_chain_default_params()), llama_sampler_free);
        if (!sampler)
            throw std::runtime_error("sampler chain");
        auto add = [&](llama_sampler *stage) {
            if (!stage)
                throw std::runtime_error("sampler allocation");
            /// [5.02.18] llama_sampler_chain_add: Appends a stage and transfers its ownership to the chain.
            llama_sampler_chain_add(sampler.get(), stage);
        };
        /// [5.02.19] llama_sampler_init_top_k: Constructs a stage that limits candidates to the
        /// highest-ranked tokens.
        add(llama_sampler_init_top_k(40));
        /// [5.02.20] llama_sampler_init_temp: Constructs a stage that adjusts the logits with temperature
        /// before distribution sampling.
        add(llama_sampler_init_temp(0.7f));
        /// [5.02.21] llama_sampler_init_dist: Constructs the final stochastic selection stage with the
        /// supplied seed.
        add(llama_sampler_init_dist(19));

        auto decode = [&](llama_token *data, int32_t count) {
            /// [5.02.13] llama_batch_get_one: Builds a borrowed single-sequence batch view over token IDs for
            /// the simple decode loop.
            /// [5.02.14] llama_decode: Evaluates a batch, advances sequence state and exposes logits for
            /// configured output tokens.
            const auto status = llama_decode(context.get(), llama_batch_get_one(data, count));
            if (status != 0)
                throw std::runtime_error("decode " + std::to_string(status));
        };
        if (stop.stop_requested())
            return {};
        decode(tokens.data(), n);
        std::string output;
        for (int step = 0; step < steps && !stop.stop_requested(); ++step) {
            /// [5.02.22] llama_sampler_sample: Samples from a selected logits row and accepts the token into
            /// sampler state according to the helper contract.
            auto token = llama_sampler_sample(sampler.get(), context.get(), -1);
            /// [5.02.15] llama_vocab_is_eog: Tests whether the vocabulary marks a token as end-of-generation.
            /// A model can have more than one stop token.
            if (llama_vocab_is_eog(vocab, token))
                break;
            char small[256];
            /// [5.02.12] llama_token_to_piece: Detokenizes one token into raw bytes. A token piece can
            /// contain part of a UTF-8 character.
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
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) try {
    if (argc != 3)
        return 2;
    const Backend backend;
    std::cout << NativeGenerationLoop::run(argv[1], argv[2]) << '\n';
    return std::cout ? 0 : 1;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
