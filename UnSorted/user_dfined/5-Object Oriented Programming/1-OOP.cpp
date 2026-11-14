#include <iostream>

//! OOP(Opject Oriented Programming)
//? is classs and opjects
//? class is bule print for the opject
//? opject is a collection of sttributes and methods(functions)

/// to start first you need to create a class

//& how to create a class
//| class named_it{
//|     the_class_program
//| };

//# Example
class Person{

    //& how to start
    /// fisrt write public

    //# Example
    public:

        /// second write the attributes

        //# Example
        std::string name;
        char gender;
        int age;
        bool alive = true;
        //* you can set a defult value

        /// last write the methods(functions)

        //# Example
        void eat(){
            std::cout << name <<" is eating\n";
        }
        void drink(){
            std::cout << name <<" is drinking\n";
        }
        void sleep(){
            std::cout << name <<" is slepping\n";
        }

};

//* you can declaration a class like functions

//# Example
class Per;

class Per{
    public:
        int d;
};

int main(){

    //& how to create an opject
    //| class_name opject_name()

    //# Example
    Person person1;
    Person person2;
    
    //& how to set the attributes
    //| opject_name.attributes_name = value;

    //# Example
    person1.name = "someone";
    person1.age = 19;
    person1.gender = 'M';

    person2.name = "one";
    person2.age = 34;
    person2.gender = 'F';
    person2.alive = false;

    std::cout << person1.name << '\n';
    std::cout << person1.age << '\n';
    std::cout << person1.gender << '\n';
    std::cout << person1.alive << '\n';

    std::cout << person2.name << '\n';
    std::cout << person2.age << '\n';
    std::cout << person2.gender << '\n';
    std::cout << person2.alive << '\n';

    //& how to use the methods
    //| opject_name.method();

    //# Example
    person1.eat();
    person1.drink();
    person1.sleep();

    person2.eat();
    person2.drink();
    person2.sleep();
}