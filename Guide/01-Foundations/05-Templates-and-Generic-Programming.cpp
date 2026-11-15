//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05] Templates & Generic Programming
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

/// Templates generate declarations and definitions when arguments select a specialization and the
/// program needs it. Place definitions where implicit instantiations can see them, or deliberately
/// provide explicit instantiations for the supported types. Template instantiation, optimization
/// and linkage affect compile time and code size.

//! Template Definitions and Constraints

//! ================================================================
//! [1.05.01] Function templates
/// Header / Library  C++ core language
///
//! Signature / Prototype
/// template<class T>
/// constexpr T smaller(T a, T b);
///
//! Core Definition
/// Defines a family of functions. Overload resolution considers deduction, constraints, conversions
/// and ordering. In the declaration shown, both by-value parameters deduce the same T.
//! Parameters and Return Value
/// Input. Supply compatible arguments or explicitly select T. Define the template at its
/// instantiation site or provide the needed explicit instantiation.
/// Outcome. The specialization returns T. Unsatisfied deduction or constraints can remove a
/// candidate. Errors in the selected function body can make compilation fail.
//# Complete example  Guide/01-Foundations/Examples/1_05_01-Function-templates.cpp

//! ================================================================
//! [1.05.02] Class templates
/// Header / Library  C++ core language
///
//! Signature / Prototype
/// template<class T, auto Capacity>
/// struct FixedBuffer;
///
//! Core Definition
/// Defines a family of types. Types and non-type template parameters can affect member layout and
/// overloads. Distinct arguments can produce distinct types.
//! Parameters and Return Value
/// Input. Provide template arguments that meet the parameter constraints. A constant template
/// argument must satisfy the relevant language rules.
/// Outcome. Specializing the template names a type. Instantiation can fail if a required definition
/// is ill-formed.
//# Complete example  Guide/01-Foundations/Examples/1_05_02-Class-templates.cpp

//! ================================================================
//! [1.05.03] Variadic templates and fold expressions
/// Header / Library  C++ core language. Fold expressions since C++17.
///
//! Signature / Prototype
/// template<class... Ts>
/// constexpr bool all_ready(Ts... values);
///
//! Core Definition
/// A parameter pack represents zero or more arguments. A fold expands an operator over the pack.
/// Built-in logical conjunction short-circuits in evaluation order and its empty fold is true.
//! Parameters and Return Value
/// Input. Supply operands convertible as required by the operation. Parenthesize the fold
/// expression.
/// Outcome. The shown fold returns bool. Ill-formed operand expressions can prevent instantiation
/// even if evaluation would short-circuit.
//# Complete example  Guide/01-Foundations/Examples/1_05_03-Variadic-templates-and-fold-expressions.cpp

//! ================================================================
//! [1.05.04] Template specialization and deduction
/// Header / Library  C++ core language
///
//! Signature / Prototype
/// template<class T> struct BufferKind;
/// template<class T> struct BufferKind<T*>;
///
//! Core Definition
/// Partial specialization supplies a more specific class or variable template pattern. Class
/// template argument deduction instead derives arguments at a construction site. Function templates
/// use overloads and can also have explicit specializations.
//! Parameters and Return Value
/// Input. Define a primary template and a well-formed more-specialized pattern. Competing partial
/// matches must resolve unambiguously.
/// Outcome. The selected specialization defines the instantiated type. A constructor or deduction
/// guide can determine a separate class template's arguments.
//# Complete example  Guide/01-Foundations/Examples/1_05_04-Template-specialization-and-deduction.cpp

//! ================================================================
//! [1.05.05] requires
/// Header / Library  C++20 core language
///
//! Signature / Prototype
/// template<class T>
/// concept HasSize = requires(const T& x) { x.size(); };
///
//! Core Definition
/// A requires-expression checks whether stated requirements are valid. A requires-clause constrains
/// a declaration. Within a templated context, an invalid dependent requirement normally makes the
/// requirement false.
//! Parameters and Return Value
/// Input. Use a requirement expression and choose whether to check syntax, a type, a noexcept
/// property or a nested constraint.
/// Outcome. A requires-expression yields a constant bool. A constrained candidate participates only
/// when its constraint is satisfied.
//# Complete example  Guide/01-Foundations/Examples/1_05_05-requires.cpp

//! Concepts and Type Traits

//! ================================================================
//! [1.05.06] std::same_as
/// Header / Library  <concepts> · C++20 standard library
///
//! Signature / Prototype
/// // The draft uses an exposition-only helper for type identity.
/// template<class T, class U>
/// concept same_as = same_as_impl<T, U> && same_as_impl<U, T>;
///
//! Core Definition
/// A concept satisfied only when its types are identical. Its symmetric definition also matters to
/// constraint subsumption during overload ordering.
//! Parameters and Return Value
/// Input. Supply the two types, preserving references and cv qualifiers when those distinctions are
/// part of the contract.
/// Outcome. Satisfied for identical types. int and const int are distinct.
//# Complete example  Guide/01-Foundations/Examples/1_05_06-std-same-as.cpp

