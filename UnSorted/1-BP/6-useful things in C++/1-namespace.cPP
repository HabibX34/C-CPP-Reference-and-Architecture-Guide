#include <iostream>

namespace first{
    std::string name1 = "person1";
}

int main(){
    //! namespace

    //? use namespace to name two variable and have the same name 

    //! go to line 3 to see how to set namespace

    //# example of how to get namespace
    std::string name1 = "preson2";
    std::cout << name1 << '\n';
    std::cout << first::name1 << '\n';

    //& you can do it in other way
    // ? using namespace
    /*
    / using namesapce this code allows you to shorten the code
    / when you write using namespace you can add after that
    / the name of the namespace you want to use
    */
    //# example
    using namespace std;
    
    /*
    ? here when i write std i use all the deffrint stds on std but if you wnat a specific element write 
    ? using "the name of the namespace you want to use"
    */
    //# example
    using std::cout; /// here i choosed std::cout

    //# example
    using namespace first;
    cout << name1;
}