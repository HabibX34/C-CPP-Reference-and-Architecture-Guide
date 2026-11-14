#include <iostream>
#include <tuple>

int main(){
    //! tuple
    //? is a list can store multiple data type
    
    //& create a tuple
    //| std::tuple<data types> name = {data in order to types};

    std::tuple<std::string, int, double, bool> person = {"person", 25, 170.34, true}; 

    //& edit tuple
    //| std::get<index>(tuplename);

    std::cout << std::get<0>(person) << std::endl;
    std::get<0>(person) = "someone";
    std::cout << std::get<0>(person) << std::endl;


    //! pair
    //? is like tuple but take just two
    std::pair<std::string, int> PA = {"person", 24};

     
    //* you can use typedef to make the use of a tuple easy

    typedef std::tuple<std::string, int, double, bool> tupleSidb;

    tupleSidb someon = {"name", 26, 156.6, false};

    std::cout << std::get<0>(someon) << std::endl;
    std::get<0>(someon) = "who";
    std::cout << std::get<0>(someon) << std::endl;
}