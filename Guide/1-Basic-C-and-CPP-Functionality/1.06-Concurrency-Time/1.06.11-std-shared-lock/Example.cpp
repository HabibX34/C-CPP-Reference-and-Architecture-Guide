//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [1.06.11] std::shared_lock
//! ============================================================================
/// <shared_mutex> · C++14 standard library
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Definition
/// Owns shared access to a shared-lockable mutex. Its destructor releases shared ownership if held.
/// Borrowed references obtained under protection may require longer protection than the local guard
/// supplies.
//! Parameters and outcome
/// Input. Supply a live shared-lockable mutex. Read or copy a consistent snapshot while the lock is
/// held.
/// Outcome. owns_lock reports handle state. A successful guard releases shared ownership at scope
/// exit.
/// Language  C++20

//# Standalone source

#include <shared_mutex>

class Snapshot {
  public:
    int read() const {
        //# [1.06.11] std::shared_lock: Owns shared access to a shared-lockable mutex. Its destructor
        //# releases shared ownership if held. Borrowed references obtained under protection may require
        //# longer protection than the local guard supplies.
        std::shared_lock lock(mutex_);
        return value_;
    }

  private:
    mutable std::shared_mutex mutex_;
    int value_ = 7;
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    const Snapshot snapshot;
    return snapshot.read() == 7 ? 0 : 1;
}