//! ================================================================
//! [1.05.07] std::integral
/// Header / Library  <concepts> · C++20 standard library
///
//! Signature / Prototype
/// template<class T> concept integral = is_integral_v<T>;
///
//! Core Definition
/// Constrains a type to the standard integral category. The category includes bool and character
/// types. Domain constraints can refine it further.
//! Parameters and Return Value
/// Input. Supply a type. Remove reference qualification first when testing the referred-to value
/// type.
/// Outcome. Satisfied for integral types, including cv-qualified integral types. References and
/// enumeration types do not meet the concept.
//# Complete example  Guide/01-Foundations/Examples/1_05_07-std-integral.cpp

//! ================================================================
//! [1.05.08] std::remove_cvref_t
/// Header / Library  <type_traits> · C++20 standard library
///
//! Signature / Prototype
/// template<class T> using remove_cvref_t = typename remove_cvref<T>::type;
///
//! Core Definition
/// Removes a reference, then top-level const and volatile qualification. It preserves array and
/// function types instead of applying by-value decay.
//! Parameters and Return Value
/// Input. Pass any type T.
/// Outcome. Produces a type alias at compile time and performs no runtime operation.
//# Complete example  Guide/01-Foundations/Examples/1_05_08-std-remove-cvref-t.cpp

//! ================================================================
//! [1.05.09] std::is_trivially_copyable_v
/// Header / Library  <type_traits> · C++17 variable template for a C++11 trait
///
//! Signature / Prototype
/// template<class T>
///   inline constexpr bool is_trivially_copyable_v = is_trivially_copyable<T>::value;
///
//! Core Definition
/// Reports whether T belongs to the trivially copyable category. That property supports certain
/// byte-copy operations under the language's object-representation rules. Padding, endian order and
/// format compatibility remain separate.
//! Parameters and Return Value
/// Input. Use a type whose remove_all_extents result is complete or cv void, as required by the
/// trait.
/// Outcome. Produces a compile-time bool. The trait is not a serialization schema or a proof of
/// stable ABI.
//# Complete example  Guide/01-Foundations/Examples/1_05_09-std-is-trivially-copyable-v.cpp

//! Value Categories and Callables

//! ================================================================
//! [1.05.10] std::move
/// Header / Library  <utility> · C++11 standard library. constexpr since C++14.
///
//! Signature / Prototype
/// template<class T>
///   constexpr remove_reference_t<T>&& move(T&& t) noexcept;
///
//! Core Definition
/// Casts the expression to an rvalue reference to its referred-to type. A subsequent constructor,
/// assignment or overload determines whether any data or ownership moves.
//! Parameters and Return Value
/// Input. Pass an object expression that the receiving operation may consume. Const qualification
/// is preserved.
/// Outcome. Returns a reference. After a move operation, respect the source type's specified
/// moved-from state.
//# Complete example  Guide/01-Foundations/Examples/1_05_10-std-move.cpp

//! ================================================================
//! [1.05.11] std::forward
/// Header / Library  <utility> · C++11 standard library. constexpr since C++14.
///
//! Signature / Prototype
/// template<class T> constexpr T&& forward(remove_reference_t<T>& t) noexcept;
/// template<class T> constexpr T&& forward(remove_reference_t<T>&& t) noexcept;
///
//! Core Definition
/// Preserves the value category represented by the explicitly supplied T through reference
/// collapsing. A named function parameter is an lvalue expression even when its declared type is an
/// rvalue reference.
//! Parameters and Return Value
/// Input. Supply the deduced T from a forwarding reference and the parameter to relay.
/// Outcome. Returns a reference with the intended category. The rvalue-input form must not be used
/// to forward an rvalue as an lvalue.
//# Complete example  Guide/01-Foundations/Examples/1_05_11-std-forward.cpp

//! ================================================================
//! [1.05.12] std::invoke
/// Header / Library  <functional> · C++17 standard library. constexpr since C++20.
///
//! Signature / Prototype
/// template<class F, class... Args>
///   constexpr invoke_result_t<F, Args...> invoke(F&& f, Args&&... args)
///     noexcept(is_nothrow_invocable_v<F, Args...>);
///
//! Core Definition
/// Applies the standard INVOKE rules to a callable. It can invoke an ordinary callable, a member
/// function pointer or a pointer to a data member.
//! Parameters and Return Value
/// Input. Provide a callable and the required arguments. For a member pointer, supply a compatible
/// object, reference wrapper or usable pointer-like argument.
/// Outcome. Returns the invocation result, including reference types when applicable. Its exception
/// specification reflects the invocation.
//# Complete example  Guide/01-Foundations/Examples/1_05_12-std-invoke.cpp

