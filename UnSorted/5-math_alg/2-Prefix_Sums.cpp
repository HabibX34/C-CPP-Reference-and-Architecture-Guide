#include<iostream>
#define Main int main()

Main{
    int arr[] = {1,2,3,4,5,6,7,8,9,10};
    int PrefixSum[10] = {arr[0]};

    for(int i = 1; i < 10; i++){
        PrefixSum[i] = PrefixSum[i-1] + arr[i];
    }

    for(int i = 0; i < 10; i++){
        std::cout << PrefixSum[i] << ' ';
    }

}