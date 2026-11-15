//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Reverse mode gradients optimizer and linear training
//! ============================================================================
/// Target  Windows, Linux and macOS
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// Centered differences agree with analytic gradients. Training lowers held-out error and the
/// parameters round-trip.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#pragma once
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

/// [6.02.14] Checkpoint: Serializes a versioned finite parameter vector and validates it on read.
/// The example persists weights for an SGD fixture.
struct Checkpoint {
    static void save(const std::filesystem::path &file, std::span<const double> w,
                     std::string_view magic = "CCREF_LINEAR_1") {
        std::ofstream out(file);
        out.imbue(std::locale::classic());
        out << magic << ' ' << w.size() << '\n'
            << std::setprecision(std::numeric_limits<double>::max_digits10);
        for (double value : w) {
            if (!std::isfinite(value))
                throw std::domain_error("checkpoint number");
            out << value << '\n';
        }
        out.close();
        if (!out)
            throw std::runtime_error("write checkpoint");
    }
    static std::vector<double> load(const std::filesystem::path &file, std::size_t size,
                                    std::string_view expected = "CCREF_LINEAR_1") {
        std::ifstream in(file);
        in.imbue(std::locale::classic());
        std::string magic;
        std::size_t count{};
        if (!(in >> std::setw(64) >> magic >> count) || magic != expected || count != size ||
            count > (1u << 20))
            throw std::runtime_error("checkpoint header");
        std::vector<double> result(count);
        for (double &n : result)
            if (!(in >> n) || !std::isfinite(n))
                throw std::runtime_error("checkpoint body");
        in >> std::ws;
        if (!in.eof())
            throw std::runtime_error("checkpoint trailing bytes");
        return result;
    }
};
