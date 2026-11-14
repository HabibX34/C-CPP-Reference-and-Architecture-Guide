#include <iostream>
#include <vector>
#include <array>
using namespace std;
using str_s = string;
using str_c = char[];

int main(){
    //! string array

    //& using pointers
    //| const char* name[how many words] = {}

    //# Example
    cout << "using pointers" << endl;
    int words = 5;
    const char* strnums1[words] = {"One","Two","Three","Four","Five"};
    for(int i = 0; i < words; i++){
        cout << strnums1[i] << endl;
    }cout << endl;

    //& using 2D array
    //| char name[how many words][how many chars] = {}

    //# Example
    cout << "using 2D array" << endl;
    int chars = 20;
    char strnums2[words][chars] = {"One","Two","Three","Four","Five"};
    for(int i = 0; i < words; i++){
        cout << strnums2[i] << endl;
    }cout << endl;

    //& using string class
    //| std::string name[words] = {}

    //# Example
    cout << "using string class" << endl;
    str_s strnums3[words] = {"One","Two","Three","Four","Five"};
    for(int i = 0; i < words; i++){
        cout << strnums3[i] << endl;
    }cout << endl;

    //& using vector class
    //| std::vector<std::string> name = {}
    //* include <vector>

    //# Example
    cout << "using vector class" << endl;
    vector<string> strnums4 = {"One","Two","Three","Four","Five"};
    for(int i = 0; i < strnums4.size(); i++){
        cout << strnums4[i] << endl;
    }cout << endl;

    //& using array class
    //| array<string, words> name = {}
    //* include <array>

    //# Example
    cout << "using array class" << endl;
    array<string, 5> strnums5 = {"One","Two","Three","Four","Five"};
    for(int i = 0; i < strnums5.size(); i++){
        cout << strnums5[i] << endl;
    }cout << endl;

}