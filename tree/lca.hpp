/*
    Algorithm: LCA
    Author: Garzzza7
    Source: stanford lectures + the Internet
    Description:
    Status: Tested on: https://judge.yosupo.jp/problem/lca
    Complexity:
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T = int>
struct lca {
   private:
    template <typename TT, typename OP, TT NEUTRAL>
    struct _sparse_table {
        size_t _size{}, _LOG{};
        static constexpr OP _op{};
        vector<vector<pair<TT, TT>>> _vec;
        vector<unsigned long long> _precalc_log;
        _sparse_table(void) = default;
        _sparse_table(const vector<TT> &init, const vector<TT> &euler)
            : _size(init.size()) {
            while (1ULL << _LOG < _size) {
                _LOG++;
            }
            _vec = vector(_LOG, vector(_size, pair<TT, TT>(NEUTRAL, 0)));
            _precalc_log = vector(1 << _LOG, 0ULL);
            for (size_t i = 0; i < _size; i++) {
                _vec[0][i] = {init[i], euler[i]};
            }
            for (size_t i = 1; i <= _LOG; i++) {
                for (size_t j = 0; j + (1 << i) <= _size; j++) {
                    _vec[i][j] = _op(_vec[i - 1][j], _vec[i - 1][j + (1 << (i - 1))]);
                }
            }
            for (size_t i = 0; i < _LOG; i++) {
                for (size_t j = (1 << i); j < (1ULL << (i + 1)); j++) {
                    _precalc_log[j] = i;
                }
            }
        }
        TT query(int l, int r) {
            auto log = _precalc_log[r - l];
            return _op(_vec[log][l], _vec[log][r - (1 << log)]).second;
        }
    };
    static constexpr auto op = [](const auto &l, const auto &r) -> auto {
        if (l.first < r.first) return l;
        return r;
    };
    using ST = _sparse_table<T, decltype(op), 1 << 30>;

    size_t _size;
    vector<int> _heights, _euler, _ids;
    ST _st = ST();

   public:
    lca(const vector<vector<int>> &adj)
        : _size(adj.size()) {
        _ids.resize(_size);
        vector visited(_size, false);
        auto dfs = [&](const auto &self, int ver, int h) -> void {
            visited[ver] = true;
            _heights.push_back(h);
            _ids[ver] = (int) _euler.size();
            _euler.push_back(ver);
            for (const auto &v : adj[ver]) {
                if (not visited[v]) {
                    self(self, v, h + 1);
                    _euler.push_back(ver);
                    _heights.push_back(h);
                }
            }
        };
        dfs(dfs, 0, 0);
        _st = ST(_heights, _euler);
    }

    T query(int l, int r) {
        auto &lq = _ids[l];
        auto &rq = _ids[r];
        return _st.query(lq, rq);
    }
};
