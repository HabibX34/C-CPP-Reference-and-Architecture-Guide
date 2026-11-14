#include <iostream>

//! Constructor Initializer List
//? use to initialize member var in a List

class Project{

private:
    int m_a,m_b,m_c,m_d;
    std::string m_name;
    bool m_AnyThing;

public:
    //& use the Constructor initialize List
    //| class_name()
    //| : var_mem(value), var2_mem(value) {}

    Project() :
    m_a(0),m_b(0),m_c(0),m_d(0),
    m_name("unknew"),
    m_AnyThing(false)
    {
        std::cout << "Constructor cell!" << std::endl;
    }

    Project(int a, int b, int c, int d,
            std::string name,
            bool AnyThing) :
    m_a(a),m_b(b),m_c(c),m_d(d),
    m_name(name),
    m_AnyThing(AnyThing)
    {
        std::cout << "Constructor cell!" << std::endl;
    }

    void getData() const {
        std::cout << "A: " << m_a
        << "\nB: " << m_b
        << "\nC: " << m_c
        << "\nD: " << m_d
        << "\nName: " << m_name
        << "\nAnyThing: " << m_AnyThing
        << std::endl;
    }
};

int main(){
    Project P1;
    P1.getData();

    Project P2(1,2,3,4,"Person",true);
    P2.getData();

    return 0;
}