//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.02.22] std::pmr::monotonic_buffer_resource
//! ============================================================================
/// <memory_resource> · C++17 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Serves allocations from an initial buffer and additional upstream blocks as needed. Individual
/// deallocation is a no-op. release returns upstream allocations and resets the resource state. The
/// arena is suited to a bounded phase such as one parse or frame.
//! Parameters and outcome
/// Input. Keep the backing buffer and upstream resource alive. Supply null_memory_resource as
/// upstream when overflow must fail instead of allocating elsewhere.
/// Outcome. Allocation can throw when the configured capacity is exhausted. Destroy dependent
/// containers before releasing or destroying the arena.
/// Language  C++20

//# Standalone source

#include <cstddef>
#include <memory_resource>
#include <vector>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    alignas(std::max_align_t) std::byte buffer[512];
    //# [1.02.22] std::pmr::monotonic_buffer_resource: Serves allocations from an initial buffer and
    //# additional upstream blocks as needed. Individual deallocation is a no-op. release returns
    //# upstream allocations and resets the resource state. The arena is suited to a bounded phase
    //# such as one parse or frame.
    std::pmr::monotonic_buffer_resource arena{buffer, sizeof buffer,
                                              std::pmr::null_memory_resource()};
    {
        std::pmr::vector<int> jobs{&arena};
        jobs.reserve(8);
        jobs.push_back(17);
        if (jobs.front() != 17)
            return 1;
    }
    arena.release();
}
