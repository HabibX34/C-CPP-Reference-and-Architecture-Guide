//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06] Concurrency & Time
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

/// A data race between conflicting non-atomic accesses without a happens-before relationship has
/// undefined behavior. Use ownership, a lock or a proved atomic protocol. Cancellation is
/// cooperative. Join all workers before destroying state they borrow, and keep shutdown paths free
/// of locks needed by the worker.

//! Threads and Cooperative Cancellation

//! ================================================================
//! [1.06.01] std::thread
/// Header / Library  <thread> · C++11 standard library. Use the platform's thread linkage.
///
//! Signature / Prototype
/// template<class F, class... Args> explicit thread(F&& f, Args&&... args);
/// bool joinable() const noexcept;
/// void join();
/// ~thread();
///
//! Core Definition
/// Starts a thread of execution and owns its association with the C++ handle. Callable and argument
/// values are prepared for the new thread. An exception escaping the thread function invokes
/// terminate.
//! Parameters and Return Value
/// Input. Pass a callable and its arguments. Use a deliberate borrowing mechanism, and keep
/// borrowed state alive through join.
/// Outcome. Construction and join can throw system_error. Destruction of a joinable thread invokes
/// terminate.
//# Complete example  Guide/01-Foundations/Examples/1_06_01-std-thread.cpp

//! ================================================================
//! [1.06.02] std::jthread
/// Header / Library  <thread> · C++20 standard library. Use the platform's thread linkage.
///
//! Signature / Prototype
/// template<class F, class... Args> explicit jthread(F&& f, Args&&... args);
/// stop_token get_stop_token() const noexcept;
/// bool request_stop() noexcept;
/// void join();
/// ~jthread();
///
//! Core Definition
/// Owns a thread and a stop source. Construction supplies a stop_token when the callable is
/// invocable with it. A joinable jthread destructor requests stop and joins. A worker that ignores
/// stop can delay shutdown.
//! Parameters and Return Value
/// Input. Provide a worker that handles cancellation at suitable boundaries. Keep borrowed objects
/// alive until joining completes.
/// Outcome. request_stop indicates whether this call won the first stop request. It does not mean
/// the worker already exited.
//# Complete example  Guide/01-Foundations/Examples/1_06_02-std-jthread.cpp

//! ================================================================
//! [1.06.03] std::stop_source
/// Header / Library  <stop_token> · C++20 standard library
///
//! Signature / Prototype
/// stop_source();
/// stop_token get_token() const noexcept;
/// bool request_stop() noexcept;
///
//! Core Definition
/// Owns the capability to request a stop on shared stop state. The first successful request sets
/// the state and runs registered callbacks. A callback can execute synchronously on the requesting
/// thread.
//! Parameters and Return Value
/// Input. Give observers tokens. Call request_stop outside locks that callbacks or shutdown paths
/// may need.
/// Outcome. Returns true for the first successful request. Repeated requests or a source without
/// state return false.
//# Complete example  Guide/01-Foundations/Examples/1_06_03-std-stop-source.cpp

//! ================================================================
//! [1.06.04] std::stop_token
/// Header / Library  <stop_token> · C++20 standard library
///
//! Signature / Prototype
/// stop_token() noexcept;
/// bool stop_requested() const noexcept;
/// bool stop_possible() const noexcept;
///
//! Core Definition
/// A copyable observation handle for shared stop state. A default token has no state. Stop remains
/// requested after the last requesting source is destroyed if the shared state records an earlier
/// request.
//! Parameters and Return Value
/// Input. Pass by value to cancellable components, or provide a default token when no source
/// exists.
/// Outcome. stop_requested reports the recorded stop flag. stop_possible indicates whether the
/// associated state can report a stop.
//# Complete example  Guide/01-Foundations/Examples/1_06_04-std-stop-token.cpp

