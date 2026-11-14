#include <iostream>

//! overloaded function
//? is a multiple functions that have the same name and you can use it all

//# Example
int sum();
int sum(int a);
int sum(int a, int b);
int sum(int a, int b, int c);
int sum(int a, int b, int c, int d);
int sum(int a, int b, int c, int d, int e);

int main(){
    std::cout << sum() << "\n\n";
    std::cout << sum(2) << "\n\n";
    std::cout << sum(2,3) << "\n\n";
    std::cout << sum(2,3,5) << "\n\n";
    std::cout << sum(2,3,5,6) << "\n\n";
    std::cout << sum(2,3,5,6,7) << "\n\n";
}

int sum(){
    return 0;
}

int sum(int a){
    return a;
}

int sum(int a, int b){
    return a + b;
}

int sum(int a, int b, int c){
    return a + b + c;
}

int sum(int a, int b, int c, int d){
    return a + b + c + d;
}

int sum(int a, int b, int c, int d, int e){
    return a + b + c + d + e;
}