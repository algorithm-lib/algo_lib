/*
    Algorithm: Cartesian tree
    Author: Garzzza7
    Source: stanford lectures + the Internet
    Description:
    Status: Untested
    Complexity:
    Remarks:
*/
#include <vector>
using namespace std;

template <typename T = int>
vector<T> cartesian_tree_parents(const vector<T> &vec) {
    size_t n = vec.size();
    vector<T> parent(n, -1);
    for (int i = 1; i < (int) n; i++) {
        int par = i - 1;
        int l = -1;
        while (par != -1 and (vec[i] < vec[par])) {
            int pp = parent[par];
            if (l != -1) { parent[l] = par; }
            parent[par] = i;
            l = par;
            par = pp;
        }
        parent[i] = par;
    }
    return parent;
}

// O(nlogn) due to sparse table, asymptotically slower than ^
// return structure of the tree in an array as in bin heap , segtree etc.
// Overall this is an old , hot pile of garbage and should be reworked
/*
template <typename T = int>
struct cartesian_tree {
    template <typename TT = int>
    struct sparse_table {
        int size, LOG{};
        const TT NEUTRAL{INT32_MAX};
        vector<vector<pair<TT, TT>>> matrix;
        vector<TT> bin_log;
        sparse_table(const vector<TT> &init)
            : size(static_cast<int>(init.size())) {
            bin_log.push_back(0);
            bin_log.push_back(0);
            for (int i = 2; i <= size; i++) {
                bin_log.push_back(bin_log[i / 2] + 1);
            }
            LOG = 63 - __builtin_clzl(size) + 1;
            matrix.assign(LOG, vector(size, pair<TT, TT>(NEUTRAL, 0)));
            for (int i = 0; i < size; i++) {
                matrix[0][i] = {init[i], i};
            }
        }

        static pair<TT, TT> operation(const pair<TT, T> &a, const pair<TT, TT> &b) {
            if (a.first < b.first) { return a; }
            return b;
        }

        void process(void) {
            for (int i = 1; i <= LOG; i++) {
                for (int j = 0; j + (1 << i) <= size; j++) {
                    matrix[i][j] = operation(matrix[i - 1][j], matrix[i - 1][j + (1 << (i - 1))]);
                }
            }
        }

        [[nodiscard]] TT query(int L, const int R) const {
            pair<TT, TT> res{NEUTRAL, 0};
            for (int i = LOG; i >= 0; i--) {
                if (1 << i <= R - L + 1) {
                    res = operation(res, matrix[i][L]);
                    L += 1 << i;
                }
            }
            return res.second;
        }
    };

    vector<int> tree;
    vector<T> base;
    cartesian_tree(const vector<T> &arr)
        : base(arr) {
        // FIXME: sometimes the vector might be too small
        tree.assign(base.size() * 5, -1);
    }

    void build(void) {
        sparse_table<T> st(base);
        st.process();
        int l{0};
        int r{(int) base.size() - 1};
        tree[0] = st.query(l, r);
        auto walk = [this, &st](const auto &self, const int &l, const int &r,
                                const int &id) -> void {
            if (l < 0 or r >= (int) base.size() or l > r) { return; }
            tree[id] = st.query(l, r);
            self(self, l, tree[id] - 1, id * 2 + 1);
            self(self, tree[id] + 1, r, id * 2 + 2);
        };
        walk(walk, l, tree[0] - 1, 1);
        walk(walk, tree[0] + 1, r, 2);
    }
};
*/
