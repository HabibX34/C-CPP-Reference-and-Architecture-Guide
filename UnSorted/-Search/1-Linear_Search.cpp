#include <iostream>
using namespace std;

template <typename T>
int LinearSearch(T arr[], T value, int size){
    for(int i = 0; i < size; i++){
        if(arr[i] == value){
            return i;
        }
    }return -1;
}
// time : O(n)
// space : O(1)

int main(){
    int size = 5;
    string arr[size] = {"HI", "will", "Be", "now"};
    string value = "HI";
    int found = LinearSearch(arr, value, size);
    if(found == -1){
        cout << value << " is not at the array" << endl;
    }else{
        cout << value << " is at index " << found << endl;
    }
}