//! ================================================================
//! [1.06.05] std::stop_callback
/// Header / Library  <stop_token> · C++20 standard library
///
//! Signature / Prototype
/// template<class Callback> class stop_callback;
/// template<class C> explicit stop_callback(const stop_token& st, C&& cb)
///   noexcept(is_nothrow_constructible_v<Callback, C>);
/// template<class C> explicit stop_callback(stop_token&& st, C&& cb)
///   noexcept(is_nothrow_constructible_v<Callback, C>);
/// ~stop_callback();
///
//! Core Definition
/// Registers a callable with a token's stop state for the callback object's lifetime. Registering
/// after stop was requested can invoke the callable during construction. Destruction can
/// synchronize with a running callback on another thread.
//! Parameters and Return Value
/// Input. Provide a token and a valid callable. Keep captures alive and keep the callback short and
/// nonthrowing.
/// Outcome. The callable runs at most once for this registration. An exception escaping the
/// callback calls terminate.
//# Complete example  Guide/01-Foundations/Examples/1_06_05-std-stop-callback.cpp

//! Locks and Protected State

//! ================================================================
//! [1.06.06] std::mutex
/// Header / Library  <mutex> · C++11 standard library
///
//! Signature / Prototype
/// constexpr mutex() noexcept;
/// void lock();
/// bool try_lock();
/// void unlock();
///
//! Core Definition
/// Provides exclusive ownership for a critical section. A successful lock synchronizes with prior
/// release of the same mutex as specified. A mutex is non-recursive. Its object must outlive all
/// users.
//! Parameters and Return Value
/// Input. Lock before accessing protected state. Only the owning thread unlocks. Prefer an RAII
/// guard.
/// Outcome. lock blocks or can throw system_error. try_lock can return false even without another
/// owner.
//# Complete example  Guide/01-Foundations/Examples/1_06_06-std-mutex.cpp

//! ================================================================
//! [1.06.07] std::lock_guard
/// Header / Library  <mutex> · C++11 standard library
///
//! Signature / Prototype
/// template<class Mutex> class lock_guard;
/// explicit lock_guard(mutex_type& m);
/// lock_guard(mutex_type& m, adopt_lock_t);
/// ~lock_guard();
///
//! Core Definition
/// Manages one lock for its scope. The normal constructor locks and the destructor unlocks. The
/// adoption form assumes ownership already held by the calling thread.
//! Parameters and Return Value
/// Input. Supply a compatible mutex that outlives the guard. Give the guard a name to retain it for
/// the intended scope.
/// Outcome. Construction can propagate a lock failure. Successful construction ensures cleanup on
/// both normal and exceptional exit.
//# Complete example  Guide/01-Foundations/Examples/1_06_07-std-lock-guard.cpp

//! ================================================================
//! [1.06.08] std::unique_lock
/// Header / Library  <mutex> · C++11 standard library
///
//! Signature / Prototype
/// template<class Mutex> class unique_lock;
/// explicit unique_lock(mutex_type& m);
/// unique_lock(mutex_type& m, defer_lock_t) noexcept;
/// bool owns_lock() const noexcept;
/// void unlock();
///
//! Core Definition
/// A movable exclusive-lock handle with ownership state. It supports deferred acquisition, manual
/// unlock and the unlock-and-relock protocol used by condition_variable.
//! Parameters and Return Value
/// Input. Provide a live compatible mutex. Use defer_lock when acquisition will happen later.
/// Outcome. owns_lock reports whether the handle owns the lock. The destructor unlocks only while
/// owning it.
//# Complete example  Guide/01-Foundations/Examples/1_06_08-std-unique-lock.cpp

