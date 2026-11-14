#include <iostream>
typedef std::string str_t;
//! Functions return

//? is a function return a value back to where you cell it

//& how to create
/*
/ like the void but the deffrint is write the return data type
| data_type the_function_name();
|
|
|
| data_type the_function_name(){
|     code
|     return the_same_data_type_like_up;
| }
*/

//# Example
int number(){
    return 1092;
}

str_t name(){
    return "person";
}

int main(){
    number();
    //* when you run the fill it won`t print any thing you need to write cout
    std::cout << number() << '\n';
    std::cout << name();
    return 0;
}