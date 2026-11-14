#include <iostream>

int main(){
    int number = 24;
    for(int i = 1; i <= number; i++){
        if(number % i == 0){
            std::cout << i << " * " << (number/i) << " = " << number << std::endl;
        }
    }
}