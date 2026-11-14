#include <iostream>

//! Mutable
//? it is used to make const member fun can modify member var

class Project{
private:
    int x;
    mutable int count = 0; /// now this var can modify by const member fun
public:
    void setX(int x){
        count++;
        this->x = x;
        return; 
    }

    int getX() const {
        count++;
        return x;
    }

    int getConut() const {
        count++;
        return count;
    }
};

int main()
{
    Project P1;
    P1.setX(154);
    std::cout << P1.getX() << std::endl;
    std::cout << P1.getConut() << std::endl;
    return 0;
}
