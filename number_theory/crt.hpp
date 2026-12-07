/*
    Algorithm: Chinese Remainder Theorem
    Author: Garzzza7
    Source:
    Description:
    Status:
    Complexity:
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T = int>
T crt(const vector<pair<T, T>> &vec) {
    T mod = vec[0].second, buff = vec[0].first;
    auto lcm = [](T a, T b) -> T {
        auto gcd = [](T a, T b) -> T {
            while (b) {
                a %= b;
                swap(a, b);
            }
            return a;
        };
        return a / gcd(a, b) * b;
    };
    for (size_t i = 0; i < vec.size() - 1; i++) {
        int check = buff % vec[i + 1].second, cnt = 0;
        while (buff % vec[i + 1].second != vec[i + 1].first) {
            if (buff % vec[i + 1].second == check) {
                cnt++;
                if (cnt == 2) { return -1; }
            }
            buff += mod;
        }
        mod = lcm(mod, vec[i + 1].second);
    }
    return buff;
}

// int main(void) {
//     int n;
//     std::cin >> n;
//     std::vector<std::pair<int, int>> vec(n);
//     for (int i = 0; i < n; i++) {
//         int aa, bb;
//         std::cin >> aa >> bb;
//         vec[i] = {aa, bb};
//     }
//     std::cout << crt(vec) << "\n";
//
//     return 0;
// }
