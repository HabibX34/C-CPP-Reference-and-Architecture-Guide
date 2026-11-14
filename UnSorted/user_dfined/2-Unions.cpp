#include <iostream>

//! A-unions
//? unions is like structures but have one different is all member variables share the same memory location
/// write it like structure but with the keyword 'union'
//| union union_name{ member_variables };

//# Example
union memory{
    int number;
    char SC;
    bool B;
    float fl;
};

void print_members(memory &m);
void prinr_address(memory &m);
int main(){
    //! B-unions
    memory m1;
    union memory m2;
    m1.number = 1;
    print_members(m1);
    prinr_address(m1);
    std::cout << std::endl;
    m1.number = 0;
    print_members(m1);
    prinr_address(m1);
    std::cout << std::endl;
    m1.SC = 'A';
    print_members(m1);
    prinr_address(m1);
    std::cout << std::endl;
    m1.fl = 4.5;
    print_members(m1);
    prinr_address(m1);
    std::cout << std::endl;
    std::cout << sizeof(m1) << std::endl;
    return 0;
}

void print_members(memory &m){
    std::cout 
    << "number addres = "
    << m.number
    << ", SC addres = "
    << m.SC
    << ", B addres = "
    << m.B
    << ", fl addres = "
    << m.fl
    << std::endl;
}

void prinr_address(memory &m){
    std::cout 
    << "number = "
    << &m.number
    << ", SC = "
    << &m.SC
    << ", B = "
    << &m.B
    << ", fl = "
    << &m.fl
    << std::endl;
}
