//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.17] llama_sampler_chain_init
//! ============================================================================
/// Index category: Sampler Chain Lifecycle
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// struct llama_sampler* llama_sampler_chain_init(struct llama_sampler_chain_params params);

//! Definition and cost
/// Creates a chain to apply sampler stages in a specified order.

//! Parameters, return value and failure states
/// Pass initialized parameters. Add filtering stages before the final selection stage.
/// Returns an owning sampler-chain pointer.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_17
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.17-llama-sampler-chain-init/Example.cpp
