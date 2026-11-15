//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.07] Types Error Contracts & C11 Interoperability
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

/// At an API boundary, separate invalid external input, an operational failure and a violated
/// internal invariant. An input or operating-system failure needs a path the caller can handle. A
/// debug assertion can expose a broken internal invariant.
/// Fix integer width, byte order and text encoding in wire formats. A C ABI can define linkage
/// across languages, but binary interoperability also needs a compatible target, calling
/// convention, alignment, layout and allocation policy.

//! Integer Widths and Byte Order

//! ================================================================
//! [1.07.01] std::size_t
/// Header / Library  <cstddef> · C++ standard library
///
//! Signature / Prototype
/// // size_t is an implementation-defined unsigned integer type.
///
//! Core Definition
/// Can represent the size in bytes of any object the implementation supports. It is the type of
/// sizeof. Unsigned wraparound is defined but can turn an oversized allocation request into a much
/// smaller one.
//! Parameters and Return Value
/// Input. Use it for object sizes and buffer extents. Validate conversions from signed counts and
/// external fields.
/// Outcome. Check multiplication and addition before allocating or forming a pointer.
//# Complete example  Guide/01-Foundations/Examples/1_07_01-std-size-t.cpp

//! ================================================================
//! [1.07.02] std::uint32_t
/// Header / Library  <cstdint> · C++11 standard library. Available where the exact-width type
/// exists.
///
//! Signature / Prototype
/// // uint32_t is an unsigned integer type with exactly 32 bits and no padding.
///
//! Core Definition
/// Represents a fixed-width unsigned value when the implementation provides that type. The width
/// can express a protocol field or bit mask. Its in-memory byte order still depends on the target.
//! Parameters and Return Value
/// Input. Validate external numeric values before narrowing. Use explicit shifts and masks for wire
/// encoding.
/// Outcome. The type can store values from zero through 2^32 minus one. The usual arithmetic
/// conversions still apply to expressions.
//# Complete example  Guide/01-Foundations/Examples/1_07_02-std-uint32-t.cpp

//! ================================================================
//! [1.07.03] std::numeric_limits
/// Header / Library  <limits> · C++ standard library
///
//! Signature / Prototype
/// template<class T> class numeric_limits;
/// static constexpr T min() noexcept;
/// static constexpr T lowest() noexcept;
/// static constexpr T max() noexcept;
///
//! Core Definition
/// Exposes numeric type properties to generic code. For floating point, min is the smallest
/// positive normalized value when applicable. lowest is the finite lower bound for standard
/// arithmetic types.
//! Parameters and Return Value
/// Input. Select the type whose range you need. Check is_specialized for types outside the standard
/// specializations.
/// Outcome. Returns constants for compile-time or runtime validation. It does not perform a checked
/// conversion.
//# Complete example  Guide/01-Foundations/Examples/1_07_03-std-numeric-limits.cpp

//! ================================================================
//! [1.07.04] std::endian
/// Header / Library  <bit> · C++20 standard library
///
//! Signature / Prototype
/// // Scoped enumeration. The standard specifies relationships among its values.
/// // Enumerators: endian::little, endian::big, endian::native
///
//! Core Definition
/// Describes the byte order of scalar types on the target. On a mixed-endian implementation, native
/// can compare unequal to both little and big.
//! Parameters and Return Value
/// Input. Compare native with little or big when choosing a representation path.
/// Outcome. Provides compile-time constants. Explicit shifts and masks can encode a wire order
/// regardless of native byte order.
//# Complete example  Guide/01-Foundations/Examples/1_07_04-std-endian.cpp

//! ================================================================
//! [1.07.05] std::byteswap
/// Header / Library  <bit> · C++23 standard library
///
//! Signature / Prototype
/// template<class T> constexpr T byteswap(T value) noexcept;
///
//! Core Definition
/// Returns an integral value with its object representation's bytes reversed. The type must have no
/// padding bits. A compiler may implement this with a target instruction.
//! Parameters and Return Value
/// Input. Supply an integral type satisfying the representation requirement. Choose explicitly when
/// swapping is necessary.
/// Outcome. Returns the same integral type by value. A swap is a representation transformation and
/// does not itself detect the target's endianness.
//# Complete example  Guide/01-Foundations/Examples/1_07_05-std-byteswap.cpp

//! Errors and Diagnostics

