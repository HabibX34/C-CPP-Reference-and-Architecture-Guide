#include <bits/stdc++.h>
using namespace std;

int main(){
    //! queue FIFO (First In First Out)

    //& create a queue
    /// include queue
    std::queue<int> first_queue;

    //! queue functions
    
    /// all the functions is like stacks
    
    first_queue.push(10);
    first_queue.push(11);
    first_queue.push(12);

    first_queue.pop();
    /// the pop in queue will pop the first element

    //& front
    /// return the first element

    cout << "the first element is " << first_queue.front() << endl;

    //& back
    /// return the last element

    cout << "the last element is " << first_queue.back() << endl;

    const int *P = &first_queue.front();
    cout << "the element in the queue: ";
    for(int i = 0;i < first_queue.size(); i++){
        std::cout << " -> " << *(P + i);
    }cout << endl;
}