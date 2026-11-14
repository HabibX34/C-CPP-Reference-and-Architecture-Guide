#include <bits/stdc++.h>

int main(){
    //& sort 
    //? use it to sort an array
    int arr[] = {23,623,623623,62,3,262,12,51,2365,1512,67,12,1,87,34,1,6,2,62};
    int n = sizeof(arr) / sizeof(arr[0]);
    std::sort(arr, arr+n);


    //& find
    std::vector<int> ar = {1,2,3,4,5,6,7,8,9};

    auto index = find(ar.begin(), ar.end(), 5);

    if(index != ar.end()){
        std::cout << "in Index: " << (index - ar.begin()) << std::endl;
    }

    //& binary search

    if(std::binary_search(ar.begin(), ar.end(), 10)){
        std::cout << 16 << " is present." << std::endl;
    } 
    else { 
        std::cout << 16 << " is not present" << std::endl;
    }

    //& swap
    std::cout << "in index 4: " << arr[4] << std::endl;
    std::cout << "in index 8: " << arr[8] << std::endl;
    std::swap(arr[4], arr[8]);
    std::cout << "in index 4: " << arr[4] << std::endl;
    std::cout << "in index 8: " << arr[8] << std::endl;


    //& max/min
    int a = 125;
    int b = 25;

    std::cout << "max is: " << std::max(a,b) << std::endl;
    std::cout << "min is: " << std::min(a,b) << std::endl;

    
    //& tolower/toupper

    std::string str = "HfsaKLFa";
    for (auto& a : str) { 
        a = tolower(a); 
    }
    std::cout << str << std::endl; 

    for (auto& a : str) { 
        a = toupper(a); 
    }
    std::cout << str << std::endl;


    //& lower_bound/upper_bound
    /// lower_bound return the itr for the first elemnet that is less then value

    std::vector<int> arrayV = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    int array[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    size_t size = sizeof(array) /sizeof(array[0]);

    //# on vectors
    auto lowerV = std::lower_bound(arrayV.begin(), arrayV.end(), 46);
    std::cout << "(vector) lower_bound for 46: " << (lowerV - arrayV.begin()) << std::endl;

    //# on array
    auto lower = std::lower_bound(array, array + size, 46);
    std::cout << "(array) lower_bound for 46: " << (lower - array) << std::endl;

    /// upper_bound return the itr for the first elemnet that is greater then value

    //# on vectors
    auto upperV = std::upper_bound(arrayV.begin(), arrayV.end(), 74);
    std::cout << "(vector) upper_bound for 74: " << (upperV - arrayV.begin()) << std::endl;
    
    //# on array
    auto upper = std::upper_bound(array, array + size, 74);
    std::cout << "(array) upper_bound for 74: " << (upper - array) << std::endl;
    //* the array most be sorted

    

    //& memset
    //? use to set one value on all array element
    //* just work with data types that is 1 byte

    bool A[10];
    memset(A, 1, sizeof(A));
    for(int i = 0; i < 10; i++){
        std::cout << A[i] << ' ';
    }std::cout << std::endl;

    //& gcd/lcm
    //? read the name


    /// gcd
    int number1 = 125;
    int number2 = 100;

    // std::cout << "the gcd for 125 and 100 = " << std::gcd(number1, number2) << std::endl;
    // std::cout << "the lcm for 125 and 100 = " << std::lcm(number1, number2) << std::endl;


    //& min&max_element
    //? use to find the min or thr max element in array

    std::vector<int> vecarr = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
    int realarr[] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};
    int sizere = sizeof(realarr)/sizeof(realarr[0]);

    /// min

    //# vector
    std::cout << "the min element is: " << (*std::min_element(vecarr.begin(), vecarr.end())) << std::endl;

    //# array
    std::cout << "the min element is: " << (*std::min_element(realarr, realarr+sizere)) << std::endl;


    /// max

    //# vector
    std::cout << "the min element is: " << (*std::max_element(vecarr.begin(), vecarr.end())) << std::endl;

    //# array
    std::cout << "the min element is: " << (*std::max_element(realarr, realarr+sizere)) << std::endl;


    //& reverse

    std::cout << std::endl;

    std::cout << "the vecarr before the reverse:-" << std::endl;
    for(int ele : vecarr){
        std::cout << ele << ' ';
    }std::cout << std::endl;

    std::reverse(vecarr.begin(), vecarr.end());

    std::cout << "the vecarr after the reverse:-" << std::endl;
    for(int ele : vecarr){
        std::cout << ele << ' ';
    }std::cout << std::endl;

    
    std::cout << "the realarr before the reverse:-" << std::endl;
    for(int ele : realarr){
        std::cout << ele << ' ';
    }std::cout << std::endl;

    std::reverse(realarr, realarr+sizere);

    std::cout << "the realarr after the reverse:-" << std::endl;
    for(int ele : realarr){
        std::cout << ele << ' ';
    }std::cout << std::endl;


    //& builtin_popcount
    //? use to count who many 1 in binary number

    /// __builtin_popcount
    //? is just for int
    std::cout << __builtin_popcount(16) << std::endl;


    /// __builtin_popcountll
    //? for long long 
    std::cout << __builtin_popcountll(3e16) << std::endl;


    //& builtin_clz
    //? this is the reveres of builtin_propcount it count the zero

    /// __builtin_clz
    //? is just for int
    std::cout << __builtin_clz(16) << std::endl;
    //* binary for 16: 0000 0000 0001 0110


    /// __builtin_clzll
    //? for long long 
    std::cout << __builtin_clzll(3e16) << std::endl;
}    