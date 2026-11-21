//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Async Win32 subprocess runner and launch tests
//! ============================================================================
/// Target  Windows 10 or newer · current SDK
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The default test checks stdout, stderr, difficult argv quoting and Job timeout. The optional
/// mode invokes the PowerShell installer in preview.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <system_error>
#include <utility>
#include <windows.h>

[[noreturn]] inline void win_error(const char *operation, DWORD error = GetLastError()) {
    throw std::system_error(static_cast<int>(error), std::system_category(), operation);
}

class Handle {
  public:
    explicit Handle(HANDLE value = nullptr) noexcept : value_(value) {}
    Handle(const Handle &) = delete;
    Handle &operator=(const Handle &) = delete;
    Handle(Handle &&other) noexcept : value_(std::exchange(other.value_, nullptr)) {}
    Handle &operator=(Handle &&other) noexcept {
        if (this != &other) {
            reset();
            value_ = std::exchange(other.value_, nullptr);
        }
        return *this;
    }
    ~Handle() {
        reset();
    }
    HANDLE get() const noexcept {
        return value_;
    }
    explicit operator bool() const noexcept {
        return value_ != nullptr && value_ != INVALID_HANDLE_VALUE;
    }
    void reset() noexcept {
        if (*this)
            CloseHandle(value_);
        value_ = nullptr;
    }

  private:
    HANDLE value_;
};
