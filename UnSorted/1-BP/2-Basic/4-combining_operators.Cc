#include <iostream>

int main() {
    int num1 = 10;
    int num2 = 4;

    //! Combining operators:
    /// <=>
    
    //? Return true if num1 is equal to num2
    std::cout << (num1 == num2) << "\n\n";

    //? Return true if num1 is greater than num2
    std::cout << (num1 > num2) << "\n\n";

    //? Return true if num1 is greater than or equal to num2
    std::cout << (num1 >= num2) << "\n\n";

    //? Return true if num1 is less than num2
    std::cout << (num1 < num2) << "\n\n";

    //? Return true if num1 is less than or equal to num2
    std::cout << (num1 <= num2) << "\n\n";

    
    //* Note: You can use these operators with numeric data types,
    //* but they don`t work the same with text.
    return 0;
}
