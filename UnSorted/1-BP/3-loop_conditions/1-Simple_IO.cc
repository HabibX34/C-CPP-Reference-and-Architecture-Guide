#include <iostream>

//! what is IO
/*
/ IO 
/ I = Uesr Input
/ O = program Output
*/

int main(){
    //* in here we will ues <iostream> library to use IO

    //! output
    /*
    / for output use cout
    / you can write what you want to out after <<
    / if you want to set a new value in the seem output use another <<
    / but you need to look in space because after << it don`t add space
    / and the seem thing for len but for len you can use:-
    / std::endl after new <<
    / or '\n' after new <<
    */

    //# Example
    std::cout << "Hello World" << std::endl << '\n';
    //* use the write to choose how many chars you want to print
    // char
    //| cout.write(variable, how_many_chars)

    //* use the precision to make the cout get closer to the number you choose
    // int
    //| cout.precision(how closer)

    double pi = 3.14524352;
    std::cout.precision(5);
    std::cout << '\n' << pi << '\n';
    std::cout.precision(8);
    std::cout << '\n' << pi << '\n';

    //! input
    /*
    / for input use cout and cin
    / because when you use cout,
    / for out the value you want to make the user enter the user will knew what to do,
    / for cin first you need to name a variable to set it like the user input
    / but for cin use >> not <<
    / after you write >> set the variable
    */

    //# Example
    std::string name;

    std::cout << "enter your name ";
    std::cin >> name;
    
    std::cout << '\n' << "your name is: " << name;
    

    //! getline
    
    /// use getline if you want to input data with space
    
    std::string full_name;
    std::cout << '\n' << "Enter your full name: ";
    std::getline(std::cin, full_name);
    
    //* an other way to wite it 
    //| cin.getline(variable, how_many_chars)
    //| cin.get(variable, how_many_chars)
    //| cin.read(variable, how_many_chars)

    std::cout << '\n' << full_name;
}

