#include <iostream>

//! A-Structures 
//? it is a groups of variables under one name
//| struct name{member_varibales);
//* you can write the struct in the main if you want

//# Example
struct student{
    std::string name;
    int age = 16; //& Direct Initialization
    char Class;
} s1, s2; //* here i declared an opject

//! A-using typedef
//| typedef struct name{member_varibales} new name;

//# Example
typedef struct someone{
    std::string name;
    int age;
    
} some;

//! A-Self Referential structures
//| struct struct_name{member_variables; struct_name* name};

//# Example
struct node{
    std::string name;
    int age;
    node* link; //* to use it see pointer struct
};

//! A-member functions in structures and Constructor
//| struct name{member_varibales, member_function);

//# Example
struct mod{
    //& member variables
 
    //# Example
    int age;
    std::string name;

    //& Constructor
    //? use to declare the member variables after you write the struct
    //| struct_name(parameters){code}
    
    //# Example
    mod(int a, std::string b){  age=a; name=b; }

    //& member functions
    //| function_type name(parameters){code}

    //# Example
    void print_members(){
        std::cout 
        << "\nyour name is: " 
        << name 
        << ", your age is " 
        << age
        << " years old\n";
        }
};

//! A-Bit Fields
//? it use to specifying the size of member variables
//| data_type member_name : szie;

//# Example
struct bit_fields{
    unsigned int a : 100;
    unsigned int b : 5;
    unsigned int c : 20;
};

struct Nonbit_fields{
    unsigned int a;
    unsigned int b;
    unsigned int c;
};
//* We can not create pointers that point to bit fields
//* because they might not start at a byte boundary

void print_student(student &s);
int main(){
    //! B-Structures
    //& how to set a value
    /// first create the big variable
    //| struct_name name;

    //# Example
    student student1;
    student student2;

    //* in c it is necessary to write 'struct' before the declare
    //* but in c++ ins`t necessary to write. but if you write it, the code will be easy to read
    //| struct struct_name name;

    //# Example
    struct student S1H;

    /// second write the variable
    /// last . the variable
    //| name.variable = value;

    //# Example
    student1.name = "person";
    student1.Class = 'B';

    student2 = {"person", 17, 'A'};

    std::cout << "Student #1\n";
    std::cout << student1.name << '\n';
    std::cout << student1.age << '\n';
    std::cout << student1.Class << '\n';

    std::cout << "\nStudent #2\n";
    std::cout << student2.name << '\n';
    std::cout << student2.age << '\n';
    std::cout << student2.Class << '\n';
    //* this is a lot to write lets create a function
    student student3;
    student3.name = "the one";
    student3.age = 17;
    student3.Class = 'C';
    print_student(student1);
    print_student(student2);
    print_student(student3);

    //! declare after the struct
    s1.name = "person"; //* this is what i declared it after the struct
    std::cout << s1.name << std::endl;

    some newsome;
    newsome.name = "someone";
    newsome.age = 145;
    std::cout << newsome.name << '\n';
    std::cout << newsome.age << '\n';


    //! B-Self Referential structures
    //! pointer to Structures
    
    //& make one
    //| struct_name *name_for_ptr = &struct_that_you_want;

    //# Example
    student s5;
    student *pS5 = &s5;

    //& print a member
    /// first set a value

    /// using the opject

    //# Example
    s5.name = "pee";

    /// using the pointer
    //| pointer_name -> member_name = value;

    //# Example
    pS5 -> age = 125;
    
    /// write the pointer name after that write -> the member name
    //| pointer_name -> member_name;

    //# Example
    std::cout << pS5 -> name << std::endl;

    //* Sizeof operator will generate (C++=1, C=0) for an empty structure.


    //! B-member functions in structures and Constructor

    //& create opject for the structure
    /// when you add a constructor in a structure you need to write (here you write the parameters) after the opject name
    //| struct_name name();

    //# Example
    mod m1(17, "person");
    
    //& use the functions
    //| opject_name.function_name();

    //# Example
    m1.print_members();

    //! B-Bit Fields
    //# Example
    bit_fields bf1;
    Nonbit_fields Nbf1;
    std::cout << "the size of bit_fields " << sizeof(bf1) << std::endl;
    std::cout << "the size of Non bit_fields " << sizeof(Nbf1) << std::endl;
    std::cout << std::endl;

    //! array of structure
    //# Example
    student arr_s[3] = {{"studen1", 15, 'A'},{"studen2", 16, 'B'},{"studen3", 17, 'C'}};
    for(int i = 0; i < 3; i++){
        print_student(arr_s[i]);

    }
    return 0;
}

void print_student(student &s){ 
    std::cout << "\nStudent: " << s.name << '\n';
    std::cout << "age: " << s.age << '\n';
    std::cout << "class: " << s.Class << '\n';
}