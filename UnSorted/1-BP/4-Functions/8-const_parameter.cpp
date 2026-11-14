#include <iostream>

//! const parameter
/// is like const
/// make the code read only but for functions

int after_year(const int age);

int main(){
    std::cout << "your old after a year will be\n" << after_year(18);
}

int after_year(const int age){
    return age +1;
}