//! ================================================================
//! [1.06.09] std::scoped_lock
/// Header / Library  <mutex> · C++17 standard library
///
//! Signature / Prototype
/// template<class... MutexTypes> class scoped_lock;
/// explicit scoped_lock(MutexTypes&... m);
/// ~scoped_lock();
///
//! Core Definition
/// Acquires all supplied mutexes and releases them at scope exit. For multiple mutexes it uses the
/// deadlock-avoidance behavior of std::lock. It does not remove deadlock risks from unrelated locks
/// already held by a caller.
//! Parameters and Return Value
/// Input. Pass distinct compatible mutexes that outlive the guard.
/// Outcome. On successful construction it owns the set. If acquisition throws, acquired mutexes are
/// released as required by the locking operation.
//# Complete example  Guide/01-Foundations/Examples/1_06_09-std-scoped-lock.cpp

//! ================================================================
//! [1.06.10] std::shared_mutex
/// Header / Library  <shared_mutex> · C++17 standard library
///
//! Signature / Prototype
/// void lock();
/// void unlock();
/// void lock_shared();
/// bool try_lock_shared();
/// void unlock_shared();
///
//! Core Definition
/// Allows multiple shared owners or one exclusive owner. It can support read-heavy workloads, but
/// scheduling and fairness are implementation-dependent. Reader-to-writer upgrades need an explicit
/// protocol and revalidation.
//! Parameters and Return Value
/// Input. Use shared mode for reads and exclusive mode for mutations. Use the same mutex for every
/// access to protected state.
/// Outcome. Shared acquisition can block or fail through the applicable lock error contract. There
/// is no portable upgrade operation.
//# Complete example  Guide/01-Foundations/Examples/1_06_10-std-shared-mutex.cpp

//! ================================================================
//! [1.06.11] std::shared_lock
/// Header / Library  <shared_mutex> · C++14 standard library
///
//! Signature / Prototype
/// template<class Mutex> class shared_lock;
/// explicit shared_lock(mutex_type& m);
/// bool owns_lock() const noexcept;
/// ~shared_lock();
///
//! Core Definition
/// Owns shared access to a shared-lockable mutex. Its destructor releases shared ownership if held.
/// Borrowed references obtained under protection may require longer protection than the local guard
/// supplies.
//! Parameters and Return Value
/// Input. Supply a live shared-lockable mutex. Read or copy a consistent snapshot while the lock is
/// held.
/// Outcome. owns_lock reports handle state. A successful guard releases shared ownership at scope
/// exit.
//# Complete example  Guide/01-Foundations/Examples/1_06_11-std-shared-lock.cpp

//! Waiting and Coordination

//! ================================================================
//! [1.06.12] std::condition_variable
/// Header / Library  <condition_variable> · C++11 standard library
///
//! Signature / Prototype
/// void wait(unique_lock<mutex>& lock);
/// template<class Predicate> void wait(unique_lock<mutex>& lock, Predicate pred);
/// void notify_one() noexcept;
/// void notify_all() noexcept;
///
//! Core Definition
/// Wait releases the lock and enters a wait atomically with respect to the condition-variable
/// protocol, then reacquires the lock before returning. The predicate overload loops because
/// notifications can arrive before waiting and wakeups can be spurious.
//! Parameters and Return Value
/// Input. Pass an owning unique_lock. Protect the predicate state with the same mutex used by
/// waiters.
/// Outcome. The predicate overload returns with the lock held and pred true, or propagates
/// applicable predicate exceptions.
//# Complete example  Guide/01-Foundations/Examples/1_06_12-std-condition-variable.cpp

//! ================================================================
//! [1.06.13] std::condition_variable_any
/// Header / Library  <condition_variable> · C++11 standard library. Stop-aware overload since
/// C++20.
///
//! Signature / Prototype
/// template<class Lock, class Predicate>
///   bool wait(Lock& lock, stop_token stoken, Predicate pred);
/// void notify_one() noexcept;
/// void notify_all() noexcept;
///
//! Core Definition
/// A condition variable that works with a broader lock interface. The selected overload also
/// observes stop state. It repeatedly evaluates the predicate and can return when cancellation
/// occurs before it becomes true.
//! Parameters and Return Value
/// Input. Pass an owning lock, a stop token and a predicate that inspects protected state.
/// Outcome. Returns the final predicate result, which can be true even when stop was requested. The
/// lock is held again on normal return.
//# Complete example  Guide/01-Foundations/Examples/1_06_13-std-condition-variable-any.cpp

