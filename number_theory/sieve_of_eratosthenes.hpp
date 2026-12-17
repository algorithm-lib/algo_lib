/*
    Algorithm: Sieve of Eratosthenes
    Author: Garzzza7
    Source: the Internet
    Description: compute a table which says if a number between 1 and n is a prime
    Status: Used a few times
    Complexity:
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T = int>
vector<char> is_prime(const T &n) {
    vector<char> res(n + 1, true);
    res[0] = false;
    res[1] = false;
    for (T i = 2; i * i <= n; i++) {
        if (res[i]) {
            for (T x = i * i; x <= n; x += i) {
                res[x] = false;
            }
        }
    }
    return res;
}
