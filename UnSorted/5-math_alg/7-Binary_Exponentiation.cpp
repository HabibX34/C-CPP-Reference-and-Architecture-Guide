#include <bits/stdc++.h>
using ll = long long;

ll powerR(ll A, ll B){
    if(B == 0) return 1;
    ll tmp = powerR(A, B/2);
    ll re = tmp * tmp;
    if(B % 2 != 0) re *= A;
    return re;
}

ll power(ll A, ll B){
    int re = 1;
    while(B > 0){
        if(B%2 != 0) re *= A;
        A *= A;
        B /= 2;
    }
    return re;
}

int main(){
    int a = 2;
    int b = 12;

    std::cout << powerR(a, b) << std::endl;
    std::cout << power(4, 1/2) << std::endl;
}