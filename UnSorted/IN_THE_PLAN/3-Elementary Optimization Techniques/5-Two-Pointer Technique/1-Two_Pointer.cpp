#include <iostream>
#include <vector>

//! Two Pointer Algorithms
//* this algorithms work on sorted array
//? it use to found sum of the number in array in time O(n)

bool TwoPointerSum(std::vector<int> Arr, long long Sum){
    int size = Arr.size();
    int i = 0;
    int j = size-1;

    while(i < size && j > 0 && i < j){
        int re = Arr[i] + Arr[j];

        if(re == Sum){
            return 1;
        }
        else if(re > Sum){
            j--;
        }
        else{
            i++;
        }
    }
    return 0;
}

void findSum(std::vector<int> Arr, long long Sum) {
    bool B = TwoPointerSum(Arr, Sum);
    if (B) {
        std::cout << "True" << std::endl;
    }
    else {
        std::cout << "False" << std::endl;
    }
    return;
}

int main() {
    std::vector<int> arr = { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };
    int Sum = 125;
    findSum(arr, Sum);
}