#include <iostream>

//! virtual function
//? allow a function in a base class to be overridden in a derived class, providing dynamic dispatch at runtime

class P{
public:
    virtual std::string getclassname() = 0; //& Declares a pure virtual function getclassname()
                                            /// in the abstract class P.
};

class Entity : public P
{
public:
    virtual std::string getName(){ return "Entity" ;} /// Defines a virtual function getName() in the Entity class.
    std::string getclassname() override { return "Entity";} /// Overrides the getclassname() function from the abstract class P.
};

class Player : public Entity
{
public:
    std::string Name;

    Player(std::string name) {
        Name = name;
    }

    std::string getName() override { return Name;} /// Overrides the getName() function from the Entity class.
    std::string getclassname() override { return Name;} /// Overrides the getclassname() function from the Entity class.
};

void Print(Entity* E){
    std::cout << E->getName() << std::endl; /// Function to print the name of the entity.
}

void printClass(P* obj){
    std::cout << obj->getclassname() << std::endl; /// Function to print the class name using the getclassname() function.
}

int main(){
    Entity* E1 = new Entity; //& Creates an instance of Entity class.
    Print(E1); /// Calls the Print() function with Entity object.
    printClass(E1); /// Calls the printClass() function with Entity object.

    Player* P1 = new Player("Person"); //& Creates an instance of Player class with a name "Person".
    Print(P1); /// Calls the Print() function with Player object.
    printClass(P1); /// Calls the printClass() function with Player object.
}