//! ================================================================
//! [1.05.13] std::function
/// Header / Library  <functional> · C++11 standard library
///
//! Signature / Prototype
/// template<class> class function;
/// template<class R, class... ArgTypes> class function<R(ArgTypes...)>;
/// explicit operator bool() const noexcept;
/// R operator()(ArgTypes... args) const;
///
//! Core Definition
/// Type-erases a copyable callable behind a fixed function signature. A target can be stored inline
/// or allocated depending on its type and the implementation.
//! Parameters and Return Value
/// Input. Supply a copyable compatible target. Keep borrowed captures valid through every
/// invocation.
/// Outcome. Returns R on invocation. An empty wrapper throws bad_function_call. Target exceptions
/// propagate.
//# Complete example  Guide/01-Foundations/Examples/1_05_13-std-function.cpp

//! ================================================================
//! [1.05.14] std::move_only_function
/// Header / Library  <functional> · C++23 standard library
///
//! Signature / Prototype
/// template<class... S> class move_only_function;
/// template<class R, class... ArgTypes> class move_only_function<R(ArgTypes...)>;
/// explicit operator bool() const noexcept;
/// R operator()(ArgTypes... args);
///
//! Core Definition
/// Type-erases a callable in a move-only wrapper. The specialization can express cv, ref and
/// noexcept properties. The unqualified specialization shown can hold a callable with a move-only
/// capture.
//! Parameters and Return Value
/// Input. Provide a target compatible with the selected signature. Establish that the wrapper is
/// nonempty before calling.
/// Outcome. Returns the target's result. Calling an empty wrapper violates its precondition. A
/// target exception can propagate for the shown specialization.
//# Complete example  Guide/01-Foundations/Examples/1_05_14-std-move-only-function.cpp

//! Compile-Time Evaluation and Contracts

//! ================================================================
//! [1.05.15] constexpr
/// Header / Library  C++ core language
///
//! Signature / Prototype
/// constexpr int clamp_nonnegative(int value) noexcept;
///
//! Core Definition
/// Makes a function eligible for constant evaluation when an invocation meets the rules. A
/// constexpr object has constant initialization requirements and is const. A constexpr function may
/// also execute at runtime.
//! Parameters and Return Value
/// Input. Supply constant-expression arguments and operations when the caller needs a constant
/// expression.
/// Outcome. The same function can return a compile-time constant or a runtime value.
//# Complete example  Guide/01-Foundations/Examples/1_05_15-constexpr.cpp

//! ================================================================
//! [1.05.16] consteval
/// Header / Library  C++20 core language
///
//! Signature / Prototype
/// consteval unsigned opcode(unsigned group, unsigned offset);
///
//! Core Definition
/// Declares an immediate function. A potentially evaluated immediate invocation outside an
/// immediate function context must produce a constant expression, subject to the language's
/// immediate-context rules.
//! Parameters and Return Value
/// Input. Provide arguments and operations valid in the required constant-evaluation context.
/// Outcome. Returns a compile-time value in ordinary external calls. Invalid immediate invocations
/// are ill-formed.
//# Complete example  Guide/01-Foundations/Examples/1_05_16-consteval.cpp

//! ================================================================
//! [1.05.17] constinit
/// Header / Library  C++20 core language
///
//! Signature / Prototype
/// constinit int state = 1;
///
//! Core Definition
/// Requires a variable with static or thread storage duration to be statically initialized. This
/// can prevent an accidental dependency on dynamic initialization order. It does not make the
/// variable const.
//! Parameters and Return Value
/// Input. Apply it to a suitable variable with an initializer that avoids dynamic initialization.
/// Outcome. The variable retains its ordinary type and can remain mutable. An initializer that
/// requires dynamic initialization makes the declaration ill-formed.
//# Complete example  Guide/01-Foundations/Examples/1_05_17-constinit.cpp

//! ================================================================
//! [1.05.18] if constexpr
/// Header / Library  C++17 core language
///
//! Signature / Prototype
/// // Language form: if constexpr (constant_condition) statement
///
//! Core Definition
/// Selects a branch using a compile-time condition. In a templated entity, a discarded branch is
/// not instantiated when the condition is no longer value-dependent after instantiation. Ordinary
/// syntax and applicable non-dependent checks still apply.
//! Parameters and Return Value
/// Input. Use a condition satisfying the constant-expression requirements.
/// Outcome. The selected branch supplies behavior. A discarded return statement does not
/// participate in return type deduction.
//# Complete example  Guide/01-Foundations/Examples/1_05_18-if-constexpr.cpp

//! ================================================================
//! [1.05.19] static_assert
/// Header / Library  C++ core language. Single-argument form since C++17.
///
//! Signature / Prototype
/// // C++20 forms: static_assert(condition);
/// //               static_assert(condition, "diagnostic");
///
//! Core Definition
/// Checks a constant-expression condition during compilation. It is useful for type and target
/// invariants that cannot change after the binary is built.
//! Parameters and Return Value
/// Input. Supply a condition meeting the language's constant-expression rules. In C++20, the
/// optional diagnostic is a string literal.
/// Outcome. A false evaluated assertion makes the program ill-formed. A successful assertion
/// generates no runtime branch.
//# Complete example  Guide/01-Foundations/Examples/1_05_19-static-assert.cpp