//! ================================================================
//! [1.06.14] std::counting_semaphore
/// Header / Library  <semaphore> · C++20 standard library
///
//! Signature / Prototype
/// // The default least maximum count is implementation-defined.
/// template<ptrdiff_t LeastMaxValue> class counting_semaphore;
/// constexpr explicit counting_semaphore(ptrdiff_t desired);
/// void release(ptrdiff_t update = 1);
/// void acquire();
/// bool try_acquire() noexcept;
///
//! Core Definition
/// Controls admission through a nonnegative permit count. acquire waits for and consumes a permit.
/// release adds permits and can wake waiters. A permit is separate from exclusive thread ownership
/// of a mutex.
//! Parameters and Return Value
/// Input. Set a valid initial count. Keep release within the semaphore's max and pair it with the
/// intended acquisitions.
/// Outcome. try_acquire can fail spuriously. acquire can block. Resource acquisition failure can be
/// reported through the specified synchronization error contract.
//# Complete example  Guide/01-Foundations/Examples/1_06_14-std-counting-semaphore.cpp

//! ================================================================
//! [1.06.15] std::latch
/// Header / Library  <latch> · C++20 standard library
///
//! Signature / Prototype
/// constexpr explicit latch(ptrdiff_t expected);
/// void count_down(ptrdiff_t update = 1);
/// bool try_wait() const noexcept;
/// void wait() const;
///
//! Core Definition
/// Coordinates one countdown to zero. A successful wait at zero observes work published through the
/// latch's synchronization. The count cannot reset for a second phase.
//! Parameters and Return Value
/// Input. Provide an initial count in range and do not decrement by more than the remaining count.
/// Outcome. wait blocks until zero. try_wait may return false spuriously.
//# Complete example  Guide/01-Foundations/Examples/1_06_15-std-latch.cpp

//! ================================================================
//! [1.06.16] std::barrier
/// Header / Library  <barrier> · C++20 standard library
///
//! Signature / Prototype
/// // Members of barrier<CompletionFunction>
/// constexpr explicit barrier(ptrdiff_t expected, CompletionFunction f = CompletionFunction());
/// void arrive_and_wait();
/// void arrive_and_drop();
///
//! Core Definition
/// Coordinates reusable phases. Arrivals decrement the phase's expected count. The completion step
/// precedes release of blocked participants, and the next phase uses its own expected count.
//! Parameters and Return Value
/// Input. Choose a participant count and a suitable nonthrowing completion function if needed. Use
/// arrive_and_drop when a participant leaves future phases.
/// Outcome. arrive_and_wait contributes and blocks until the phase completes. Every phase must have
/// the intended arrivals or participants can wait indefinitely.
//# Complete example  Guide/01-Foundations/Examples/1_06_16-std-barrier.cpp

//! Atomics and Memory Ordering

//! ================================================================
//! [1.06.17] std::atomic
/// Header / Library  <atomic> · C++11 standard library. wait and notification since C++20.
///
//! Signature / Prototype
/// template<class T> struct atomic;
/// void store(T, memory_order = memory_order::seq_cst) noexcept;
/// T load(memory_order = memory_order::seq_cst) const noexcept;
/// void wait(T, memory_order = memory_order::seq_cst) const noexcept;
/// void notify_one() noexcept;
///
//! Core Definition
/// Provides atomic operations on its value with selected ordering. Atomic operations are not
/// necessarily lock-free. wait repeatedly compares the current value and can block while it equals
/// the old value. A transient value change can go unnoticed.
//! Parameters and Return Value
/// Input. Use a valid order for each operation. Publish a changed value before notification. Use a
/// separate design for lifetime and multi-field invariants.
/// Outcome. load returns a value. wait returns when its comparison observes a change. Check
/// lock-free properties where progress guarantees depend on them.
//# Complete example  Guide/01-Foundations/Examples/1_06_17-std-atomic.cpp