//! ================================================================
//! [1.07.06] std::errc
/// Header / Library  <system_error> · C++11 standard library. Also used by <charconv>.
///
//! Signature / Prototype
/// // Scoped enum. Selected names in the error constants synopsis:
/// // errc::invalid_argument, errc::result_out_of_range, errc::permission_denied
/// error_condition make_error_condition(errc e) noexcept;
///
//! Core Definition
/// Names portable conditions corresponding to POSIX-style error categories. The numeric values are
/// tied to the corresponding platform macros. An error code's category determines how it maps to a
/// condition.
//! Parameters and Return Value
/// Input. Use the named enumerator and its category conversion. For <charconv>, compare the
/// returned enum value directly.
/// Outcome. A comparison can report a portable condition for a native error. Raw integer equality
/// alone loses category information.
//# Complete example  Guide/01-Foundations/Examples/1_07_06-std-errc.cpp

//! ================================================================
//! [1.07.07] std::error_code
/// Header / Library  <system_error> · C++11 standard library
///
//! Signature / Prototype
/// error_code(int val, const error_category& cat) noexcept;
/// int value() const noexcept;
/// const error_category& category() const noexcept;
/// explicit operator bool() const noexcept;
///
//! Core Definition
/// Pairs an integer status with an error_category. The category gives the status domain and can
/// provide portable condition mapping. Preserve the code and category together in diagnostics.
//! Parameters and Return Value
/// Input. Use the category that defines the native status. Capture the value before subsequent
/// native calls can overwrite it.
/// Outcome. The boolean test is true when value() is nonzero. A category-aware comparison can match
/// an error condition.
//# Complete example  Guide/01-Foundations/Examples/1_07_07-std-error-code.cpp

//! ================================================================
//! [1.07.08] std::system_error
/// Header / Library  <system_error> · C++11 standard library
///
//! Signature / Prototype
/// // Selected members of the runtime_error-derived class
/// system_error(error_code ec, const char* what_arg);
/// const error_code& code() const noexcept;
///
//! Core Definition
/// Carries an error_code with explanatory context in an exception. An outer handler can retain the
/// domain and code while deciding whether to retry or report the failure.
//! Parameters and Return Value
/// Input. Supply the originating error_code and context. Preserve the original code through
/// translation when callers need it.
/// Outcome. code returns the stored error by const reference. what supplies text for diagnostics.
//# Complete example  Guide/01-Foundations/Examples/1_07_08-std-system-error.cpp

//! ================================================================
//! [1.07.09] assert
/// Header / Library  <cassert> · C/C++ diagnostic macro
///
//! Signature / Prototype
/// // C++20 function-like macro form: assert(condition)
///
//! Core Definition
/// When enabled, checks a runtime expression. A failed assertion emits a diagnostic and aborts.
/// Defining NDEBUG before including the header disables evaluation of the assertion.
//! Parameters and Return Value
/// Input. Pass an internal invariant without required side effects. Parenthesize an expression with
/// commas as needed for the macro.
/// Outcome. A true assertion continues. A disabled assertion has no runtime check, so normal error
/// handling must remain independent.
//# Complete example  Guide/01-Foundations/Examples/1_07_09-assert.cpp

//! ================================================================
//! [1.07.10] std::source_location
/// Header / Library  <source_location> · C++20 standard library
///
//! Signature / Prototype
/// static consteval source_location current() noexcept;
/// constexpr uint_least32_t line() const noexcept;
/// constexpr const char* file_name() const noexcept;
///
//! Core Definition
/// Captures source metadata, including when a helper uses current() in a default argument. The
/// default-argument form is intended to capture the call site without a wrapper macro.
//! Parameters and Return Value
/// Input. Call current or use it as a default argument for a source_location parameter.
/// Outcome. Returns a value object. File and function spelling are implementation-defined. Do not
/// treat build paths as safe public telemetry.
//# Complete example  Guide/01-Foundations/Examples/1_07_10-std-source-location.cpp

//! ================================================================
//! [1.07.11] noexcept
/// Header / Library  C++ core language
///
//! Signature / Prototype
/// int rollback(int& pending) noexcept;
/// // Expression form: noexcept(expression)
///
//! Core Definition
/// A nonthrowing exception specification changes the function contract. An exception that escapes a
/// nonthrowing function leads to termination. The noexcept expression examines its operand without
/// evaluating it.
//! Parameters and Return Value
/// Input. Declare a function nonthrowing only when its failure policy and called operations support
/// that contract.
/// Outcome. The expression form is a compile-time bool. The specification does not catch exceptions
/// or convert them to status codes.
//# Complete example  Guide/01-Foundations/Examples/1_07_11-noexcept.cpp

//! C Language Boundary

