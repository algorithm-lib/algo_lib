/*
    Algorithm: Rabin-Karp substring check
    Author: Garzzza7
    Source: the Internet
    Description: Check if the pattern string is a substring of the text string using rolling hash
    and return the indexes where the pattern begins in the text
    Status: Used here https://cses.fi/problemset/task/1753/
    Complexity: O(nm)
    Remarks:
*/
#include <string>
#include <vector>
using namespace std;

vector<size_t> rabin_karp(string const &text, string const &pattern) {
    constexpr long long mod = 1000000007LL, prime = 16777619LL;

    size_t text_size = text.size(), pattern_size = pattern.size();
    vector<long long> precalc_powers(max(pattern_size, text_size));
    precalc_powers[0] = 1;
    for (size_t i = 1; i < precalc_powers.size(); i++) {
        precalc_powers[i] = precalc_powers[i - 1] * prime % mod;
    }
    vector<long long> text_hash(text_size + 1, 0);
    for (size_t i = 0; i < text_size; i++) {
        text_hash[i + 1] = (text_hash[i] + (text[i] - 'a' + 1) * precalc_powers[i]) % mod;
    }
    long long patter_hash = 0LL;
    for (size_t i = 0; i < pattern_size; i++) {
        patter_hash = (patter_hash + (pattern[i] - 'a' + 1) * precalc_powers[i]) % mod;
    }
    vector<size_t> ids;
    for (size_t i = 0; i + pattern_size - 1 < text_size; i++) {
        const long long curr{(text_hash[i + pattern_size] - text_hash[i] + mod) % mod};
        if (curr == patter_hash * precalc_powers[i] % mod) { ids.push_back(i); }
    }
    return ids;
}
