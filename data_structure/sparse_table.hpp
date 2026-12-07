/*
    Algorithm: Sparse Table
    Author: Garzzza7
    Source: the Internet + books
    Description: fast range queries of indempotent types
    Status: Both queries tested on: https://judge.yosupo.jp/problem/staticrmq , also a modified
    version is a part of LCA
    Complexity:
    Remarks: 0-index queries of type [l , r)
*/
#include <vector>
using namespace std;

template <typename T, typename OP, T NEUTRAL>
struct sparse_table {
   private:
    size_t _size{}, _LOG{};
    vector<vector<T>> _vec;
    static constexpr OP _op{};
    vector<unsigned long long> _precalc_log;

   public:
    sparse_table(const vector<T> &init)
        : _size(init.size()) {
        while (1ULL << _LOG < _size) {
            _LOG++;
        }
        _LOG++;
        _vec = vector(_LOG, vector(_size, NEUTRAL));
        _vec[0] = init;
        _precalc_log = vector(1 << _LOG, 0ULL);
        for (size_t i = 1; i <= _LOG; i++) {
            for (size_t j = 0; j + (1 << i) <= _size; j++) {
                _vec[i][j] = _op(_vec[i - 1][j], _vec[i - 1][j + (1 << (i - 1))]);
            }
        }
        for (size_t i = 0; i < _LOG; i++) {
            for (size_t j = (1ULL << i); j < (1ULL << (i + 1)); j++) {
                _precalc_log[j] = i;
            }
        }
    }
    T query(const int &L, const int &R) {
        auto log = _precalc_log[R - L];
        return _op(_vec[log][L], _vec[log][R - (1 << log)]);
    }
    T query_nonindempotent(int L, int R) {
        T res{NEUTRAL};
        R--;
        for (int i = (int) _LOG; i >= 0; i--) {
            if (1 << i <= R - L + 1) {
                res = _op(res, _vec[i][L]);
                L += 1 << i;
            }
        }
        return res;
    }
};
constexpr auto op = [](const auto &l, const auto &r) -> auto { return min(l, r); };
constexpr auto sum = [](const auto &l, const auto &r) -> auto { return l + r; };
using RMQ = sparse_table<long long, decltype(op), (long long) (1e9 + 1)>;
using SUM = sparse_table<long long, decltype(sum), 0LL>;
