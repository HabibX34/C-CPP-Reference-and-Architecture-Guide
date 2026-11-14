#include <iostream>


int main(){

    //! for loops

    //? for loop is loop with a range

    //& how to write for loop
    /*
    | for(make a variable ; condition ; the change for the variable){
    |     code
    | }
    */

    //# Example
    for(int i = 0; i<10; i++){
        std::cout << i;
    }
    /*
    / in this for the program go like
    / 1- see if i is smallest then 10
    / 2- if true print i
    / 3- i+1
    / 4- check the if i is smallesr then 10 if false the program is end
    */

    std::cout << "\n\n\n\n\n\n\n";

    //! continue and break

    //? Break = finish the loop

    //# Example
    for(int i=0; i<=20; i++){
        if (i==8)
        {
            break;
        }
        std::cout << i << '\n';
    }
    //* In this loop when i = 8 it will break(finish) the loop (stop the loop)

    std::cout << "\n\n\n\n\n\n\n";

    //? continue =  skip this code 

    //# Example
    for(int i=0; i<=20; i++){
        if(i==8){
            continue;
        }
        std::cout << i << '\n';
    }
    //* In this loop when i == 8 it will continue(skip) the loop (skip i==8 and continue in this next element)
    return 0;
}