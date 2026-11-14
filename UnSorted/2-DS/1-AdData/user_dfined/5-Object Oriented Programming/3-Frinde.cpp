#include <iostream>

class Data;
class DE{
    public:
        void ED(Data& D);
};

//! Friend classes 
//? can access private and protected membera of other classes

//& how to create firend
/// write in the class
//| friend class class_name;

//! Friend functions
//? is like friend classes
//? 1- Global function
//? 2- class function

//& how to create firend global function
//| friend type function_name(arguments);

//& how to create firend class function
//| friend type class_name::function_name(arguments);

//# Example
class Data{
    private:
        int private_variable;
    
    protected:
        int protected_varibale;

    public:
        Data(){
            private_variable = 1001;
            protected_varibale = 1010;
        }

    friend class Print;
    friend void pr(Data& D);
    friend void DE::ED(Data& D);
};


class Print{
    public:
        void print(Data& d){
            std::cout << "the private = "
            << d.private_variable
            << '\n'
            << "the protected = "
            << d.protected_varibale 
            << "\n\n";
        }
};

void pr(Data& D){
    std::cout << "the private = "
    << D.private_variable
    << '\n'
    << "the protected = "
    << D.protected_varibale 
    << "\n\n";
}

void DE::ED(Data& D){
    std::cout << "the private = "
    << D.private_variable
    << '\n'
    << "the protected = "
    << D.protected_varibale 
    << "\n\n";
}

int main(){
    //& use the friend

    //# Example
    Data D;
    Print P;
    DE E;
    std::cout << "friend class:\n";
    P.print(D);
    std::cout << "friend Global function:\n";
    pr(D);
    std::cout << "friend class function:\n";
    E.ED(D);
    return 0;
}