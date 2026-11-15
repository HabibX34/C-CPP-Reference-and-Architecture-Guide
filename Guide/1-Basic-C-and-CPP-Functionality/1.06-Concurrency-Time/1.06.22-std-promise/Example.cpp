//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.22] std::promise
//! ============================================================================
/// <future> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Provides a result channel for one shared state. The producer can complete it with a value or
/// exception. Abandoning an unsatisfied state normally reports broken_promise to the consumer.
//! Parameters and outcome
/// Input. Retrieve the future once. Set a value or a non-null exception pointer only once for the
/// state.
/// Outcome. Misuse such as satisfying an already ready promise reports future_error. The consumer
/// observes the supplied value or exception.
/// Language  C++20

//# Standalone source

#include <future>
#include <thread>
#include <utility>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.22] std::promise: Provides a result channel for one shared state. The producer can
    //# complete it with a value or exception. Abandoning an unsatisfied state normally reports
    //# broken_promise to the consumer.
    std::promise<int> producer;
    auto result = producer.get_future();
    /// std::move permits ownership transfer; the receiving operation performs the move.
    std::jthread worker([p = std::move(producer)]() mutable { p.set_value(31); });
    return result.get() == 31 ? 0 : 1;
}
