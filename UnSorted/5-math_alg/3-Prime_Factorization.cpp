#include <iostream>
#include <vector>

std::vector<int> PrimeFactorization(int number){
    std::vector<int> re;
    int div = 2;
    if(number == 1 || number == 0){
        return {number};
    }
    if( number < 0){
        re.push_back(-1);
        number /= -1;
    }
    while(number > 1){
        if(number % div == 0){
            number /= div;
            re.push_back(div);
        }
        else{
            div++;
        }
    }
    return re;
}

template <typename T>
std::ostream& operator<<(std::ostream& stream, std::vector<T>& arr) {
    stream << '[';
    for (int i = 0; i < arr.size(); i++) {
        if (i == arr.size() - 1) {
            stream << arr[i] << ']';
            break;
        }
        stream << arr[i] << ", ";
    }
    return stream;
}

int main(){
    int number = -10;
    std::vector<int> re = PrimeFactorization(number);
    std::cout << re << std::endl;
}