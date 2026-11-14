#include <iostream>
#include <cmath>  //* Include <cmath> for math functions



// Functions for performing mathematical operations

int main() {

    //! operators

    int number = 10;
    int num = 2;
    //# operators and Example:

    /// + = addition
    std::cout << (number + num) << '\n'; //? addition
    /// - = subtraction
    std::cout << (number - num) << '\n'; //? subtraction
    /// * = multiplication
    std::cout << (number * num) << '\n'; //? multiplication
    /// / = division
    std::cout << (number / num) << '\n'; //? division
    /// % = modulus (remainder)
    std::cout << (number % num) << '\n'; //? modulus (remainder)

    std::cout << '\n' << "is math" << "\n\n";

    
    double x = 10;
    double y = 5;
    int n = 4;
    int s = -4;
    float k = 10.24;

    //# Useful math-related functions and Exmaple:


    /// std::max(x, y) returns the largest number (10)
    std::cout << std::max(x, y) << std::endl;

    /// std::min(x, y) returns the smallest number (5)
    std:: cout << std::min(x, y) << std::endl;

    /// pow(x, 2) returns the power of x ^ 2 (100)
    std::cout << pow(x, 2) << std::endl;

    /// sqrt(n) returns the square root of n (2)
    std::cout << sqrt(n) << std::endl;

    /// abs(s) returns the absolute value of s (4)
    std::cout << abs(s) << std::endl;
    std::cout << abs(12) << std::endl; //? Absolute value of 12 is 12

    /// floor(k) returns k without the decimal part (10)
    std::cout << floor(k) << std::endl;

    /// ceil(k) returns k+1 without the decimal part (11)
    std::cout << ceil(k) << std::endl;

    /// round(k)
    std::cout << round(k) << std::endl;
    return 0;
}
