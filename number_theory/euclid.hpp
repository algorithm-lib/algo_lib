/*
    Algorithm: GCD , LCM
    Author: Garzzza7
    Source: common knowledge
    Description:
    Status:
    Complexity:
    Remarks:
*/
#include <utility>
using namespace std;

template <typename T = int>
T rec_gcd(T a, T b) {
    if (b == 0) { return a; }
    return rec_gcd(b, a % b);
}

template <typename T = int>
T gcd(T a, T b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a;
}

template <typename T = int>
T lcm(T a, T b) {
    return a / gcd(a, b) * b;
}

template <typename T = int>
T bit_gcd(T a, T b) {
    if (!a or !b) { return a | b; }
    unsigned shift = __builtin_ctz(a | b);
    a >>= __builtin_ctz(a);
    do {
        b >>= __builtin_ctz(b);
        if (a > b) { swap(a, b); }
        b -= a;
    } while (b);
    return a << shift;
}
