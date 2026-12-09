/*
    Algorithm: LCS / Longest Common Subsequence between two strings
    Author:
    Source:
    Description:
    Status:
    Complexity: O(nm)
    Remarks:
*/
#include <string>
#include <vector>
using namespace std;

int lcs(const string &s1, const string &s2) {
    size_t n = s1.size(), m = s2.size();
    vector dp(n + 1, vector<int>(m + 1, 0));
    for (size_t i = 1; i <= n; i++) {
        for (size_t j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[n][m];
}
