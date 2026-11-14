#include <iostream>
#include <cstring>
#include <vector>
using namespace std;

vector<int> AllPrime(int n){

    int nNew = (n-1)/2;
 
    bool* marked = new bool[nNew + 1];
 
    memset(marked, false, nNew+1);
 
    for (int i=1; i<=nNew; i++)
        for (int j=i; (i + j + 2*i*j) <= nNew; j++)
            marked[i + j + 2*i*j] = true;
 
    
    vector<int> ve;
    if (n > 2)
        ve.push_back(2);
    for (int i=1; i<=nNew; i++)
        if (marked[i] == false)
            ve.push_back(2*i + 1);

    delete[] marked;
    return ve;
}

int main(){
    vector <int> d = AllPrime(20);
}