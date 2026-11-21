//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.22] std::promise
//! ============================================================================
/// Index category: Asynchronous Results
/// Header / Library: <future> · C++11 standard library

//! Signature / Prototype
/// template<class R> class promise;
/// future<R> get_future();
/// void set_value(const R& r);
/// void set_value(R&& r);
/// void set_exception(exception_ptr p);

//! Definition and cost
/// Provides a result channel for one shared state. The producer can complete it with a value or
/// exception. Abandoning an unsatisfied state normally reports broken_promise to the consumer.

//! Parameters, return value and failure states
/// Input. Retrieve the future once. Set a value or a non-null exception pointer only once for the
/// state.
/// Outcome. Misuse such as satisfying an already ready promise reports future_error. The consumer
/// observes the supplied value or exception.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_22
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.22-std-promise/Example.cpp
