#include <iostream>
using str_c = char*;


void printSTR(std::string n){
    std::cout << n << std::endl;
}

int main(){
    //! String style

    //& char style
    //# Example
    char s[] = "This is the first style";
    char d[] = {'T','h','i','s',' ','i','s',' ','t','h','e',' ','s','e','c','o','n','d',' ','s','t','y','l','e'};
    const char* f = "this is the third style";
    std::cout << s << '\n';
    std::cout << d << '\n';
    std::cout << f << '\n';

    //& string class style
    //# Example
    std::string st = "the first string style";
    std::string str("the second string style");
    std::cout << st << '\n';
    std::cout << str << '\n';
    std::string sl(3, 'f');
    std::cout << sl << '\n';
    std::string l(100, 'N');
    std::cout << l << '\n';\
    //* Note:  use '' for chars, "" for strings

    //! pass string to function
    
    //& create a function
    
    //# Example
    /// line 4

    //& passing 
    
    //# Example
    std::string name = "person";
    printSTR(name);

    //! string pointers

    //# Example
    std::string NI = "this string will be pointer soon!";
    std::string* pNI = &NI;
    std::cout << pNI << '\n';

    //* in C/C++ A!=a, B!=b, C!=c, ...

    /*
    string line = "GeeksForGeeks is a must try";
     
    // Vector of string to save tokens
    vector <string> tokens;
     
    // stringstream class check1
    stringstream check1(line);
     
    string intermediate;
     
    // Tokenizing w.r.t. space ' '
    while(getline(check1, intermediate, ' '))
    {
        tokens.push_back(intermediate);
    }7
    */
    return 0;
}