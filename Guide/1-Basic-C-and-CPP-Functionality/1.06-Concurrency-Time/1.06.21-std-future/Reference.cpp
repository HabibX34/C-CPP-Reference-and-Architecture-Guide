//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.21] std::future
//! ============================================================================
/// Index category: Asynchronous Results
/// Header / Library: <future> · C++11 standard library

//! Signature / Prototype
/// template<class R> class future;
/// R get();
/// bool valid() const noexcept;
/// void wait() const;

//! Definition and cost
/// Represents a unique consumer of an asynchronous shared state. A result or exception becomes
/// available after the provider completes. get waits if necessary and consumes the future's
/// association.

//! Parameters, return value and failure states
/// Input. Obtain a future from a provider. Call get only on a valid future and only once for that
/// association.
/// Outcome. Returns the stored result, or rethrows the stored exception. wait does not retrieve
/// or consume the result.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_06_21
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.06-Concurrency-Time/1.06.21-std-future/Example.cpp
