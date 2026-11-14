#include <iostream>
using str_t = std::string;

int main(){

    //! memory addresses

    //? memory addresses is where the data locat

    //& how to create memory addresses
    /// to create write before the varibale name &

    //# Example
    str_t name = "person";
    std::cout << &name << "\n";

    int age = 125;
    std::cout << &age << "\n\n";

    //! pointers

    //? it use to storg memory addresses

    //& how to create pointers
    /// to create write before the varibale name * when you make it

    //# Example
    str_t *pName = &name;
    int *pAge = &age;
    //* when you named a pointer write befoer thr name p to say this is a pointer

    std::cout << pName << "\n";
    std::cout << pAge << "\n\n";

    //& how to knew the value 
    /// to see the value is stored in this memery addres write before the name *

    //# Example
    std::cout << *pName << "\n";
    std::cout << *pAge << "\n";

    
    //! nullptr(null pointer)

    //? null pointer is when the pointer don`t has a value

    //# Example
    int *pointer = nullptr; //* or you can write just NULL
    std::cout << pointer;
    //* it use to chack if the pointer has a value or not

    
    //! dynamic memory
    //? use it to allocation a memory addres at runtime in the heap
    //? it useful with user input
    
    //# Example value
    int *pNum = new int; //* Allocates memory for a integer
    *pNum = 204; //* Assigns a value to the dynamically allocated integer
    delete pNum; //* Deallocates the memory when done using it

    //# Example for array
    //* the array is in data structures

    int size;
    int *pArray;

    std::cout << "\nEnter how many numbers in the array: ";
    std::cin >> size;

    pArray = new int[size];

    std::cout << '\n';
    for(int i=0;i<size;i++){
        std::cout << "Enter #" << i+1 << " element: ";
        std::cin >> pArray[i];
    }

    std::cout << '\n';
    for(int i=0;i<size;i++){
        std::cout << pArray[i] << ' ';
    }

    delete[] pArray;
    return 0;
}