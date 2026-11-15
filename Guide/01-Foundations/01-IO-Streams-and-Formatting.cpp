//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.01] I/O Streams & Formatting
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

/// Stream APIs expose different error channels. Use the one that matches the boundary, then check
/// it where the data is consumed. Terminal buffering, synchronization, encoding and newline
/// translation affect what the caller observes.

//! Console Output

//! ================================================================
//! [1.01.01] std::cout
/// Header / Library  <iostream> · C++ standard library
///
//! Signature / Prototype
/// extern ostream cout;
///
//! Core Definition
/// The standard output stream is associated with stdout. Formatted insertion uses its stream
/// buffer, formatting flags and locale. A newline and a flush are distinct operations. A flush only
/// advances data through the stream layer.
//! Parameters and Return Value
/// Input. Insert values through operator<<. Chain operations through the returned ostream
/// reference.
/// Outcome. Inspect the stream state after output. An enabled exception mask can turn state changes
/// into ios_base::failure.
//# Complete example  Guide/01-Foundations/Examples/1_01_01-std-cout.cpp

//! ================================================================
//! [1.01.02] std::cerr
/// Header / Library  <iostream> · C++ standard library
///
//! Signature / Prototype
/// extern ostream cerr;
///
//! Core Definition
/// The standard diagnostic stream is associated with stderr. Its initial unitbuf flag requests a
/// flush after each formatted operation, and it is initially tied to cout. Frequent small
/// diagnostic writes can therefore add latency.
//! Parameters and Return Value
/// Input. Insert diagnostic fields using the same formatted interface as cout.
/// Outcome. The ostream state reports failures. Coordinate writes if complete messages from
/// different threads must stay intact.
//# Complete example  Guide/01-Foundations/Examples/1_01_02-std-cerr.cpp

//! ================================================================
//! [1.01.03] std::printf
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// int printf(const char* format, ...);
///
//! Core Definition
/// Formats promoted variadic arguments and writes to stdout. The conversion specifiers determine
/// how the callee interprets each argument. A mismatched argument type or an untrusted format
/// string can cause undefined behavior.
//! Parameters and Return Value
/// Input. Use a format string whose conversions match the promoted argument types. Use %zu for
/// size_t.
/// Outcome. Returns the number of characters transmitted, or a negative value on an output or
/// encoding error.
//# Complete example  Guide/01-Foundations/Examples/1_01_03-std-printf.cpp

//! ================================================================
//! [1.01.04] std::print
/// Header / Library  <print> · C++23 standard library
///
//! Signature / Prototype
/// template<class... Args>
/// void print(format_string<Args...> fmt, Args&&... args);
/// template<class... Args>
/// void print(FILE* stream, format_string<Args...> fmt, Args&&... args);
///
//! Core Definition
/// Formats arguments with the standard formatting machinery and writes to stdout or the specified C
/// stream. The format_string constructor checks a literal against its argument types. The ordinary
/// literal encoding affects the Unicode output path.
//! Parameters and Return Value
/// Input. Provide a supported format, its arguments and an open output stream for the FILE*
/// overload.
/// Outcome. Returns void. An output failure can throw system_error. Formatting and allocation can
/// also throw.
//# Complete example  Guide/01-Foundations/Examples/1_01_04-std-print.cpp

//! ================================================================
//! [1.01.05] std::println
/// Header / Library  <print> · C++23 standard library
///
//! Signature / Prototype
/// template<class... Args>
/// void println(format_string<Args...> fmt, Args&&... args);
/// template<class... Args>
/// void println(FILE* stream, format_string<Args...> fmt, Args&&... args);
///
//! Core Definition
/// Writes a formatted record followed by a newline. The selected declarations are the formatted
/// overloads from the C++23 working draft. Buffering remains a property of the output stream and
/// implementation path.
//! Parameters and Return Value
/// Input. A typed format plus its arguments. The FILE* form directs the record to the supplied
/// stream.
/// Outcome. Returns void. An output failure can throw system_error. Formatting and allocation
/// failures can propagate.
//# Complete example  Guide/01-Foundations/Examples/1_01_05-std-println.cpp