//! ================================================================
//! [1.06.18] std::atomic_ref
/// Header / Library  <atomic> · C++20 standard library
///
//! Signature / Prototype
/// template<class T> struct atomic_ref;
/// explicit atomic_ref(T&);
/// void store(T, memory_order = memory_order::seq_cst) const noexcept;
/// T load(memory_order = memory_order::seq_cst) const noexcept;
///
//! Core Definition
/// Applies atomic operations to a separate object. That object must meet required_alignment and
/// outlive every referencing atomic_ref. While atomic_ref instances refer to it, access it through
/// atomic_ref instances.
//! Parameters and Return Value
/// Input. Bind to an appropriately aligned object of a supported trivially copyable type. Keep the
/// object in stable storage.
/// Outcome. Provides atomic operations without changing the object's declared type. Lock-free
/// status depends on the type and implementation.
//# Complete example  Guide/01-Foundations/Examples/1_06_18-std-atomic-ref.cpp

//! ================================================================
//! [1.06.19] std::memory_order
/// Header / Library  <atomic> · C++11 standard library. Scoped enumeration in C++20.
///
//! Signature / Prototype
/// // Scoped enum with an unspecified underlying type.
/// // Enumerators: relaxed, consume, acquire, release, acq_rel, seq_cst
///
//! Core Definition
/// Selects ordering for atomic operations. A release store can synchronize with an acquire load
/// that reads the published value or a qualifying release sequence. Sequential consistency also
/// imposes a total order on sequentially consistent operations under the standard's rules.
//! Parameters and Return Value
/// Input. Use a supported order for the operation. A release store and an acquire load form a
/// publication protocol when the acquire observes the release.
/// Outcome. The selected order changes synchronization guarantees. Relaxed access provides
/// atomicity and per-object modification order without ordinary cross-object publication.
//# Complete example  Guide/01-Foundations/Examples/1_06_19-std-memory-order.cpp

//! Asynchronous Results

//! ================================================================
//! [1.06.20] std::async
/// Header / Library  <future> · C++11 standard library. Selected explicit-policy overload.
///
//! Signature / Prototype
/// template<class F, class... Args>
///   [[nodiscard]] future<invoke_result_t<decay_t<F>, decay_t<Args>...>>
///     async(launch policy, F&& f, Args&&... args);
///
//! Core Definition
/// Associates a callable and its result with a shared state. launch::async requests asynchronous
/// execution. launch::deferred evaluates on a suitable waiting call. If the implementation may
/// choose either policy, latency and parallelism can vary.
//! Parameters and Return Value
/// Input. Supply the policy, callable and arguments. Prefer explicit policy when the execution
/// contract matters.
/// Outcome. Returns a future. The callable's exception is stored for the consumer. Releasing the
/// last reference to some async-created shared states can block.
//# Complete example  Guide/01-Foundations/Examples/1_06_20-std-async.cpp

//! ================================================================
//! [1.06.21] std::future
/// Header / Library  <future> · C++11 standard library
///
//! Signature / Prototype
/// template<class R> class future;
/// R get();
/// bool valid() const noexcept;
/// void wait() const;
///
//! Core Definition
/// Represents a unique consumer of an asynchronous shared state. A result or exception becomes
/// available after the provider completes. get waits if necessary and consumes the future's
/// association.
//! Parameters and Return Value
/// Input. Obtain a future from a provider. Call get only on a valid future and only once for that
/// association.
/// Outcome. Returns the stored result, or rethrows the stored exception. wait does not retrieve or
/// consume the result.
//# Complete example  Guide/01-Foundations/Examples/1_06_21-std-future.cpp

