#include <iostream>
#include <queue>

int main(){
    //! priority queue
    //? is like queue but sort from the bigger
    std::priority_queue<int> PQ;
    PQ.push(12490);
    PQ.push(2145);
    PQ.push(52);
    PQ.push(15);
    PQ.push(24);
    PQ.push(52);
    PQ.push(51);
    PQ.push(12);
    const int *P = &PQ.top();
    std::cout << "the element in the priority queue: ";
    for(int i = 0;i < PQ.size(); i++){
        std::cout << " -> " << *(P + i);
    }std::cout << std::endl;
    
    std::priority_queue<int,
    return 0;
}