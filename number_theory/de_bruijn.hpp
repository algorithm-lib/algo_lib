/*
    Algorithm: De Bruijn's sequence generator
    Author: Garzzza7
    Source: the Internet
    Description: Generate a cyclic sequence of lenght alph**len in which every possible substring of
    lenght len appears exactly once
    Status: Have not used it in a problem but seems to work fine
    Complexity:
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T = int>
vector<T> de_bruijn_seq(const T &len, const T &alph) {
    vector<T> res, lynd = {0};
    while (lynd[0] != alph - 1) {
        const T r = (T) lynd.size();
        if (len % r == 0) {
            for (const auto &c : lynd) {
                res.push_back(c);
            }
        }
        for (int i = r; i < len; i++) {
            lynd.push_back(lynd[i - r]);
        }
        while (lynd.back() == alph - 1) {
            lynd.pop_back();
        }
        lynd.back()++;
    }
    res.push_back(alph - 1);
    return res;
}
