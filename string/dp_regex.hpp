#include <string>
#include <vector>
using namespace std;

bool dp_regex(const string &s1, const string &s2) {
    string word = " " + s1, pattern = " " + s2;
    size_t n1 = word.size(), n2 = pattern.size();
    vector dp(n1, vector<char>(n2, false));
    dp[0][0] = true;
    for (size_t i = 2; i < n2; i++) {
        dp[0][i] = (dp[0][i - 2]) and (pattern[i] == '*');
    }
    for (size_t i = 1; i < n1; i++) {
        for (size_t j = 1; j < n2; j++) {
            if (word[i] == pattern[j] or pattern[j] == '.') {
                // continue validity of what we came out of
                dp[i][j] = dp[i - 1][j - 1];
            } else if (pattern[j] == '*') {
                // dp[i][j-2] -> case when star returns nothing
                // dp[i-1][j] -> case when star returns 1 or more
                dp[i][j] = dp[i][j - 2] or dp[i - 1][j];
            }
        }
    }
    return dp[n1 - 1][n2 - 1];
}

// int main(void) {
//     int T;
//     std::cin >> T;
//     while (T--) {
//         std::string word, pattern;
//         std::cin >> word >> pattern;
//         std::cout << dp_regex(word, pattern) << "\n";
//     }
//     return 0;
// }
