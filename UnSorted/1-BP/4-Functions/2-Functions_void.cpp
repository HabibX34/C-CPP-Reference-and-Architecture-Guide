#include <iostream>

//! void functions

//? vois functions that don`t return any value

//& how to create
/// there is to ways to do it 


//& declaration after that definition

//| declaration the function
/*
/ 1- to declaration first thing you need to do is writing void
/ 2- choose a name
/ 3- ()
| void the_function_name();
*/

//# Example
void hi_world();

//| definition the function
/*
/ 1- write what you write in the declaration
/ 2- {write the code}
| void the_function_name(){
|     code
| }
*/

//# Example
void hi_world(){
    std::cout << "this function will print:\nhi world\n\n";
}

//& declaration and definition

//#Example
void hi_bro(){
    std::cout << "this function will print:\nhi bro\n\n";
}


//& cell the function
/// to cell the function you need to write in the main function
int main(){
    /*
    / to cell write the function name
    | the_function_name();
    */

    //# Example
    hi_world();
    hi_bro();
    return 0;
}