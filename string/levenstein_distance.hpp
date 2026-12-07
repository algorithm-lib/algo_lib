/*
    Algorithm: Levenstein Distance / Edit Distance
    Author: Garzzza7
    Source: wikipedia + the Internet + books
    Description:
    Status: used in one or two problems
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

size_t levenshtein_distance(const string &s1, const string &s2) {
    size_t n = s1.size(), m = s2.size();
    vector dp(n, vector<size_t>(m, 0ULL));
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < m; j++) {
            if (i == 0 or j == 0) {
                dp[i][j] = i + j;
                continue;
            }
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = min({dp[i - 1][j - 1], dp[i][j - 1], dp[i - 1][j]}) + 1ULL;
            }
        }
    }
    return dp[n - 1][m - 1];
}