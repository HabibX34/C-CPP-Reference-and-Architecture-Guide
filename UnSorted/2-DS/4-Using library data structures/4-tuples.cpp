#include <iostream>
#include <tuple>

int main(){
    std::tuple<int, std::string> person(234, "someoneOLD");

    //& print
    std::cout << "name: " << std::get<1>(person) << std::endl;
    std::cout << "age: " << std::get<0>(person) << std::endl;

    //& change elemnet
    std::get<0>(person) = 74;
    std::cout << "age: " << std::get<0>(person) << std::endl;

    std::tuple<int, char, bool> what;
    what = std::make_tuple(23,'F', true);

    std::cout << std::endl;
    std::cout << "1- " << std::get<0>(what) << std::endl;
    std::cout << "2- " << std::get<1>(what) << std::endl;
    std::cout << "3- " << std::get<2>(what) << std::endl;

    std::tuple<int, int> t1(2,5), t2(5,6);
    std::cout << std::endl;
    std::cout << "t1- " << std::get<0>(t1) << std::endl;
    std::cout << "t2- " << std::get<0>(t2) << std::endl;
    std::cout << std::endl;
    std::cout << "t1- " << std::get<1>(t1) << std::endl;
    std::cout << "t2- " << std::get<1>(t2) << std::endl;

    t1.swap(t2);
    std::cout << std::endl;
    std::cout << "t1- " << std::get<0>(t1) << std::endl;
    std::cout << "t2- " << std::get<0>(t2) << std::endl;
    std::cout << std::endl;
    std::cout << "t1- " << std::get<1>(t1) << std::endl;
    std::cout << "t2- " << std::get<1>(t2) << std::endl;


    int x,y;
    std::tie(x,y) = t1;

    std::cout << std::endl;
    std::cout << "x- " << x << std::endl;
    std::cout << "y- " << y << std::endl;


    auto t3 = std::tuple_cat(t1,t2);
    std::cout << std::endl;
    std::cout << "1- " << std::get<0>(t3) << std::endl;
    std::cout << "2- " << std::get<1>(t3) << std::endl;
    std::cout << "3- " << std::get<2>(t3) << std::endl;
    std::cout << "4- " << std::get<3>(t3) << std::endl;
    
}