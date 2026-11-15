//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.10] std::shared_mutex
//! ============================================================================
/// <shared_mutex> · C++17 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Allows multiple shared owners or one exclusive owner. It can support read-heavy workloads, but
/// scheduling and fairness are implementation-dependent. Reader-to-writer upgrades need an explicit
/// protocol and revalidation.
//! Parameters and outcome
/// Input. Use shared mode for reads and exclusive mode for mutations. Use the same mutex for every
/// access to protected state.
/// Outcome. Shared acquisition can block or fail through the applicable lock error contract. There
/// is no portable upgrade operation.
/// Language  C++20

//# Standalone source

#include <mutex>
#include <shared_mutex>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    //# [1.06.10] std::shared_mutex: Allows multiple shared owners or one exclusive owner. It can
    //# support read-heavy workloads, but scheduling and fairness are implementation-dependent.
    //# Reader-to-writer upgrades need an explicit protocol and revalidation.
    std::shared_mutex lock;
    int version = 0;
    {
        std::unique_lock writer(lock);
        version = 7;
    }
    std::shared_lock reader(lock);
    return version == 7 ? 0 : 1;
}
