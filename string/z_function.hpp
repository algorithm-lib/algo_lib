/*
    Algorithm: Z function
    Author: Garzzza7
    Source: the Internet
    Description:
    Status: Used a few times
    Complexity:
    Remarks:
*/
#include <string>
#include <vector>
using namespace std;

vector<size_t> z_function(const string &text, const string &pattern) {
    string s = text + "$" + pattern;
    size_t n = s.size();
    vector<size_t> z(n);
    size_t l = 0, r = 0;
    z[0] = n;
    for (size_t i = 1; i < n; i++) {
        if (i < r) { z[i] = min(r - i, z[i - l]); }
        while (i + z[i] < n and s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

vector<size_t> z_function(const string &s) {
    size_t n = s.size();
    vector<size_t> z(n);
    size_t l = 0, r = 0;
    z[0] = n;
    for (size_t i = 1; i < n; i++) {
        if (i < r) { z[i] = min(r - i, z[i - l]); }
        while (i + z[i] < n and s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}
