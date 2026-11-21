//! [7.01.05] A rectangular CPU reference before writing a GPU kernel
/// Build: cmake --build build --target guide_extra_rectangular_matmul
/// This executable performs CPU work. Use its result to validate a native GPU
/// implementation, including non-square dimensions and rejected shape errors.

#include <array>       /// Fixed-size input fixtures live on the stack.
#include <cmath>       /// std::abs compares the result with a numeric tolerance.
#include <cstddef>     /// std::size_t represents element counts and indices.
#include <limits>      /// The maximum size protects multiplication from overflow.
#include <span>        /// A span borrows contiguous elements without copying them.
#include <stdexcept>   /// Exceptions report invalid input before indexing memory.
#include <vector>      /// The returned vector owns the output allocation.

std::size_t checked_count(std::size_t rows, std::size_t columns) {
    /// Test division before multiplying; an overflowing product cannot be repaired later.
    if (rows == 0 || columns == 0 || rows > std::numeric_limits<std::size_t>::max() / columns)
        throw std::invalid_argument("zero or overflowing matrix dimensions");
    return rows * columns;
}

std::vector<float> rectangular_matmul(std::size_t m, std::size_t k, std::size_t n,
                                     std::span<const float> a, std::span<const float> b) {
    /// A has M rows and K columns; B must have K rows and N columns.
    if (a.size() != checked_count(m, k) || b.size() != checked_count(k, n))
        throw std::invalid_argument("matrix storage does not match its shape");
    /// Value initialization fills the M*N owned output elements with zero.
    std::vector<float> c(checked_count(m, n));
    for (std::size_t row = 0; row < m; ++row) {
        for (std::size_t column = 0; column < n; ++column) {
            /// Accumulate in double to make a useful reference for float GPU arithmetic.
            double sum = 0.0;
            for (std::size_t inner = 0; inner < k; ++inner) {
                /// Row-major addressing: row*row_width + column.
                sum += static_cast<double>(a[row * k + inner]) * b[inner * n + column];
            }
            /// Store one result only after its complete dot product has been accumulated.
            c[row * n + column] = static_cast<float>(sum);
        }
    }
    return c; /// Return value optimization transfers the owned output efficiently.
}

int main() {
    //# Example 1: a 2x3 matrix times a 3x2 matrix produces a 2x2 result.
    constexpr std::array<float, 6> a{1, 2, 3, 4, 5, 6};
    constexpr std::array<float, 6> b{7, 8, 9, 10, 11, 12};
    constexpr std::array<float, 4> expected{58, 64, 139, 154};
    const auto actual = rectangular_matmul(2, 3, 2, a, b);
    for (std::size_t i = 0; i < expected.size(); ++i) {
        if (std::abs(actual[i] - expected[i]) > 1e-5f)
            return 1;
    }
    //# Example 2: reject a view with insufficient storage before reading it.
    try {
        (void)rectangular_matmul(2, 3, 2, std::span(a).first(5), b);
        return 1; /// Reaching here means the invalid shape was wrongly accepted.
    } catch (const std::invalid_argument &) {
        return 0; /// Both the useful result and the failure contract were checked.
    }
}
