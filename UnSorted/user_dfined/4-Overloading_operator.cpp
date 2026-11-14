#include <iostream>

//! operator Overloading 
//? it use to make a new operator using the operator (+ - / != == < > ....)


struct VectorM{
private:
    float X, Y;
public:
    VectorM() : X(0.0f), Y(0.0f) {}
    VectorM(float x, float y) : X(x), Y(y) {}

    //& create a operator Overloading
    //| type operatorTheOP(pramertars){codes}
    /// the parmertars is what will be writen after the operator

    VectorM operator+(VectorM New){
        return VectorM(this->X + New.X , this->Y + New.Y);
    }

    VectorM operator*(VectorM New){
        return VectorM(this->X * New.X , this->Y * New.Y);
    }

    friend std::ostream& operator<<(std::ostream& stream, VectorM& vec);
};

//& << operator
/// you can make a class print using << operator but first you need to define it 
/// to define you need to write
//| std::ostream& operator<<(std::ostream& stream, theclass&){
/// in the code write 
//| stream << 
/// write what you want to print it 
//| ;
/// at the last return
//| return stream;
//| }
std::ostream& operator<<(std::ostream& stream, VectorM& vec){
    stream << "[X: " << vec.X << ", Y: " << vec.Y << "]";
    return stream;
}

int main(){
    VectorM V1(3.4f, 2.6f);
    VectorM V2(3.2f, 4.3f);


    //& use the new oprator
    VectorM V3 = V1 + V2;
    std::cout << V3 << std::endl;
}