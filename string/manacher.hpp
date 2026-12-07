/*
    Algorithm: Manacher
    Author: manacher by Jan , rest by Garzzza7
    Source:
    Description:
    Status: Manacher tested on: https://judge.yosupo.jp/problem/enumerate_palindromes
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

vector<int> manacher(const string &s) {
    string t;
    t.reserve(2 * s.size() + 3);
    t.push_back('@');
    for (const auto &c : s) {
        t.push_back(' ');
        t.push_back(c);
    }
    t.push_back(' ');
    t.push_back('$');
    size_t n = t.size();
    vector<int> res(n);
    int l = 0, r = 0;
    for (int i = 1; i < n - 1; i++) {
        int j = 1;
        if (i <= r) {
            int mirror = l + r - i;
            j = min(res[mirror] + 1, mirror - l);
        }
        while (t[i + j] == t[i - j]) {
            j++;
            r = i + j;
            l = i - j;
        }
        j--;
        res[i] = j;
    }
    return res;
}

string largest_palindrome(const string &s) {
    auto man = manacher(s);
    size_t n = man.size();
    int id = 0, val = 0;
    for (int i = 2; i < n - 2; i++) {
        if (man[i] > val) {
            val = man[i];
            id = i;
        }
    }
    string res, tmp;
    if (val & 1) {
        int idx = id / 2 - 1;
        val -= 1;
        val >>= 1;
        res.push_back(s[idx]);
        for (int i = 1; i <= val; i++) {
            tmp.push_back(s[idx - i]);
            res.push_back(s[idx + i]);
        }
        reverse(tmp.begin(), tmp.end());
        res = tmp + res;
    } else {
        int idx{id / 2};
        int cnt{val / 2};
        for (int i = 0; i < cnt; i++) {
            tmp.push_back(s[idx - 1 - i]);
            res.push_back(s[idx + i]);
        }
        reverse(tmp.begin(), tmp.end());
        res = tmp + res;
    }
    return res;
}

vector<pair<int, string>> all_palindromes(const string &s, const int &threshold = 1) {
    auto man = manacher(s);
    auto extract_string = [&s](const int &id, int val) -> pair<int, string> {
        string res, tmp;
        int index;
        if (val & 1) {
            int idx = id / 2 - 1;
            val -= 1;
            val >>= 1;
            index = idx - val;
            res.push_back(s[idx]);
            for (int i = 1; i <= val; i++) {
                tmp.push_back(s[idx - i]);
                res.push_back(s[idx + i]);
            }
            reverse(tmp.begin(), tmp.end());
            res = tmp + res;
        } else {
            int idx = id / 2, cnt = val / 2;
            index = idx - cnt;
            for (int i = 0; i < cnt; i++) {
                tmp.push_back(s[idx - 1 - i]);
                res.push_back(s[idx + i]);
            }
            reverse(tmp.begin(), tmp.end());
            res = tmp + res;
        }
        return {index, res};
    };
    size_t n = man.size();
    vector<pair<int, int>> vals;
    for (int i = 2; i < n - 2; i++) {
        if (man[i] >= threshold) { vals.emplace_back(i, man[i]); }
    }
    vector<pair<int, string>> res;
    res.reserve(vals.size());
    for (const auto &v : vals) {
        res.push_back(extract_string(v.first, v.second));
    }
    return res;
}
