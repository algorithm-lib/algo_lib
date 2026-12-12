/*
    Algorithm: Disjoint Sparse Table
    Author: Garzzza7
    Source: https://info.atcoder.jp/entry/algorithm_lectures/disjoint_sparse_table
    Description:
    Status:
    Complexity:
    Remarks: 0-based queries , queries are of type [l , r)
*/
#include <vector>
using namespace std;

template <typename T, typename OP>
struct disjoint_sparse_table {
   private:
    int _size{}, _LOG{0};
    static constexpr OP _op{};
    vector<vector<T>> _vec;
    vector<T> _base;
    vector<unsigned long long> _precalc_log;

   public:
    disjoint_sparse_table(const vector<T> &input)
        : _size((int) input.size()),
          _base(input) {
        while (1 << _LOG < _size) {
            _LOG++;
        }
        _vec = vector(_LOG, input);
        _precalc_log = vector(1 << _LOG, 0ULL);
        for (int i = 0; i < _LOG; i++) {
            int padding = 1 << i;
            for (int l = 0; l + padding < _size; l += padding + padding) {
                int mid = l + padding;
                int r = min(mid + padding, _size);
                // leftside suffix
                for (int iter = mid - 2; iter >= l; iter--) {
                    _vec[i][iter] = _op(_vec[i][iter + 1], _base[iter]);
                }
                // rightside prefix
                for (int iter = mid + 1; iter < r; iter++) {
                    _vec[i][iter] = _op(_vec[i][iter - 1], _base[iter]);
                }
            }
        }
        for (int i = 0; i < _LOG; i++) {
            for (int j = (1 << i); j < (1 << (i + 1)); j++) {
                _precalc_log[j] = i;
            }
        }
    }

    T query(int l, int r) {
        if (r - l == 1) { return _base[l]; }
        const auto log = _precalc_log[l ^ (r - 1)];
        return _op(_vec[log][l], _vec[log][r - 1]);
    }
};

constexpr auto op = [](const auto &l, const auto &r) -> auto {
    if (l < r) return l;
    return r;
};
using RMQ = disjoint_sparse_table<long long, decltype(op)>;