//! Console Input

//! ================================================================
//! [1.01.06] std::cin
/// Header / Library  <iostream> · C++ standard library
///
//! Signature / Prototype
/// extern istream cin;
///
//! Core Definition
/// The standard input stream is associated with stdin. Formatted extraction uses locale and stream
/// state. cin starts tied to cout, so input may flush pending output. Failed extraction can leave
/// later reads blocked by failbit until state and input are handled.
//! Parameters and Return Value
/// Input. Pass a writable destination to operator>>. The character extraction below skips leading
/// whitespace by default.
/// Outcome. The returned stream reference indicates extraction failure. Distinguish EOF from an
/// invalid record if retry behavior depends on it.
//# Complete example  Guide/01-Foundations/Examples/1_01_06-std-cin.cpp

//! ================================================================
//! [1.01.07] std::getline
/// Header / Library  <string> · C++ standard library
///
//! Signature / Prototype
/// template<class charT, class traits, class Allocator>
/// basic_istream<charT, traits>&
///   getline(basic_istream<charT, traits>& is,
///           basic_string<charT, traits, Allocator>& str, charT delim);
/// template<class charT, class traits, class Allocator>
/// basic_istream<charT, traits>&
///   getline(basic_istream<charT, traits>& is,
///           basic_string<charT, traits, Allocator>& str);
///
//! Core Definition
/// An unformatted read into a string. The delimiter is consumed and excluded from the result. The
/// default delimiter is the stream-widened newline. A successfully extracted empty line and an
/// immediate EOF are distinct.
//! Parameters and Return Value
/// Input. Supply a source and a writable string. A prior formatted extraction can leave a pending
/// newline. Apply a record-size limit before accumulating arbitrary untrusted input.
/// Outcome. Returns the source stream by reference. EOF sets eofbit. Extracting no characters,
/// including the delimiter, sets failbit.
//# Complete example  Guide/01-Foundations/Examples/1_01_07-std-getline.cpp

//! ================================================================
//! [1.01.08] std::scanf
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// int scanf(const char* format, ...);
///
//! Core Definition
/// Scans stdin according to the conversion format and stores results through typed pointers.
/// Unbounded %s can overrun the destination. A numeric conversion whose result cannot be
/// represented in the destination type has undefined behavior.
//! Parameters and Return Value
/// Input. Use a trusted literal and exact pointer types. A %7s field needs room for seven
/// characters plus the terminating null.
/// Outcome. Returns the count of assigned fields. Returns EOF if an input failure occurs before the
/// first conversion completes. Zero can indicate a matching failure.
//# Complete example  Guide/01-Foundations/Examples/1_01_08-std-scanf.cpp

//! ================================================================
//! [1.01.09] std::fgets
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// char* fgets(char* s, int n, FILE* stream);
///
//! Core Definition
/// Reads at most n minus one characters, retaining a newline if it fits, and adds a null terminator
/// on success. A long logical line can arrive in multiple reads. C string consumers cannot
/// distinguish embedded null bytes from terminators without additional framing.
//! Parameters and Return Value
/// Input. Supply writable space for n bytes, an open input stream and a practical n of at least
/// two.
/// Outcome. Returns s on success or null on EOF before a character or a read error. After an error,
/// discard the destination contents.
//# Complete example  Guide/01-Foundations/Examples/1_01_09-std-fgets.cpp

//! File Streams

