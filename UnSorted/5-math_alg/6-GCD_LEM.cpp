#include <bits/stdc++.h>

int GCD(const int a, const int b){
    for(int i = 2; i <= std::min(a,b); i++){
        if(a % i == 0 && b % i == 0){
            return i;
        }
    }
}

int _GCD(const int a, const int b){

    if(a == 0) return b;
    
    return _GCD(b%a,a);
}

int LCM(const int a, const int b){
    return (a*b)/GCD(a,b);
}

int main(){

    std::cout << "The GCD for 81 and 15 is: " << GCD(81, 15);
    std::cout << "The LCM for 81 and 15 is: " << LCM(81, 15);
}