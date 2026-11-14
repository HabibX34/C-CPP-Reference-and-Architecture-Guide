#include <iostream>

//! Constructors 
//? It is used to initialize the data members of new objects generally
//? there is three ways to create Constructors
//? 1- Default Constructor
//? 2- Parameterized Constructor
//? 3- Copy Constructor (just WTF)

//& Default Constructor
/// first create the class

//# Example
class Person{
    public:
        std::string name;
        int age;

        /// now create the constructor
        /// the constructor is like the functions
        //| class_name(){
        //|        
        //| }

        Person(){
            std::cout << "Enter youe name: ";
            std::cin >> name;
            age = 24;
        }

        void display(){
            std::cout
            << "\nYour name is: "
            << name
            << "\nYour age is: "
            << age
            << std::endl;
        }
};


//& Parameterized Constructor

//# Example
class Human{
    public:
        std::string name;
        char gender;
        int age;

        //| class_name(parameters){
        //|      
        //| }

        //# Example
        Human(std::string name,char gender,int age){
            this->name = name;
            this->gender = gender;
            this->age = age;
        }
};

//& Copy Constructor
//?  is a member function that initializes an object using another object of the same class

//# Example
class Someone{
    public:
        std::string name;
        int age;

        //| class_name(const class_name ){
        //|      
        //| }

		Someone(std::string Newname,int Newage){
			name = Newname;
			age = Newage;
		}

		//# Example
        Someone(const Someone &S){
            name = S.name;
            age = S.age;
        }

        void display(){
            std::cout
            << "\nYour name is: "
            << name
            << "\nYour age is: "
            << age
            << std::endl;
        }
};

int main(){
    //& use the constructor
    //| class_name opject_name(values)

    //# Example
    Person person1;
    Human human1("person", 'M', 20);
    Someone someone1("someone", 19);
    Someone someone2(someone1);

    //& print
    person1.display();

    std::cout << '\n' <<human1.name << '\n';
    std::cout << human1.gender << '\n';
    std::cout << human1.age << '\n';

    someone1.display();
    someone2.display();
    return 0;
}