//! ================================================================
//! [1.07.12] extern "C"
/// Header / Library  C++ core language. Pair with a C-compatible header.
///
//! Signature / Prototype
/// extern "C" uint32_t ref_increment(uint32_t value);
///
//! Core Definition
/// Specifies C language linkage for the relevant C++ declaration. Combined with compatible types
/// and a matching platform ABI, it makes the entry point callable across a C and C++
/// translation-unit boundary.
//! Parameters and Return Value
/// Input. Put the shared declaration in a C-compatible header. Use matching targets, architecture,
/// runtime and calling conventions. Contain C++ exceptions within the C++ side of a real interface.
/// Outcome. A compatible C object and C++ caller link to the same entry point. C linkage alone does
/// not standardize structure padding, ownership or dynamic-library visibility.
//# Complete example  Guide/01-Foundations/Examples/1_07_12-extern-C/counter.h

//! ================================================================
//! [1.07.13] _Static_assert
/// Header / Library  C11 core language
///
//! Signature / Prototype
/// /* Grammar form: _Static_assert(integer_constant_expression, "diagnostic"); */
///
//! Core Definition
/// Checks an integer constant expression during C translation. It can validate an external-format
/// or ABI assumption before the program is linked.
//! Parameters and Return Value
/// Input. Pass a C integer constant expression and a string-literal diagnostic.
/// Outcome. A false expression requires a diagnostic. A true assertion generates no runtime work.
//# Complete example  Guide/01-Foundations/Examples/1_07_13-Static-assert.c

//! ================================================================
//! [1.07.14] _Alignas
/// Header / Library  C11 core language
///
//! Signature / Prototype
/// /* Grammar forms: _Alignas(type-name), _Alignas(constant-expression) */
///
//! Core Definition
/// Requests a valid alignment for an object declaration. It is a declaration property. It does not
/// change the allocation API's ordinary guarantees for a later heap allocation.
//! Parameters and Return Value
/// Input. Use a supported alignment or type. An explicit alignment cannot weaken the alignment the
/// object type already requires.
/// Outcome. Produces an appropriately aligned object or a diagnostic for an invalid declaration.
//# Complete example  Guide/01-Foundations/Examples/1_07_14-Alignas.c

//! ================================================================
//! [1.07.15] _Atomic
/// Header / Library  C11 core language. Operations in <stdatomic.h> where provided.
///
//! Signature / Prototype
/// /* Forms: _Atomic(type-name) and the _Atomic type qualifier. */
///
//! Core Definition
/// Declares an atomic type or atomic qualification. C atomic operations use the C memory model.
/// Support and lock-free behavior depend on the implementation and type. Do not assume ABI
/// interchangeability with std::atomic.
//! Parameters and Return Value
/// Input. Select a supported type and initialize the object before publishing it to concurrent
/// users.
/// Outcome. Operations on a correctly used atomic object are indivisible as specified. Use
/// appropriate ordering for communication with other data.
//# Complete example  Guide/01-Foundations/Examples/1_07_15-Atomic.c

//! ================================================================
//! [1.07.16] atomic_load_explicit
/// Header / Library  <stdatomic.h> · C11 generic atomic operation where supported
///
//! Signature / Prototype
/// C atomic_load_explicit(volatile A* object, memory_order order);
/// /* A denotes an atomic type and C denotes its corresponding non-atomic type. */
///
//! Core Definition
/// Reads the value of a C atomic object with explicit ordering. The C11 synopsis above uses
/// volatile A*. Some implementations also accept const-qualified atomic objects. The generic
/// operation can be implemented as a macro or as an external identifier.
//! Parameters and Return Value
/// Input. Pass a pointer to an initialized atomic object. Do not use release or acq_rel as the load
/// order.
/// Outcome. Returns the corresponding non-atomic value. It can participate in synchronization when
/// its order and observed value meet the memory-model rules.
//# Complete example  Guide/01-Foundations/Examples/1_07_16-atomic-load-explicit.c

//! ================================================================
//! [1.07.17] atomic_store_explicit
/// Header / Library  <stdatomic.h> · C11 generic atomic operation where supported
///
//! Signature / Prototype
/// void atomic_store_explicit(volatile A* object, C desired, memory_order order);
/// /* A denotes an atomic type and C denotes its corresponding non-atomic type. */
///
//! Core Definition
/// Atomically replaces the stored value with the desired value. The order determines whether the
/// store can publish preceding effects to an observing operation.
//! Parameters and Return Value
/// Input. Pass the initialized atomic object, desired value and valid store order. Do not use
/// consume, acquire or acq_rel for a store.
/// Outcome. Returns void. The atomic object's modification order includes the store.
//# Complete example  Guide/01-Foundations/Examples/1_07_17-atomic-store-explicit.c
