//! SWIFT SYSTEMS REFERENCE | OWNING C++20 VALUES FOR DIRECT INTEROP
#pragma once
#include <string>
#include <vector>
#include <span>
#if defined(__clang__)
#define GUIDE_LIFETIMEBOUND [[clang::lifetimebound]]
#else
#define GUIDE_LIFETIMEBOUND
#endif
class NativeSamples {
    std::vector<double> values_;
public:
    NativeSamples() noexcept { try { values_={1,2,3}; } catch(...) {} }
    std::size_t count() const noexcept { return values_.size(); }
    double sum() const noexcept { double n=0;for(double v:values_)n+=v;return n; }
    std::string title() const noexcept { try { return "owning C++ value"; } catch(...) { return {}; } }
    std::vector<double> copyValues() const noexcept { try { return values_; } catch(...) { return {}; } }
    std::span<const double> view() const GUIDE_LIFETIMEBOUND { return values_; }
};
