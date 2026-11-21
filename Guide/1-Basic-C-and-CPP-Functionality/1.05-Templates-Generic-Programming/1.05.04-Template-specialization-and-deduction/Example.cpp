//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.05.04] Template specialization and deduction
//! ============================================================================
/// C++ core language
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Partial specialization supplies a more specific class or variable template pattern. Class
/// template argument deduction instead derives arguments at a construction site. Function templates
/// use overloads and can also have explicit specializations.
//! Parameters and outcome
/// Input. Define a primary template and a well-formed more-specialized pattern. Competing partial
/// matches must resolve unambiguously.
/// Outcome. The selected specialization defines the instantiated type. A constructor or deduction
/// guide can determine a separate class template's arguments.
/// Language  C++20

//# Standalone source

template <class T> struct BufferKind {
    static constexpr bool borrowed = false;
};

template <class T> struct BufferKind<T *> {
    static constexpr bool borrowed = true;
};

template <class T> struct Box {
    T value;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    int n = 3;
    Box box{&n}; // C++20 aggregate deduction
    static_assert(BufferKind<decltype(box.value)>::borrowed);
    return *box.value == 3 ? 0 : 1;
}
