//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.02] std::jthread
//! ============================================================================
/// Index category: Threads and Cooperative Cancellation
/// Header / Library: <thread> · C++20 standard library. Use the platform's thread linkage.

//! Signature / Prototype
/// template<class F, class... Args> explicit jthread(F&& f, Args&&... args);
/// stop_token get_stop_token() const noexcept;
/// bool request_stop() noexcept;
/// void join();
/// ~jthread();

//! Definition and cost
/// Owns a thread and a stop source. Construction supplies a stop_token when the callable is
/// invocable with it. A joinable jthread destructor requests stop and joins. A worker that
/// ignores stop can delay shutdown.

//! Parameters, return value and failure states
/// Input. Provide a worker that handles cancellation at suitable boundaries. Keep borrowed
/// objects alive until joining completes.
/// Outcome. request_stop indicates whether this call won the first stop request. It does not mean
/// the worker already exited.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_02
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.02-std-jthread/Example.cpp
