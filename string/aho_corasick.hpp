/*
    Algorithm: Aho Corasick automaton
    Author: Garzzza7
    Source: wikipedia + stanford lectures
    Description:
    Status: Tested on: https://judge.yosupo.jp/problem/aho_corasick
    Complexity:
    Remarks: ALPHA_SIZE is the alphabet size , BASE stands for the starting letter of the alphabet
    97 = 'a' , 65 = 'A'
*/
#include <queue>
#include <string>
#include <vector>
using namespace std;

template <int ALPHA_SIZE = 26, int BASE = 97>
struct aho_corasick {
   private:
    struct _node_type {
        vector<int> next, accepting;
        bool is_accepting{false};
        int suffix_link{-1}, output_link{-1}, chr{}, cnt_links{0}, parent{0};
        _node_type(const int &c)
            : chr(c) {
            next.assign(ALPHA_SIZE, -1);
        }
    };
    using node = _node_type;

    void _insert(const string &word, const int &word_id) {
        int node_id = 0;
        patterns.push_back(word);
        for (const auto &i : word) {
            int c = i - BASE;
            auto &&next_id = nodes[node_id].next[c];
            if (next_id == -1) {
                next_id = static_cast<int>(nodes.size());
                nodes.emplace_back(node(c));
            }
            nodes[node_id].cnt_links++;
            nodes[next_id].parent = node_id;
            node_id = next_id;
        }
        nodes[node_id].cnt_links++;
        nodes[node_id].accepting.push_back(word_id);
        nodes[node_id].is_accepting = true;
    }

    void _build_suffix_links(void) {
        queue<int> q;
        for (size_t i = 0; i < nodes[0].next.size(); i++) {
            const int &child = nodes[0].next[i];
            if (child != -1) {
                nodes[child].suffix_link = 0;
                q.push(child);
            }
        }
        while (not q.empty()) {
            int id = q.front();
            q.pop();
            for (size_t i = 0; i < nodes[id].next.size(); i++) {
                int child = nodes[id].next[i];
                if (child == -1) { continue; }
                int j = nodes[id].suffix_link;
                while (j != -1 and nodes[j].next[i] == -1) {
                    j = nodes[j].suffix_link;
                }
                if (j == -1) {
                    nodes[child].suffix_link = 0;
                } else {
                    nodes[child].suffix_link = nodes[j].next[i];
                }
                q.push(child);
            }
        }
    }

    void _build_output_links(void) {
        queue<int> q;
        for (size_t i = 0; i < nodes[0].next.size(); i++) {
            const int &child = nodes[0].next[i];
            if (child != -1) { q.push(child); }
        }
        while (not q.empty()) {
            int id = q.front();
            q.pop();
            const auto &u = nodes[id].suffix_link;
            if (nodes[u].is_accepting) {
                nodes[id].output_link = u;
            } else {
                nodes[id].output_link = nodes[u].output_link;
            }
            for (size_t i = 0; i < nodes[id].next.size(); i++) {
                int child = nodes[id].next[i];
                if (child == -1) { continue; }
                q.push(child);
            }
        }
    }

   public:
    vector<node> nodes;
    vector<string> patterns;
    int root = '$' - BASE;

    aho_corasick(void) {
        nodes.emplace_back(node(root));
    }

    void build(void) {
        _build_suffix_links();
        _build_output_links();
    }

    void insert(const string &word) {
        _insert(word, (int) patterns.size());
    }

    vector<pair<string, int>> search_connections(const string &word) {
        int node_id = 0;
        vector<pair<string, int>> res;
        for (size_t i = 0; i < word.size(); i++) {
            int c = word[i] - BASE;
            while (node_id != 0 and nodes[node_id].next[c] == -1) {
                node_id = nodes[node_id].suffix_link;
            }
            if (nodes[node_id].next[c] != -1) { node_id = nodes[node_id].next[c]; }
            for (int iter = node_id; iter != -1; iter = nodes[iter].output_link) {
                for (const auto &p : nodes[iter].accepting) {
                    res.push_back({patterns[p], (i - patterns[p].size() + 1)});
                }
            }
        }
        return res;
    }

    int search_string(const string &word) {
        int node_id = 0;
        for (const auto &i : word) {
            int c = i - BASE;
            while (node_id != 0 and nodes[node_id].next[c] == -1) {
                node_id = nodes[node_id].suffix_link;
            }
            if (nodes[node_id].next[c] != -1) { node_id = nodes[node_id].next[c]; }
        }
        return node_id;
    }

    size_t longest_common_prefix(const string &word) {
        int node_id = 0;
        for (size_t i = 0; i < word.size(); i++) {
            int c = word[i] - BASE;
            int next_id = nodes[node_id].next[c];
            if (nodes[next_id].cnt_links == 1) { return i + 1; }
            node_id = next_id;
        }
        return word.size();
    }
};
