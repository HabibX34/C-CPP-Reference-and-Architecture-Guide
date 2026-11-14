#include <iostream>

int main(){
    //! Logical operators

    //? is operators return true and false by logical Gate
    
    bool first = true;
    bool last = false;

    //* true = 1, false = 0

    //& And=&& return true if all values are true
    std::cout << (first && last) << "\n\n";
    //& Or=|| return true if one of the values are true
    std::cout << (first || last) << "\n\n";
    //& Not=! return the reverse of the value
    std::cout << "the value of first is true and this`s the reverse  " << !first << "\n\n";
    return 0;
}
// wjmzbmr