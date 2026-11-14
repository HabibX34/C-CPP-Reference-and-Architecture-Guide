#include <iostream>

//! Access Modifiers (Visibility)
//? there are 3 types (Public, Private, Protected)
//? if you don`t specify any access modifier it will be the default(Private)

//! 1-public
//? is available for everyone

//# Example
class Human{
public:
    std::string name;
    char gender;
    int age;
    bool alive = true;

    void eat(){
        std::cout << "this person eating\n";
    }
    void drink(){
        std::cout << "this person drinking\n";
    }
    void sleep(){
        std::cout << "this person slepping\n";
    }
};


//! 2-Private
//? is just available for methods inside the class and friends

//# Example
class Person{
private:
    std::string name;
    char gender;
    int age;
};


//! 3-protected
//? is available for methods indide the class and subs classs

//# Example
class Parent{
protected:
    int id;
};

class Son : public Parent{
public:
    void set(int i){
        id = i;
    }

    void print(){
        std::cout << id << '\n';
    }
};


int main(){
    //& public
    Human human1;
    human1.age = 18;

    std::cout << human1.age << "\n\n";


    //& Private
    Person person1;
    //| person1.age = 10;
    //* if you tried to set a value to age it will give you an error

    //& Protected
    Son son1;

    son1.set(524);
    son1.print();
    return 0;
}