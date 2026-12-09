/*
    Algorithm: Boyer-Moore
    Author: Garzzza7
    Source: wikipedia + the Internet
    Description: efficiently find a pattern in a text
    Status: Untested
    Complexity:
    Remarks: this code only has the bad-character heuristic , it could be enhaced by for example the
    good suffix heuristic
*/
#include <array>
#include <string>
#include <vector>
using namespace std;

template <typename T = long int, T total_chars = 256, bool case_insensitive = false>
bool boyer_moore_find(const string &s1, const string &s2) {
    T n = s1.size(), m = s2.size();
    array<T, total_chars> bad_char{};
    [&](void) -> void {
        for (auto &&v : bad_char) {
            v = -1;
        }
        if constexpr (case_insensitive) {
            for (size_t i = 0; i < m; i++) {
                bad_char[tolower((s2[i]))] = i;
            }
        } else {
            for (size_t i = 0; i < m; i++) {
                bad_char[(s2[i])] = i;
            }
        }
    }();
    T i = 0;
    while (i <= (n - m)) {
        T j = m - 1;
        if constexpr (case_insensitive) {
            while (j >= 0 and tolower(s2[j]) == tolower(s1[i + j])) {
                j--;
            }
        } else {
            while (j >= 0 and s2[j] == s1[i + j]) {
                j--;
            }
        }
        if (j < 0) {
            return true;
        } else {
            if constexpr (case_insensitive) {
                i += max((T) 1, j - bad_char[tolower(s1[i + j])]);
            } else {
                i += max((T) 1, j - bad_char[s1[i + j]]);
            }
        }
    }
    return false;
}

template <typename T = long int, T total_chars = 256, bool case_insensitive = false>
vector<T> boyer_moore_get_shifts(const string &s1, const string &s2) {
    T n = s1.size(), m = s2.size();
    array<T, total_chars> bad_char{};
    vector<T> res;
    [&](void) -> void {
        for (auto &&v : bad_char) {
            v = -1;
        }
        if constexpr (case_insensitive) {
            for (size_t i = 0; i < m; i++) {
                bad_char[tolower((s2[i]))] = i;
            }
        } else {
            for (size_t i = 0; i < m; i++) {
                bad_char[(s2[i])] = i;
            }
        }
    }();
    T i = 0;
    while (i <= (n - m)) {
        T j = m - 1;
        if constexpr (case_insensitive) {
            while (j >= 0 and tolower(s2[j]) == tolower(s1[i + j])) {
                j--;
            }
        } else {
            while (j >= 0 and s2[j] == s1[i + j]) {
                j--;
            }
        }
        if (j < 0) {
            res.push_back(i);
            if constexpr (case_insensitive) {
                i += (i + m < n) ? m - bad_char[tolower(s1[i + m])] : 1;
            } else {
                i += (i + m < n) ? m - bad_char[s1[i + m]] : 1;
            }
        } else {
            if constexpr (case_insensitive) {
                i += max((T) 1, j - bad_char[tolower(s1[i + j])]);
            } else {
                i += max((T) 1, j - bad_char[s1[i + j]]);
            }
        }
    }
    return res;
}
