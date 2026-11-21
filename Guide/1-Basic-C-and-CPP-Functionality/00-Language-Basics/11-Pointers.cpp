//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Addresses pointers and dynamic ownership
//! ============================================================================
/// Adapted from UnSorted/1-BP/3-loop_conditions/6-pointers.Cpp
/// Standard C++20. Platforms Windows, Linux and macOS.
/// Markers use //! for headings, /// for explanations and //# for examples.
///
/// & obtains an address and * dereferences a valid pointer to a live object.
/// nullptr represents a null pointer. A null pointer cannot be dereferenced.
/// An owning allocation must have exactly one matching release path.
/// vector is a useful owner for a runtime-sized array. The raw example shows the matching delete.

#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main() {
    std::string name = "person";
    int age = 18;
    std::string *name_pointer = &name;
    int *age_pointer = &age;

    //# These pointers borrow local objects
    std::cout << static_cast<const void *>(name_pointer) << '\n'
              << *name_pointer << ' ' << *age_pointer << '\n';
    const int *absent = nullptr;
    if (absent)
        return 1;

    //# Demonstrate the scalar allocation pair with a bounded, nonthrowing path
    int *raw = new int{204};
    const int saved = *raw;
    delete raw;
    raw = nullptr;

    //! Automatic owners handle exceptions and early returns
    auto owned = std::make_unique<int>(204);
    std::vector<int> runtime_values(3, 0);
    for (std::size_t i = 0; i < runtime_values.size(); ++i)
        runtime_values[i] = static_cast<int>(i + 1);

    //# An array new-expression uses array deletion
    int *array = new int[3]{1, 2, 3};
    const int last = array[2];
    delete[] array;
    return saved == *owned && last == runtime_values.back() ? 0 : 1;
}
