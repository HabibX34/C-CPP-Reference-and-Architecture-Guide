#include <bits/stdc++.h>
using namespace std;

int closestSubarraySumToK(int a[], int n, int k)
{
 
    set<int> s;
 
    int presum = a[0];
 
    s.insert(a[0]);

    int mini = abs(a[0] - k);
 

    int sum = presum;
 
    for (int i = 1; i < n; i++) {
 
        presum += a[i];
 

        auto it = s.lower_bound(presum - k);
 

        if (it == s.begin()) {
 

            int diff = *it;
 
            if (abs((presum - diff) - k) < mini) {
 
                mini = abs((presum - diff) - k);
 
                sum = presum - diff;
            }
               
            if(abs(presum - k) < mini){
                  mini = abs((presum - diff) - k);
 
                  sum = presum - diff;
              }
        }
 

        else if (it != s.end()) {
 

            int diff = *it;
 

            if (abs((presum - diff) - k) < mini) {
 
                mini = abs((presum - diff) - k);
 

                sum = presum - diff;
            }

            it--;

            diff = *it;
 

            if (abs((presum - diff) - k) < mini) {
 
                mini = abs((presum - diff) - k);
 
                sum = presum - diff;
            }
        }

        else {
 

            if (abs(presum - k) < mini) {
 
                mini = abs(presum - k);
 
                sum = presum;
            }
        }
 
        s.insert(presum);
    }
 
    return sum;
}

int main(){
    int a[]  = {
        1697976, 1970865, 1481237, 1583430, 1537387, 1270113,1184765, 1668778, 1857442,
        1658671, 1349846, 1399258, 1636211, 1887763, 1659794, 1277974, 1438563, 1645195,
        1161182, 1991079, 1295942, 1848458, 1932683, 1759741, 1394766, 1267867, 1664286,
        1176904, 1125246, 1210594, 1950651, 1638457, 1927068, 1619366, 1299311, 1490221,
        1090433, 1678885, 1753003, 1347600
        };
    int c = 46342470;
    int size = sizeof(a) / sizeof(a[0]);
    cout << "the number is : "  << closestSubarraySumToK(a, size, c) << endl;
}