#include <iostream>

//! storage classes
//? are used to describe the characteristics of a variable/function.
//? It determines the lifetime, visibility, default value, and storage location.

//& Auto storage class
/*
? is the default class of all the variables declared inside a block
/ Scope: Local
/ Default Value: Garbage Value
/ Memory Location: RAM
/ Lifetime: Till the end of its scope
*/

//# Example
void AutoStorageClass(){
    int a = 124;
    std::cout << "this is AutoStorageClass: " << a << std::endl;
}


//& Extern Storage Class
/*
? tells us that the variable is defined elsewhere and not within the same block where it is used.
? the value is assigned to it in a different block and this can be overwritten/changed in a different block as well.
/ Scope: Global
/ Default Value: Zero
/ Memory Location: RAM
/ Lifetime: Till the end of the program
*/

//# Example
int x;
void ExternStorageClass(){
    extern int x;
    std::cout << "this is ExternStorageClass before: " << x << std::endl;
    x=2;
    std::cout << "this is ExternStorageClass after: " << x << std::endl;
}


//& Static Storage Class
/*
? The 'static' keyword in C++ is used for declaring static variables.
? These variables hold onto their values even after they go out of scope.
/ Scope: Local
/ Default Value: Zero
/ Memory Location: RAM
/ Lifetime: Till the end of the program
* Global Static variables can be accessed in any function.
*/

//# Example
//* this with static
int StaticStorageClass(){
    static int count = 0;
    count++;
    return count;
}

//* this with out static
int NonStaticStorageClass(){
    int count = 0;
    count++;
    return count;
}


//& Register Storage Class
/*
? class helps declare variables in a way similar to 'auto' variables.
? The key difference is that when using 'register',
? the compiler attempts to store these variables in the processor's register if there's an empty one.
? This speeds up accessing these variables compared to those stored in memory during program runtime. However,
? if no free register is available, these variables are placed in memory instead.
/ Scope: Local
/ Default Value: Garbage Value
/ Memory Location: Register in CPU or RAM
/ Lifetime: Till the end of its scope
*/

//# Example
void RegisterStorageClass(){
    register int s = 20;
    std::cout << "this is RegisterStorageClass: " << s << std::endl;
}


//& Mutable Storage Class
/*
? The keyword mutable is mainly used to allow a particular data member of a const object to be modified

*/

//# Example
class MutableStorageClass{
    public:
        int x;
        mutable int y;

        MutableStorageClass(){
            x=5;
            y=8;
        }
};


//& Thread_Local Storage Class
/*
? The thread_local variable can be combined with other storage specifiers like
? static or extern and the properties of the thread_local object changes accordingly.
/ Memory Location: RAM
/ Lifetime: Till the end of its thread
*/

//# Example
#include <thread> //* you need to include thread first

thread_local int V = 10;

int main(){
    AutoStorageClass();
    ExternStorageClass();
    std::cout << "first try of static variables: " << StaticStorageClass() << std::endl;
    std::cout << "second try of static variables: " << StaticStorageClass() << std::endl;
    std::cout << "first try of Non-static variables: " << NonStaticStorageClass() << std::endl;
    std::cout << "second try of Non-static variables: " << NonStaticStorageClass() << std::endl;
    RegisterStorageClass();

    const MutableStorageClass MSC1;

    std::cout << "this is MutableStorageClass before: " << MSC1.y << std::endl;
    MSC1.y = 23;
    std::cout << "this is MutableStorageClass after: " << MSC1.y << std::endl;
    //* if you try to change the x it will give you an error

    // thread 1
    std::thread th1([]() {
        std::cout << "Thread 1 V Value: " << (V += 18) << '\n';
    });
 
    // thread 2
    std::thread th2([]() {
        std::cout << "Thread 2 V Value: " << (V += 7) << '\n';
    });
 
    // thread 3
    std::thread th3([]() {
        std::cout << "Thread 3 V Value: " << (V += 13) << '\n';
    });

    th1.join();
    th2.join();
    th3.join();
    
    return 0;
}