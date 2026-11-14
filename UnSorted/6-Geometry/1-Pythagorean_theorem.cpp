#include <bits/stdc++.h>

//? a^2 + b^2 = c^2

template <typename _T, typename __T>
auto PythagoreanA(_T b, __T c){
    return sqrt((b*b - c*c));
}

template <typename _T, typename __T>
auto PythagoreanB(_T a, __T c){
    return sqrt((a*a - c*c));
}

template <typename _T, typename __T>
auto PythagoreanC(_T a, __T b){
    return sqrt((a*a + b*b));
}
