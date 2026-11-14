#include <iostream>
//! templates functions
//? use it to create a function that return any data type 

//& how ot use
/// first named the templeate
//# Example
template <typename T>

/// second create a function and use the template where the data type is place
//# Example
T max(T x, T y){//* this function will found the max value
    return ( x > y ) ? x : y;
}

//* know if i cell the function and give it two different data types
//* it will give me an error becuse it only gut one data type

//& how to fix this
/// first create a templeate and add two names
//# Example
template <typename Y, typename U>
//* if i run it and give it two different it will give you an error
//* becuse you need to change the the the return data type to auto
auto min(Y x, U y){//* this function will found the min value
    return ( x < y ) ? x : y;
}

int main(){
    std::cout << "this is max for int: " << max(2,6) << '\n';
    std::cout << "this is max for double: " << max(2.4,1.3) << '\n';
    std::cout << "this is max for char: " << max('D','B') << '\n';
    std::cout << "this is min for int and double: " << min(5,6.2) << '\n';
    std::cout << "this is min for int and double: " << min(7,3.5) << '\n';
    return 0;
}