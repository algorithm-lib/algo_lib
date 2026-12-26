/*
    Algorithm: Boruvka's MST
    Author: Garzzza7
    Source: the Internet
    Description:
    Status: Untested
    Complexity:
    Remarks:
*/
#include <limits>
#include <vector>
using namespace std;

template <typename T = int>
struct boruvka {
    using st = size_t;
    struct _edge_t {
        st u, v;
        T w;
        _edge_t(st u, st v, const T &w)
            : u(u),
              v(v),
              w(w) {
        }
    };
    using edge = _edge_t;
    st size;
    T INF;
    vector<edge> edges;
    vector<st> par, rank;

    boruvka(st n)
        : size(n),
          INF(numeric_limits<T>::max()) {
        par.assign(size, 0);
        for (st i = 0; i < size; i++) {
            par[i] = i;
        }
        rank.assign(size, 0);
    }

    void add_edge(st u, st v, const T &w) {
        edges.emplace_back(edge(u, v, w));
    }

    st find(st v) {
        if (par[v] == v) return par[v];
        return par[v] = find(par[v]);
    }

    void union_by_rank(st u, st v) {
        auto u_leader = find(u);
        auto v_leader = find(v);
        if (u_leader != v_leader) {
            if (rank[u_leader] < rank[v_leader]) { swap(u_leader, v_leader); }
            par[v_leader] = u_leader;
            if (rank[u_leader] == rank[v_leader]) { rank[u_leader]++; }
        }
    }

    vector<edge> calc_mst(void) {
        vector<edge> mst;
        vector<edge> cheap(size, edge(-1, -1, INF));
        int tree_count = (int) size;
        while (tree_count > 1) {
            for (const edge &e : edges) {
                const auto &u = e.u;
                const auto &v = e.v;
                const auto &w = e.w;
                auto id1 = find(u);
                auto id2 = find(v);
                if (id1 != id2) {
                    if (cheap[id1].w == INF or cheap[id1].w > w) { cheap[id1] = edge(u, v, w); }
                    if (cheap[id2].w == INF or cheap[id2].w > w) { cheap[id2] = edge(u, v, w); }
                }
            }
            for (st ver = 0; ver < size; ver++) {
                if (cheap[ver].w != INF) {
                    const auto &u = cheap[ver].u;
                    const auto &v = cheap[ver].v;
                    const auto &w = cheap[ver].w;
                    auto id1 = find(u);
                    auto id2 = find(v);
                    if (id1 != id2) {
                        union_by_rank(id1, id2);
                        mst.emplace_back(edge(u, v, w));
                        tree_count--;
                    }
                }
            }
        }
        return mst;
    }
};
