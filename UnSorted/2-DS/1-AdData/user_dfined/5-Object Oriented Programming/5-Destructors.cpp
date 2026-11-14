#include <iostream>

//! Destructors
//? it celled when the program finsh.
//? has the same name as their class + (~) symbol before the name.
//? it can be define just one time.
//? neither requires any argument nor returns any value.


//& how to create

//# Example
class H{
    public:

        H(){
            std::cout << "\nConstructor celled";
        }

        //| ~class_name(){}
        ~H(){
            std::cout << "\nDestructor celled";
        }
};

int main(){
    H h,h1,h2,h3; 
    std::cout << "\n----------------";
}