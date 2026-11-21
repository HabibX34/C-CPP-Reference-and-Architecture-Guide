//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.07] std::lock_guard
//! ============================================================================
/// <mutex> · C++11 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Manages one lock for its scope. The normal constructor locks and the destructor unlocks. The
/// adoption form assumes ownership already held by the calling thread.
//! Parameters and outcome
/// Input. Supply a compatible mutex that outlives the guard. Give the guard a name to retain it for
/// the intended scope.
/// Outcome. Construction can propagate a lock failure. Successful construction ensures cleanup on
/// both normal and exceptional exit.
/// Language  C++20

//# Standalone source

#include <mutex>

class Count {
  public:
    void add() {
        //# [1.06.07] std::lock_guard: Manages one lock for its scope. The normal constructor locks and
        //# the destructor unlocks. The adoption form assumes ownership already held by the calling
        //# thread.
        std::lock_guard lock(mutex_);
        ++value_;
    }
    int get() {
        std::lock_guard lock(mutex_);
        return value_;
    }

  private:
    std::mutex mutex_;
    int value_ = 0;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    Count count;
    count.add();
    return count.get() == 1 ? 0 : 1;
}
