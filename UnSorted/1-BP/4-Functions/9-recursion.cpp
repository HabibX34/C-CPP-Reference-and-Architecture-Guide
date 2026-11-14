#include <iostream>

//! recursion
//? means a function cell it self 

//# Example using void
void HI_world(int number){
    if(number > 0){
        std::cout << "HI World\n";
        HI_world(number-1);
    }
}

//# Example using int
int factorial(int num){//* num!
    if(num>1){
        return num * factorial(num-1);
    }else{
        return 1;
    }
}

int main(){

    HI_world(10);
    std::cout << "\n\n" << factorial(10);
}