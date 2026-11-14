#include <bits/stdc++.h>
using namespace std;

template <typename T, typename D>
int BinarySearch(T arr[], D V, int size){
    int low = 0;
    int high = size - 1;
    
    while(low <= high){
        int middle = low + (high - low) / 2;
        auto value = arr[middle];

        if(V < value){}
    };
};

int main(){
    int size = 1000;
    int arr[size];
    int value = 4;
    for(int i = 0; i < size; i++){
        arr[i] = i;
    }
    string f = "fsf";
    for(char s : f){
        cout << s;
    }
    cout << f.size();
    
}