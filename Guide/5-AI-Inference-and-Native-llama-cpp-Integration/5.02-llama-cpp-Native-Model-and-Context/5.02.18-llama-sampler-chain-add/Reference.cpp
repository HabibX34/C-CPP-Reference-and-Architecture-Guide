//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [5.02.18] llama_sampler_chain_add
//! ============================================================================
/// Index category: Sampler Chain Lifecycle
/// Header / Library: <llama.h> · llama.cpp llama target

//! Signature / Prototype
/// void llama_sampler_chain_add(struct llama_sampler* chain, struct llama_sampler* smpl);

//! Definition and cost
/// Appends a stage and transfers its ownership to the chain.

//! Parameters, return value and failure states
/// Pass a valid chain and an unattached sampler. Add stages in the intended order.
/// Returns void. Free the chain to release its owned stages.

//! Platform and build
/// Windows, Linux and macOS · llama.cpp release v0.9.0 and supported chat model
/// From the repository root: cmake --build build --target guide_5_02_18
//# Complete program: Guide/5-AI-Inference-and-Native-llama-cpp-Integration/5.02-llama-cpp-Native-Model-and-Context/5.02.18-llama-sampler-chain-add/Example.cpp