//! ================================================================
//! [1.01.10] std::ifstream
/// Header / Library  <fstream> · C++ standard library
///
//! Signature / Prototype
/// using ifstream = basic_ifstream<char>;
/// explicit basic_ifstream(const char* s, ios_base::openmode mode = ios_base::in);
/// bool is_open() const;
/// void close();
///
//! Core Definition
/// An owning input stream with a file buffer. Opening adds input mode. Its destructor releases the
/// file, and a read can fail independently of whether the file opened successfully.
//! Parameters and Return Value
/// Input. Supply a path and the intended mode. Use binary mode for exact bytes. A filesystem::path
/// is useful for native path encoding.
/// Outcome. Test the stream after opening and reading. is_open() only indicates that a file is
/// associated with the buffer.
//# Complete example  Guide/01-Foundations/Examples/1_01_10-std-ifstream.cpp

//! ================================================================
//! [1.01.11] std::ofstream
/// Header / Library  <fstream> · C++ standard library
///
//! Signature / Prototype
/// using ofstream = basic_ofstream<char>;
/// explicit basic_ofstream(const char* s, ios_base::openmode mode = ios_base::out);
/// bool is_open() const;
/// void close();
///
//! Core Definition
/// An owning output stream with a file buffer. Default output opening can create or truncate the
/// file. Buffered output may report failure during close even when insertion appeared successful.
//! Parameters and Return Value
/// Input. Choose truncation or append intentionally. Use an explicit scratch destination for this
/// example.
/// Outcome. Test after open, write and explicit close if success matters. A flush or close is not a
/// durability barrier.
//# Complete example  Guide/01-Foundations/Examples/1_01_11-std-ofstream.cpp

//! ================================================================
//! [1.01.12] std::fstream
/// Header / Library  <fstream> · C++ standard library
///
//! Signature / Prototype
/// using fstream = basic_fstream<char>;
/// explicit basic_fstream(const char* s,
///                        ios_base::openmode mode = ios_base::in | ios_base::out);
/// bool is_open() const;
/// void close();
///
//! Core Definition
/// An owning bidirectional file stream. The underlying file buffer maintains a joint file position.
/// Apply the update-stream sequencing rules when changing direction and clear a recoverable stream
/// state before seeking if needed.
//! Parameters and Return Value
/// Input. Specify in and out plus a deliberate create or truncate policy. The default in|out opens
/// an existing file without truncating.
/// Outcome. A failed open, seek, read, write or close sets stream state. Read and write can each
/// fail independently.
//# Complete example  Guide/01-Foundations/Examples/1_01_12-std-fstream.cpp

//! C File I/O

//! ================================================================
//! [1.01.13] std::FILE
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// // Standardized as an object type. Its representation is unspecified.
/// // File operations receive a FILE*.
///
//! Core Definition
/// Represents C stream state, which can include buffering, an orientation, position and error
/// indicators. Obtain pointers from the runtime. Copying an underlying FILE object cannot duplicate
/// the stream contract.
//! Parameters and Return Value
/// Input. Pass a valid FILE* to a compatible operation while the stream is open.
/// Outcome. An owning caller closes a stream it opened. stdout, stdin and stderr are
/// runtime-provided streams.
//# Complete example  Guide/01-Foundations/Examples/1_01_13-std-FILE.cpp

//! ================================================================
//! [1.01.14] std::fopen
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// FILE* fopen(const char* filename, const char* mode);
///
//! Core Definition
/// Opens a file and attaches a C stream. Mode sets access, update, append and text or binary
/// behavior. The interpretation of a narrow path is platform-specific.
//! Parameters and Return Value
/// Input. Pass a null-terminated path and a valid mode such as rb or wb. wb truncates an existing
/// file.
/// Outcome. Returns a FILE* or a null pointer. Close a successfully opened stream once, including
/// on later errors.
//# Complete example  Guide/01-Foundations/Examples/1_01_14-std-fopen.cpp

