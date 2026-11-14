#include <iostream>

//! value vs refernce

//& to pass with refernce 
/// there is two ways to do it

void squre1(int num);
/// 1-pass by refernce argument
//? to pass write * after data type
//| rerurn_type fun_name(data_type* per_name);

//# Example
void squre2(int& num);

/// 2-pass by pointer argument 
//? to pass write * after data type
//| rerurn_type fun_name(data_type* per_name);

//# Example
void squre3(int* num);

int main(){
    int num = 8;
    std::cout << "num memory addres in main: " << &num << '\n';
    std::cout << num << '\n';
    squre1(num);
    std::cout << num << '\n';
    squre2(num);
    std::cout << num << '\n';
    squre3(&num);
    std::cout << num << '\n';
    //* the deffrint bitween pass by value and refernce
    //* is value is just change the value in the function
    //* but in refernce change the variable 
    return 0;
}

void squre1(int num){
    std::cout << "num memory addres in squre1: " << &num << '\n';
    num*=num;
}
void squre2(int &num){
    std::cout << "num memory addres in squre2: " << &num << '\n';
    num*=num;
}
void squre3(int *num){
    std::cout << "num memory addres in squre3: " << &num << '\n';
    (*num)*=(*num);
}