#include <bits/stdc++.h> // have all std classes
using namespace std;

int main(){
    //! stack LIFO (Last In First Out) 
    
    //& create a stack
    /// fisrt include stack

    /// second write stack like vectors
    std::stack<int> first_stack;

    //! stack functions

    //& push
    /// use it to push a element to stack

    first_stack.push(10);
    first_stack.push(15);
    first_stack.push(12);
    first_stack.push(6);
    
    //& pop 
    /// use it to pop the last element in the stack

    first_stack.pop();
    first_stack.pop();

    //& empty
    /// return a bool if the stack is empty or not

    cout << "the stack is empty: " <<first_stack.empty() << endl;
    cout << endl;

    //& size
    /// return how many element in the stack

    cout << "the size of the stack is: " << first_stack.size() << endl;
    cout << endl;

    //& top
    /// return the last element in the stack

    cout << "the last element is: " << first_stack.top() << endl;
    cout << endl;

    //& swap
    /// used to swap to two stacks
    
    stack<string> n;
    n.push("i`m first");
    
    stack<string> d;
    d.push("i`m second");

    n.swap(d);
    cout << "this is n: " << n.top() << endl;
    cout << "this is d: " << d.top() << endl;
    cout << endl;

    //& emplace
    /// place a new 
    
    const int *P = &first_stack.top();
    cout << "the element in the stack: ";
    for(int i = 0;i < first_stack.size(); i++){
        std::cout << " -> " << *(P + i);
    }cout << endl;

    return 0;
}