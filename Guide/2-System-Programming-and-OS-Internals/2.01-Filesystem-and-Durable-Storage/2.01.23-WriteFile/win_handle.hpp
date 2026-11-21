//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Win32 staged replacement and backup
//! ============================================================================
/// Target  Windows · local volume
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The target contains new and the backup contains old. A replacement failure can need path
/// reconciliation.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <system_error>
#include <utility>
#include <windows.h>

/// [2.01.25] GetLastError: Reads a per-thread Win32 error value. Other APIs can overwrite it on
/// the same thread.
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
            /// [2.01.24] CloseHandle: Releases one handle to a supported kernel object. The object can live
            /// until all references are released.
            CloseHandle(value_);
        value_ = nullptr;
    }

  private:
    HANDLE value_;
};
