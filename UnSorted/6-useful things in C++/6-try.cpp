#include <iostream>

double divide(double a, double b){
    if(b == 0){
        throw "ERROR, can`t divide by 0";
        //| the throw will end the Function
    }

    return a/b;
}

int defferentage(int momage, int sonage){
    if(sonage >= 12)
    {
        throw 0;
    }
    else if (sonage <= 0)
    {
        throw 1;
    }
    else if(momage <= 0)
    {
        throw 2;
    }
    else if(momage - sonage < 12)
    {
        throw 3;
    }

    return momage - sonage;
    
}


int main(){
    std::cout << std::endl;
    std::cout << "first divide try with (5,26):-" << std::endl;
    try{
        int div = divide(5,26);
        std::cout << div << std::endl;
    }
    catch(const char* error){
        std::cout << error << std::endl;
    }
    std::cout << std::endl;

    std::cout << "second divide try with (5,0):-" << std::endl;
    try{
        int div = divide(5,0);
        std::cout << div << std::endl;
    }
    catch(const char* error){
        std::cout << error << std::endl;
    }
    std::cout << std::endl;



    std::cout << std::endl;
    std::cout << "first defferentage try with (24,26):-" << std::endl;
    try{
        int deff = defferentage(24,26);
        std::cout << deff << std::endl;
    }
    catch(int error){
        std::cout << error << std::endl;
        //* you can use switch here for every error
    }
    std::cout << std::endl;

    std::cout << "second defferentage try with (44,24):-" << std::endl;
    try{
        int deff = defferentage(44,24);
        std::cout << deff << std::endl;
    }
    catch(int error){
        std::cout << error << std::endl;
    }
    std::cout << std::endl;
}