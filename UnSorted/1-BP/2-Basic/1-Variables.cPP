#include <iostream>

int main(){

    //! Variables
    
    //? variables are used to name values

    //& You can't name a variable like a function's name

    //& How to write a variable and set the value
    /*
    / 1- Set the type of the data
    / 2- Set the name of the variable(A-Z, a-z, 0-9, _ (it can`t start with numbers))
    / 3- Write =
    / 4- Write the value
    */
   
    //# example
    std::string name = "person";
    bool student = true;
    //& print the variables
    std::cout << name << '\n';
    std::cout << student << '\n';
    std::cout << "\n";

    //& Write a variable and set the value later
    //? Follow steps 1-2, after that add a semicolon (;)
    //# example
    int age;

    //& How to set the value
    /*
    / 1- Write the name of the variable
    / 2- =
    / 3- Write the value
    / But don't forget the ; 
    */
    //# example
    age = 17;
    std::cout  << age << '\n';


    //! Const

    //? If you want to set a variable that no one can edit, use const.

    //& How to write a constant
    /*
    / 1- Write const
    / 2- Follow the same steps as for regular variables
    */

    //# example
    const float PI_t = 3.14;

    //* Note: Most of the programmers use uppercase for constant varibales

    //! Auto variable
    //? set the data type by itself

    //& how to write
    /// change the data type with auto
    //| auto variable_name = value;
    auto a = 10;
    auto b = "HI";
    auto c = true;
    std::cout 
    << '\n'
    << a
    << '\n'
    << b
    << '\n'
    << c
    << std::endl;


    //! Declaring  multiple variables
    //| data_type variable1_name, variable2_name, variable"n"_name, ...;

    //# Example
    int num1, num2, num3, num4;
    num1 = 1;
    num2 = 2;
    num3 = 3;
    num4 = 4;
    std::cout 
    << "\n\n"
    << num1
    << ' '
    << num2
    << ' '
    << num3
    << ' '
    << num4
    << ' '
    << std::endl;

    //# Example to set the value after
    char c1='A',c2='B',c3='C';
    std::cout 
    << '\n'
    << c1
    << ' '
    << c2
    << ' '
    << c3
    << std::endl;
    return 0;
}