#include <iostream>
#include <map>

int main(){
    //! maps
    //? is a way to store element using a key
    //| key = element

    //& create map
    //| std::map<key_type, element_type> name;
    // or
    //| std::map<key_type, element_type> name = {{key1, element1}, {key2, element2}, ... };

    std::map<char, int> New_map = {
        {'F', 35}, 
        {'A', 332}
        };

    //& access
    //| name[key]

    std::cout << New_map['F'] << std::endl;

    //& change element or add
    //| name[key or new one] = element;

    New_map['C'] = 5;
    New_map['A'] = 52;
    
    //& insert Function
    //? use to add new pair

    New_map.insert(std::pair<char, int>('S', 52));

    //& erase Function
    //? use to delete pair

    New_map.erase('F');

    //& clear Function
    //? use to delete every thing in a map
    // New_map.clear();

    //& empty
    //? 1 for empty 0 for non
    std::cout << New_map.empty() << std::endl;

    //& size
    //? give you how many element in the map
    std::cout << New_map.size() << std::endl;

    //& print a map using for Loop
    //| for(std::map<key_type, element_type>::iterator name = map_name.begin(); name != map_name.end(); name++)
    // or
    //| for(auto name = map_name.begin(); name != map_name.end(); name++)
    // or 
    //| for(auto [key, value] : map_name) in C++17


    New_map['a'] = 2365;
    New_map['h'] = 522;
    New_map['l'] = 1032;
    std::cout << "\n\n" << std::endl;
    for(std::map<char, int>::iterator itr = New_map.begin(); itr != New_map.end(); itr++){
        std::cout << itr->first << ": " << itr->second << std::endl;
        /// first give the key
        /// second give the element
    }

    //& find a key in a map
    //? if the return of find is equle to map.end() means the key is not in the map else is in the map
    //| map_name.find(key)

    if(New_map.find('f') == New_map.end()){
        std::cout << "the key isn`t in the map" << std::endl;
    }
    else{
        std::cout << "the key is in the map" << std::endl;
    }

    //& small program in how to use it to "Counting letters in string"

    std::string text = "MY name is someone that is old then you`re mom";

    std::map<char, int> C;
    for (int i = 0; i < text.size(); i++) {
        C[text[i]]++;
    }

    // C++17
    std::cout << "\n\n" << std::endl;
    for (auto& [key, value] : C) {
        std::cout << key << ": " << value << std::endl;
    }

    return 0; 
}