/*
    Algorithm: 2D Inclusion-Exclusion
    Author: Garzzza7
    Source: the Internet
    Description: Perform prefix operations on a 2D plane , for example 2D prefix sums
    Status: Used here https://codeforces.com/contest/1722/problem/E
    Complexity:
    Remarks: the queries are inclusive from both sides and 1-indexed
*/
#include <vector>
using namespace std;

template <typename T, typename OP, typename REV_OP, T NEUTRAL>
struct IE2D_t {
    using vec2 = vector<vector<T>>;
    using st = size_t;

   private:
    vec2 _pref;
    static constexpr OP _op{};
    static constexpr REV_OP _rev_op{};

   public:
    IE2D_t(const vec2 &vec) {
        st n = vec.size(), m = vec[0].size();
        _pref = vector(n + 1, vector<T>(m + 1, NEUTRAL));
        for (st i = 1; i <= n; i++) {
            for (st j = 1; j <= m; j++) {
                _pref[i][j] = _op(_pref[i][j], vec[i - 1][j - 1]);
                _pref[i][j] = _op(_pref[i][j], _pref[i - 1][j]);
                _pref[i][j] = _op(_pref[i][j], _pref[i][j - 1]);
                _pref[i][j] = _rev_op(_pref[i][j], _pref[i - 1][j - 1]);
            }
        }
    }
    T query(st x1, st y1, st x2, st y2) {
        return _op(_rev_op(_rev_op(_pref[x2][y2], _pref[x1 - 1][y2]), _pref[x2][y1 - 1]),
                   _pref[x1 - 1][y1 - 1]);
    }
};
constexpr auto op = [](const auto &l, const auto &r) -> auto { return l + r; };
constexpr auto rev_op = [](const auto &l, const auto &r) -> auto { return l - r; };
using IE2D = IE2D_t<long long, decltype(op), decltype(rev_op), 0LL>;
