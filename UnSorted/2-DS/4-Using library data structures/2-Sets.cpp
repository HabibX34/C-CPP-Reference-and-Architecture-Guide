#include <iostream>
#include <set>

int main(){
    //! set 
    //? a set is unorder list with the same data type, That can`t have the same elemnet tow tiem

    //& create a set
    //| std::set<type> name = {elemnet};

    std::set<int> numbers = {1,2,3,4,5,1,2,3,4,6};

    //& insert a new elemnet
    //| set_name.insert(elemnet);

    numbers.insert(7);
    numbers.insert(7); //* when i insert a number that is existing in the set it will not added it
    numbers.insert(8);

    //& delete a elemnet
    //| set_name.erase(elemnet);

    numbers.erase(3);

    //& find a key in a set
    //? if the return of find is equle to set.end() means the value is not in the set else is in the set
    //| set_name.find(value)

    if(numbers.find(24) == numbers.end()){
        std::cout << "the value isn`t in the set" << std::endl;
    }
    else{
        std::cout << "the value is in the set" << std::endl;
    }

    //& print a set using for loop
    //| for (std::set<data_type>::iterator name = set_name.begin(); itr != set_name.end(); name++)
    // or
    //| for (auto itr = set_name.begin(); name != set_name.end(); name++)
    // or 
    //| for(auto [key, value] : map_name) in C++17

    for(std::set<int>::iterator itr = numbers.begin(); itr != numbers.end(); itr++){
        // itr == a pointer to the value in the set
        std::cout << *itr << std::endl;
    }


    //& small program in how to use it to "get letters in string one time"

    std::string text = "MY name is someone that is old then you`re mom";

    std::set<char> C;
    for (int i = 0; i < text.size(); i++) {
        C.insert(text[i]);
    }

    // C++17
    std::cout << "\n\n" << std::endl;
    for (auto& value : C) {
        std::cout << value << std::endl;
    }
    return 0;
}