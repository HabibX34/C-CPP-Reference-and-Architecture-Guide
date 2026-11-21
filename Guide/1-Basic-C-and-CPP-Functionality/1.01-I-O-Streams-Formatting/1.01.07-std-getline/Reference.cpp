//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01.07] std::getline
//! ============================================================================
/// Index category: Console Input
/// Header / Library: <string> · C++ standard library

//! Signature / Prototype
/// template<class charT, class traits, class Allocator>
/// basic_istream<charT, traits>&
///   getline(basic_istream<charT, traits>& is,
///           basic_string<charT, traits, Allocator>& str, charT delim);
/// template<class charT, class traits, class Allocator>
/// basic_istream<charT, traits>&
///   getline(basic_istream<charT, traits>& is,
///           basic_string<charT, traits, Allocator>& str);

//! Definition and cost
/// An unformatted read into a string. The delimiter is consumed and excluded from the result. The
/// default delimiter is the stream-widened newline. A successfully extracted empty line and an
/// immediate EOF are distinct.

//! Parameters, return value and failure states
/// Input. Supply a source and a writable string. A prior formatted extraction can leave a pending
/// newline. Apply a record-size limit before accumulating arbitrary untrusted input.
/// Outcome. Returns the source stream by reference. EOF sets eofbit. Extracting no characters,
/// including the delimiter, sets failbit.

//! Platform and build
/// Windows, Linux and macOS
/// From the repository root: cmake --build build --target guide_1_01_07
//# Complete program: Guide/1-Basic-C-and-CPP-Functionality/1.01-I-O-Streams-Formatting/1.01.07-std-getline/Example.cpp