//! ================================================================
//! [1.01.15] std::fread
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// size_t fread(void* ptr, size_t size, size_t nmemb, FILE* stream);
///
//! Core Definition
/// Reads up to nmemb complete objects of size bytes into writable storage. The return is an element
/// count, and an incomplete element has an indeterminate value. With size set to one, the count is
/// a byte count.
//! Parameters and Return Value
/// Input. Provide a writable region large enough for the requested count. Validate multiplication
/// when the sizes originate outside the program.
/// Outcome. A short read can mean EOF or an error. Query feof and ferror after a short result when
/// the distinction matters.
//# Complete example  Guide/01-Foundations/Examples/1_01_15-std-fread.cpp

//! ================================================================
//! [1.01.16] std::fwrite
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// size_t fwrite(const void* ptr, size_t size, size_t nmemb, FILE* stream);
///
//! Core Definition
/// Writes the object representation of consecutive items through a C stream. A complete count can
/// reflect successful buffering. A short count can leave a partial record in the output.
//! Parameters and Return Value
/// Input. Supply readable bytes with valid bounds and an open output stream. Encode portable
/// formats explicitly.
/// Outcome. Returns the number of elements successfully written. Check close separately to catch
/// deferred failures.
//# Complete example  Guide/01-Foundations/Examples/1_01_16-std-fwrite.cpp

//! ================================================================
//! [1.01.17] std::fseek
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// int fseek(FILE* stream, long int offset, int whence);
///
//! Core Definition
/// Changes the stream position and clears its EOF indicator on success. Binary streams use byte
/// offsets where supported. For text streams, use an offset of zero or a position previously
/// returned by ftell on that stream with SEEK_SET.
//! Parameters and Return Value
/// Input. Pass the open stream, a representable long offset and SEEK_SET, SEEK_CUR or SEEK_END as
/// supported by that stream.
/// Outcome. Returns zero on success and nonzero on failure. Large files can require the
/// platform-specific 64-bit positioning APIs.
//# Complete example  Guide/01-Foundations/Examples/1_01_17-std-fseek.cpp

//! ================================================================
//! [1.01.18] std::ftell
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// long int ftell(FILE* stream);
///
//! Core Definition
/// Obtains the stream's position indicator. For text streams, the value is useful as an opaque
/// cookie for a later seek. For binary streams, it describes the offset in characters from the
/// beginning where representable.
//! Parameters and Return Value
/// Input. Pass an open stream that supports positioning.
/// Outcome. Returns the position or -1L on failure. The standard specifies a positive errno value
/// on failure.
//# Complete example  Guide/01-Foundations/Examples/1_01_18-std-ftell.cpp

//! ================================================================
//! [1.01.19] std::fclose
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// int fclose(FILE* stream);
///
//! Core Definition
/// Flushes pending output and closes the associated file. Even if the close fails, the caller must
/// treat the stream as invalid and surface the failure instead of attempting a second close.
//! Parameters and Return Value
/// Input. Pass an open stream that this path owns.
/// Outcome. Returns zero on success or EOF on detected failure. Successful close does not establish
/// crash durability.
//# Complete example  Guide/01-Foundations/Examples/1_01_19-std-fclose.cpp

//! ================================================================
//! [1.01.20] std::ferror
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// int ferror(FILE* stream);
///
//! Core Definition
/// Queries the stream's error indicator. It records a stream error independently of the end-of-file
/// indicator, and testing it does not clear the state.
//! Parameters and Return Value
/// Input. Provide a valid FILE* after the operation being checked.
/// Outcome. Returns nonzero if the indicator is set. Use errno only where the failing function
/// specifies it and capture it at the failure site.
//# Complete example  Guide/01-Foundations/Examples/1_01_20-std-ferror.cpp

//! ================================================================
//! [1.01.21] std::fflush
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// int fflush(FILE* stream);
///
//! Core Definition
/// Delivers unwritten output to the host environment. A null argument flushes all streams for which
/// the operation is defined. ISO C does not define fflush on an input stream, or on an update
/// stream whose last operation was input.
//! Parameters and Return Value
/// Input. Provide an output stream, a suitable update stream or null.
/// Outcome. Returns zero or EOF. An output flush is separate from OS-specific durability
/// guarantees.
//# Complete example  Guide/01-Foundations/Examples/1_01_21-std-fflush.cpp

