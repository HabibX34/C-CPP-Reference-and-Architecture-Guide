//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.23] std::packaged_task
//! ============================================================================
/// Index category: Asynchronous Results
/// Header / Library: <future> · C++11 standard library

//! Signature / Prototype
/// template<class> class packaged_task;
/// template<class R, class... ArgTypes> class packaged_task<R(ArgTypes...)>;
/// future<R> get_future();
/// void operator()(ArgTypes... args);

//! Definition and cost
/// Wraps a callable and its shared result state. Invoking the wrapper executes the callable in
/// the calling thread and stores its return value or exception. The caller chooses when and where
/// to schedule it.

//! Parameters, return value and failure states
/// Input. Construct from a compatible callable, obtain the future once and invoke the associated
/// task once.
/// Outcome. The invocation wrapper returns void. The future delivers the outcome. Misuse of the
/// task state can throw future_error.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_23
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.23-std-packaged-task/Example.cpp
