#include "core.hpp"

int main() {
    // Explicit exit status works even with NDEBUG defined in Release.
    return core::value() == 42 ? 0 : 1;
}

