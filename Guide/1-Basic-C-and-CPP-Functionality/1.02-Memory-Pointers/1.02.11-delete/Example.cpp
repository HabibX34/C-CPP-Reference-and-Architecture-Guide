//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.11] delete
//! ============================================================================
/// C++ core language. <new> declares global deallocation functions.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// A delete-expression ordinarily destroys the object and invokes a matching deallocation function.
/// delete[] is the separate array form. A virtual destructor allows ordinary deletion through an
/// appropriate polymorphic base pointer.
//! Parameters and outcome
/// Input. Use the scalar or array form matching acquisition. Keep an owning RAII handle around
/// allocations that can be followed by exceptions.
/// Outcome. Returns void. Mismatched forms, double deletion and ordinary deletion through an
/// unsuitable base pointer cause undefined behavior.
/// Language  C++20

//# Standalone source

#include <memory>

struct Device {
    virtual ~Device() = default;
};
struct Sensor final : Device {};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    /// The default deleter invokes scalar delete through Device.
    std::unique_ptr<Device> sensor = std::make_unique<Sensor>();
    sensor.reset();
    return sensor ? 1 : 0;
}