//! Formatting and Bounded Conversion

//! ================================================================
//! [1.01.22] std::format
/// Header / Library  <format> · C++20 standard library
///
//! Signature / Prototype
/// template<class... Args>
/// string format(format_string<Args...> fmt, Args&&... args);
/// template<class... Args>
/// string format(const locale& loc, format_string<Args...> fmt, Args&&... args);
///
//! Core Definition
/// Builds a string using each argument's formatter. Literal format strings receive compile-time
/// checking in conforming C++20 libraries with the applicable defect resolutions. The result can
/// require allocation.
//! Parameters and Return Value
/// Input. Provide format-compatible arguments and optionally a locale. A format string from
/// configuration needs a runtime formatting interface.
/// Outcome. Returns an owning string. Allocation, custom formatters and runtime formatting checks
/// can throw.
//# Complete example  Guide/01-Foundations/Examples/1_01_22-std-format.cpp

//! ================================================================
//! [1.01.23] std::snprintf
/// Header / Library  <cstdio> · C standard I/O through the C++ library
///
//! Signature / Prototype
/// int snprintf(char* s, size_t n, const char* format, ...);
///
//! Core Definition
/// Formats into a caller-provided character buffer. With positive n, it writes at most n minus one
/// characters plus a terminator on success, including when the result truncates.
//! Parameters and Return Value
/// Input. Supply a buffer and its capacity, a trusted format and matching promoted types. With n
/// equal to zero, s may be null.
/// Outcome. A negative result signals an encoding error. A nonnegative result at least n means the
/// buffer could not hold the complete output. The count excludes the terminator.
//# Complete example  Guide/01-Foundations/Examples/1_01_23-std-snprintf.cpp

//! ================================================================
//! [1.01.24] std::to_chars
/// Header / Library  <charconv> · C++17 standard library. The shown integer overloads become
/// constexpr in C++23.
///
//! Signature / Prototype
/// to_chars_result to_chars(char* first, char* last, int value, int base = 10);
/// to_chars_result to_chars(char* first, char* last, double value,
///                          chars_format fmt, int precision);
///
//! Core Definition
/// Writes a locale-independent numeric representation into the half-open buffer range. The integer
/// example allocates no temporary string. The function does not append a null terminator.
//! Parameters and Return Value
/// Input. Supply a valid writable range. For integers, base is between 2 and 36 inclusive.
/// Outcome. On success, ec is value-initialized and ptr points past the output. On insufficient
/// space, ec is errc::value_too_large, ptr equals last and the buffer contents are unspecified.
//# Complete example  Guide/01-Foundations/Examples/1_01_24-std-to-chars.cpp

//! ================================================================
//! [1.01.25] std::from_chars
/// Header / Library  <charconv> · C++17 standard library. The shown integer overloads become
/// constexpr in C++23.
///
//! Signature / Prototype
/// from_chars_result from_chars(const char* first, const char* last,
///                              int& value, int base = 10);
/// from_chars_result from_chars(const char* first, const char* last,
///                              double& value, chars_format fmt = chars_format::general);
///
//! Core Definition
/// Parses a number from a bounded range with locale-independent grammar. Integer parsing does not
/// skip leading whitespace, accept a leading plus or consume a hexadecimal 0x prefix.
//! Parameters and Return Value
/// Input. Pass [first, last), the result variable and a valid base or floating-point format. Check
/// complete consumption for a whole-record grammar.
/// Outcome. invalid_argument means no matching characters and result_out_of_range means the parsed
/// value does not fit. Both leave value unchanged. A successful prefix can leave unconsumed input.
//# Complete example  Guide/01-Foundations/Examples/1_01_25-std-from-chars.cpp
