//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.03.21] std::expected
//! ============================================================================
/// <expected> · C++23 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Represents a value or a typed error. The wrapper stores its active alternative directly. A void
/// value type can represent success without a payload.
//! Parameters and outcome
/// Input. Construct a value on success or use unexpected to supply the error. Read error only in
/// the error state.
/// Outcome. Conversion to bool tests for a value. value throws bad_expected_access<E> on an error
/// for the shown applicable overload.
/// Language  C++23

//# Standalone source

#include <expected>

enum class PortError { outside_range };

//# [1.03.21] std::expected: Represents a value or a typed error. The wrapper stores its active
//# alternative directly. A void value type can represent success without a payload.
std::expected<int, PortError> validate_port(int port) {
    if (port < 1 || port > 65535)
        return std::unexpected(PortError::outside_range);
    return port;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const auto good = validate_port(8080);
    const auto bad = validate_port(0);
    return good && *good == 8080 && !bad && bad.error() == PortError::outside_range ? 0 : 1;
}
