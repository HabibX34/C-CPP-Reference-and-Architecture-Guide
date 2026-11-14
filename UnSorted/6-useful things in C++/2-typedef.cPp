#include <iostream>
#include <bits/stdc++.h>
using std::cout , std::endl;

typedef int (*pFun)(int, int);

int fun(int a, int b){ return a * b; }

int main(){
    //! typedef
    //? use typedef to make new name for a data type or to create a new one
    
    //& how to write
    //| typedef data_type new_name;

    //# example
    typedef std::string str_t;
    typedef unsigned long long int ulli_t;
    /// in this example, I named std::string to str_t
    //* i use _t to say this is typedef to any person read the code

    //& how to use
    //| new_name name_for_variable = value;

    //# example
    str_t name = "preson";
    ulli_t age = 1168712124901;
    cout << name << endl;
    cout << age << endl;
    cout << endl;

    //& use it with array
    //| typedef data_type name[size];

    //# Example
    typedef int arr[10];
    arr nums{1,2,3,4,5,6,7,8,9,10};
    for(int num : nums){
        cout << num << ' ';
    }cout << "\n\n";

    //& make it 2D array
    //# Example
    arr arr2D[3];
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 10; j++){
            arr2D[i][j] = i * j + (i+j);
        }
    }

    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 10; j++){
            cout << arr2D[i][j] << ' ';
        }cout << endl;
    }cout << endl;

    //& with pointer
    //# Example
    typedef int* iptr;
    int num = 24;
    iptr pNum = &num;
    cout << *pNum << endl;

    //& with function pointers
    //# example
    /// start in line 5

    pFun new_fun = &fun;
    int x = (*new_fun)(10,50);
    cout << x << endl;
    //! using
    //? you can use 'using' keyword to do the same thing in typedef

    //& how to write
    //| using new_name = data_type;
    //# Example 
    using num_t = int;

    //& how to use
    //| new_name name_for_variable = value;

    //# Example
    num_t age1 = 10;
    cout << age1 << '\n';
    //* Note: 'using' is more popular then 'typedef'
    return 0;
}