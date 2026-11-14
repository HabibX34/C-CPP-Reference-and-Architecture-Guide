#include <iostream>

//! const in member functions
//? it is used to make the function unable to modify member var
//? and this function can cell in const opjct

class Project{
private:
    int x,y;

public:
    void setX(int x){
        this->x = x;
        return;
    }

    int getX() const { /// when we add const after the function define we make is just for read member var
        return x;
    }
};

int main(){
    Project P1;
    P1.setX(35);

    std::cout << P1.getX() << std::endl;

    const Project P2 = P1;
    std::cout << P2.getX() << std::endl;
    // P2.setX()
    //* this code will give you an error
    
    //! const with pointers

    //& before the pointer
    /// you can change the value in the pointer but you can`t change waht point to

    //| const type* name;
    /// or
    //| type const* name;

    const int* number = new int;
    int num = 235;
    number = &num;

    //| *number += 36;
    //* this code will give you an error
    
    delete number;
    //& const after the pointer
    /// is the opposite

    //| type* const name;

    int* const N = &num;
    
    *N += 52;

    //| N = nullptr;
    //* this code will give you an error
}