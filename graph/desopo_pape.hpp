/*
    Algorithm: Desopo-Pape SSSP
    Author: Garzzza7
    Source:
    Description:
    Status:
    Complexity:
    Remarks:
*/
#include <algorithm>
#include <deque>
#include <vector>
using namespace std;

template <typename T = int>
struct desopo_pape {
    struct edge {
        T vertex, weight;
        edge(T vv, T ww)
            : vertex(vv),
              weight(ww) {
        }
    };

    vector<vector<edge>> adj;
    deque<T> queue;
    vector<T> path, distance, type; // 0 - calculated , 1 - currently being calculated
                                    // 2 - yet to be calculated

    desopo_pape(size_t n)
        : adj(vector<vector<edge>>(n + 1, vector<edge>())),
          queue(deque<T>()),
          path(vector<T>(n + 1, -123)),
          distance(vector<T>(n + 1, 1 << 30)),
          type(vector<T>(n + 1, 2)) {
    }

    void add_edge(T p, T v, T w) {
        adj[p].emplace_back(v, w);
    }

    void add_bi_edge(T p, T v, T w) {
        adj[p].emplace_back(v, w);
        adj[v].emplace_back(p, w);
    }

    void run(T s) {
        distance[s] = 0;
        queue.push_back(s);
        while (not queue.empty()) {
            auto curr = queue.front();
            queue.pop_front();
            type[curr] = 0;
            for (const auto &e : adj[curr]) {
                if (distance[e.vertex] > distance[curr] + e.weight) {
                    distance[e.vertex] = distance[curr] + e.weight;
                    path[e.vertex] = curr;
                    if (type[e.vertex] == 2) {
                        type[e.vertex] = 1;
                        queue.push_back(e.vertex);
                    } else if (type[e.vertex] == 0) {
                        type[e.vertex] = 1;
                        queue.push_front(e.vertex);
                    }
                }
            }
        }
    }

    T get_cost(T v) {
        return distance[v];
    }

    vector<T> get_path(T s, T t) {
        vector<T> sp;
        for (T i = t; i != -123; i = path[i]) {
            sp.push_back(i);
        }
        reverse(sp.begin(), sp.end());
        return sp;
    }
};

// int main(void) {
//     int n, m;
//     std::cin >> n >> m;
//     desopo_pape graph(n);
//     for (int i = 0; i < m; i++) {
//         int p, v, w;
//         std::cin >> p >> v >> w;
//         graph.add_edge(p, v, w);
//     }
//     graph.run(1);
//     for (int i = 1; i < static_cast<int>(graph.distance.size()); i++)
//         std::cout << i << ": " << graph.get_cost(i) << "\n";
//     graph.get_path(1, 3);
//
//     return 0;
// }
