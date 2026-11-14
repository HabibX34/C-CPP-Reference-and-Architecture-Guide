#include <iostream>

//! inline functions
//? inline functions when you cell it replace the code inside it with the cell 

//& how to write it
/// add "inline" before the functoin return type

//# Example
inline int sum(int x,int y){ return (x+y); }
//*The compiler may not perform inlining in such circumstances as: 
/// 1-If a function contains a loop. (for, while and do-while) 
/// 2-If a function contains static variables. 
/// 3-If a function is recursive. 
/// 4-If a function return type is other than void, and the return statement doesn’t exist in a function body. 
/// 5-If a function contains a switch or goto statement. 

//! lambda

int main(){
    std::cout << "the inline sum function result: " << sum(2,5) << '\n';

    return 0;
}