//! ================================================================
//! [1.06.22] std::promise
/// Header / Library  <future> · C++11 standard library
///
//! Signature / Prototype
/// template<class R> class promise;
/// future<R> get_future();
/// void set_value(const R& r);
/// void set_value(R&& r);
/// void set_exception(exception_ptr p);
///
//! Core Definition
/// Provides a result channel for one shared state. The producer can complete it with a value or
/// exception. Abandoning an unsatisfied state normally reports broken_promise to the consumer.
//! Parameters and Return Value
/// Input. Retrieve the future once. Set a value or a non-null exception pointer only once for the
/// state.
/// Outcome. Misuse such as satisfying an already ready promise reports future_error. The consumer
/// observes the supplied value or exception.
//# Complete example  Guide/01-Foundations/Examples/1_06_22-std-promise.cpp

//! ================================================================
//! [1.06.23] std::packaged_task
/// Header / Library  <future> · C++11 standard library
///
//! Signature / Prototype
/// template<class> class packaged_task;
/// template<class R, class... ArgTypes> class packaged_task<R(ArgTypes...)>;
/// future<R> get_future();
/// void operator()(ArgTypes... args);
///
//! Core Definition
/// Wraps a callable and its shared result state. Invoking the wrapper executes the callable in the
/// calling thread and stores its return value or exception. The caller chooses when and where to
/// schedule it.
//! Parameters and Return Value
/// Input. Construct from a compatible callable, obtain the future once and invoke the associated
/// task once.
/// Outcome. The invocation wrapper returns void. The future delivers the outcome. Misuse of the
/// task state can throw future_error.
//# Complete example  Guide/01-Foundations/Examples/1_06_23-std-packaged-task.cpp

//! Clocks and Units

//! ================================================================
//! [1.06.24] std::chrono::steady_clock
/// Header / Library  <chrono> · C++11 standard library
///
//! Signature / Prototype
/// static constexpr bool is_steady = true;
/// static time_point now() noexcept;
///
//! Core Definition
/// Provides a monotonic clock for intervals and deadlines. The epoch is implementation-defined. Its
/// values are suitable for elapsed time calculations within the same clock domain.
//! Parameters and Return Value
/// Input. now takes no arguments. Form deadlines in steady_clock::time_point.
/// Outcome. Returns a time point. Subtract compatible time points to obtain a duration.
//# Complete example  Guide/01-Foundations/Examples/1_06_24-std-chrono-steady-clock.cpp

//! ================================================================
//! [1.06.25] std::chrono::system_clock
/// Header / Library  <chrono> · C++11 standard library
///
//! Signature / Prototype
/// static time_point now() noexcept;
/// static time_t to_time_t(const time_point& t) noexcept;
/// static time_point from_time_t(time_t t) noexcept;
///
//! Core Definition
/// Represents wall-clock time. The clock can be adjusted. C++20 sys_time measures time from the
/// Unix epoch excluding leap seconds. Conversion to time_t can lose precision.
//! Parameters and Return Value
/// Input. Use now for a wall-clock timestamp. Supply an appropriate representable time point when
/// converting.
/// Outcome. Returns a clock-specific time point or a time_t. Clock adjustments make it unsuitable
/// for monotonic timeout measurement.
//# Complete example  Guide/01-Foundations/Examples/1_06_25-std-chrono-system-clock.cpp

//! ================================================================
//! [1.06.26] std::chrono::duration
/// Header / Library  <chrono> · C++11 standard library
///
//! Signature / Prototype
/// template<class Rep, class Period = ratio<1>> class duration;
/// constexpr rep count() const;
///
//! Core Definition
/// Stores a count of ticks. The Period is a compile-time ratio of seconds per tick. Arithmetic and
/// conversions use the representation type and can overflow or truncate.
//! Parameters and Return Value
/// Input. Choose units and a representation that can hold the range. Use duration_cast for an
/// explicit conversion with precision loss.
/// Outcome. count returns the raw tick count in this duration's unit. Converting to integer units
/// can discard fractional ticks.
//# Complete example  Guide/01-Foundations/Examples/1_06_26-std-chrono-duration.cpp
