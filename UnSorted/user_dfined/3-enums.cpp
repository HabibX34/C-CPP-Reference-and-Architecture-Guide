#include <iostream>

//! enums
//? when you use switch tou can`t use it with string
//? use enums to make the string can use in switch

//& how to create
/*
| enum name {the string you want to use with out ""
| after that you can write = to number if you want a specific number}
*/

//# Example
enum numbers {one=1, two=2, three=3, four=4};//* you can change the number
enum hi {hi_wrold, hi_someone, hi_person};//* the fisrt in here is 0,1,2
//* the normal number start with 0

enum year { 
    Jan=1, 
    Feb=2, 
    Mar=3, 
    Apr=4, 
    May=5, 
    Jun=6, 
    Jul=7, 
    Aug=8, 
    Sep=9, 
    Oct=10, 
    Nov=11, 
    Dec=12 
};

int main(){

    //& how to use it 
    /// first write am enum as a variable
    //| enum_name variable_name = value;
    
    //# Example
    numbers num = one;
    hi h = hi_someone;

    /// second write the switch

    //# Example
    switch(num){
        case one:
            std::cout << "this is number 1\n\n";
            break; 
        case two:
            std::cout << "this is number 2\n\n";
            break; 
        case three:
            std::cout << "this is number 3\n\n";
            break; 
        case four:
            std::cout << "this is number 4\n\n";
            break; 
    }

    switch(h){
        case 0:
            std::cout << "hi wrold\n\n";
            break; 
        case 1:
            std::cout << "hi someone\n\n";
            break; 
        case 2:
            std::cout << "hi person\n\n";
            break;
    }
    //* you can write the switch using name or number

    //! using for loops
    int i;

    for (i = Jan; i <= Dec; i++) 
        std::cout << i << " "; 
}