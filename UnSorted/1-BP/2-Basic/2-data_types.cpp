#include <iostream>


int main(){

    //! numbers

    //& integer(int) 

    /// is a number form 'Z in math'
    
    //# Example
    int age = 15;
    std::cout << age << '\n'; //int

    //& double(double) and float(float)  
    /* 
    / is like 'I, Q in math' 
    ? 24.3532
    ? 34.43
    ? 41.4
    / float is like double but the difference is 
    / float holds floating values up to 7 digits
    / but double up to 15 digits
    */

    //# Example
    double km_for_h = 10.01;
    float m_for_s = 27.778;
    std::cout << km_for_h << '\n'; //double
    std::cout << m_for_s << '\n'; //float


    //! text

    //& single character(char)
    /*
    / single character
    / hold on value like
    / A
    / B
    / s
    / a
    */

    //# Example
    char cla = 'A';
    std::cout << cla << '\n'; //cahr

    //& string(std::string [you need to include <iostream>]) 
    
    /// if you what to set variable to word use string
    
    //# Example
    std::string name1 = "preson";
    std::cout << name1 << '\n'; //std::string

    /*
    * Note: there are diffrnt between '' ""
    ? '' for single character
    ? "" for words
    */


    //! boolen(bool)

    /*
    / boolen is hold true or false
    ? true = 1
    ? false = 0
    */

    bool student = true;
    bool tetcher = false;
    std::cout << student << '\n'; // bool
    std::cout << tetcher << '\n'; // bool
    return 0;
}

