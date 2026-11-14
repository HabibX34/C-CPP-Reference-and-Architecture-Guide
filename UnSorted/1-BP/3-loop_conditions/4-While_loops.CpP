#include <iostream>



int main(){
    
    int num = 0;

    //! while loops

    //? while loops are like if but the deffrint between them is 
    //? the while will run until the condition is false 

    //& how to write a while
    /*
    | while(condition: like the if ){
    |     the code(the code will run until the condition is false)
    | }
    */

    //# Example
    while(num<10){
        std::cout << num << '\n';
        num++;
    }
    std::cout << num;

    //& do while loops

    //? use do while to run code and after that cheack the condition and if it true it will run again
    

    //& how to write do while loop
    /* 
    | do{
    |    code
    | }while(condition);
    */

    int age;

    do{
        std::cout << '\n' << "enter your age: ";
        std::cin >> age;
    }while(age<1);

    //& while don`t stop
    /*
    / if you write true in the condition
    / it will run until your pc explodes
    */

    /*
    | while(true){
    |     the code
    | }
    */

    //# Example
    while (true)
    {
        std::cout << "the while is running" << '\n';
    }
    
}

