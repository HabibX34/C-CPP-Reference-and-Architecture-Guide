#include <iostream>

int main(){
    
    //! size of thing
    /// to knew the size of any thing use sizeof()

    //& how to use
    /// after you write sizeof(write here the thing you want to know his size)

    //# Example
    int num = 2;
    std::cout << "this is size of num:" << sizeof(num) << "Bytes" << '\n';
    std::cout << "this is size of integer:" << sizeof(int) << "Bytes" << '\n';
    std::cout << "this is size of double:" << sizeof(double) << "Bytes" << '\n';
    std::cout << "this is size of float:" << sizeof(float) << "Bytes" << '\n';
    std::cout << "this is size of char:" << sizeof(char) << "Bytes" << '\n';
    std::cout << "this is size of string:" << sizeof(std::string) << "Bytes" << '\n';
    std::cout << "this is size of boolen:" << sizeof(bool) << "Bytes" << '\n';
    return 0;
}