#include <iostream>


int main(){
    //! if conditonal

    //& if

    //? use if conditonal to run a code if the condition is true

    //& how to write if
    /*
    / write if 
    / after that write (write the condition)
    / after that write the code you want to write in {}
    | if (condition: you can use the combining&Logical_operators){
    |    code: write the code you want to atvite if the condition is true
    | }
    */

    //# Example
    int age = 18;
    if (age >= 18){
        std::cout << "wellcom";
    }
    std::cout << "\n\n\n";


    //& if, else
    
    //? use else when you want to run some thing, it the if is false

    //& how to write if, else
    /*
    | if(condition){
    |     code
    | }
    | else{
    |     code: here write the code it will run if the if is false
    | }
    */

    //# Exmaple
    age = 15;
    if(age >= 18)
    {
        std::cout << "wellcom";
    }
    else{
        std::cout << "you are not old enough";
    }


    //& if, else if, else

    //? use else if, if you have more then 1 condition
    
    //& how to write if, if else, else
    /*
    | if (condition1){
    |     code
    | } 
    | else if(condition2){
    |     code
    | }else{
    |     code
    | }
    */

    //# Example
    age = 66;
    if (age>=18){
        std::cout << "wellcom";
    } 
    else if(age>60){
        std::cout << "you are so old to enter this program";
    }else{
        std::cout << "you are not old enough";
    }


    // ternary operator
    
    //? is like if/else statement but in one line
    
    //| condition ? if it true : if it false;
    
    //# Exmaples
    int number = 10;
    number % 2 == 0 ? std::cout << "EVEN" : std::cout << "ODD";
    std::cout << "\n";

    int age = 18;
    std::cout << (age >= 18 ? "wellcom" : "you are not old enough");



    //! switch

    //? use switch if you have a lot of 'else if' 
    //* it just work with numbers
    
    //& how to write switch
    /*
    | switch(variable){
    |     case the first value that(equle the variable):
    |         code
    |     csae the sconed value:
    |         code
    |   default is like else:
    |         code
    | }
    */

    //# Example
    int num = 0;
    switch (num)
    {
    case 0:
        std::cout << "the number is Zero";
        break;
    case 1:
        std::cout << "the number is One";
        break;
    case 2:
        std::cout << "the number is Two";
        break;
    case 3:
        std::cout << "the number is Three";
        break;
    case 4:
        std::cout << "the number is Four";
        break;
    case 5:
        std::cout << "the number is Five";
        break;
    case 6:
        std::cout << "the number is Six";
        break;
    case 7:
        std::cout << "the number is Seven";
        break;
    case 8:
        std::cout << "the number is Eight";
        break;
    case 9:
        std::cout << "the number is Nine";
        break;
    default:
        std::cout << "Error";
        break;
    }
}
