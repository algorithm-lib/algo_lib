/*
    Algorithm: Euler's phi function
    Author: Garzzza7
    Source: the Internet
    Description:
    Status:
    Complexity: O(sqrt(n))
    Remarks: can be implemented in many different ways
*/
#include <vector>
using namespace std;

template <typename T = int>
T phi(T n) {
    T res = n;
    for (T i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0) {
                n /= i;
            }
            res -= res / i;
        }
    }
    if (n > 1) res -= res / n;
    return res;
}
