#include <iostream>
using str_t = std::string;
//! parameters
//? Mean passing data to functions

/// to pass the data you need to write a function
/// next write the parameters you want to pass to function in the ()
/*
| function_type function_name(parameter_type parameter_name "if you want to add other parameter write , and repeat what you do"){
|         
| }
*/

//# Exmaple
void n(str_t name, int age);

void n(str_t name, int age){
    std::cout << "hi " << name << " your age in 2050 is: " << (age+(2050-2023)) << " years old\n";
}

int main(){
    //& cell the function
    /// after you write the name of the function write the value you want to send or the varibale
    str_t my_name = "person";
    int my_age = 17;
    n(my_name,my_age);
    str_t your_name = "someone";
    int your_age = 18;
    n(your_name, your_age);
}