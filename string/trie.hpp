/*
    Algorithm: Trie / Prefix tree
    Author: Garzzza7
    Source: wikipedia + stanford lectures
    Description:
    Status: Tested on: https://dmoj.ca/problem/fhc15c1p2 , also it is a part of aho_corasick
    Complexity:
    Remarks: ALPHA_SIZE is the alphabet size , BASE stands for the starting letter of the alphabet
    97 = 'a' , 65 = 'A'
*/
#include <string>
#include <vector>
using namespace std;

template <int ALPHA_SIZE = 26, int BASE = 97>
struct trie {
   private:
    struct _node_type {
        vector<int> next, accepting;
        bool is_accepting{false};
        int chr{}, cnt_links{0};
        _node_type(const int &c)
            : chr(c) {
            next.assign(ALPHA_SIZE, -1);
        }
    };
    using node = _node_type;

    void _insert(const string &word, int word_id) {
        int node_id = 0;
        for (const auto &i : word) {
            int c = i - BASE;
            int next_id = nodes[node_id].next[c];
            if (next_id == -1) {
                next_id = static_cast<int>(nodes.size());
                nodes[node_id].next[c] = next_id;
                nodes.emplace_back(node(c));
            }
            nodes[node_id].cnt_links++;
            node_id = next_id;
        }
        nodes[node_id].cnt_links++;
        nodes[node_id].accepting.push_back(word_id);
        nodes[node_id].is_accepting = true;
    }

   public:
    vector<node> nodes;
    int root{0};

    trie(void) {
        nodes.emplace_back(node(root));
    }

    void insert(const string &word) {
        _insert(word, nodes[0].cnt_links);
    }

    bool search(const string &word, bool check_prefix = false) {
        int node_id = 0;
        for (const auto &i : word) {
            int c = i - BASE;
            int next_id = nodes[node_id].next[c];
            if (next_id == -1) { return false; }
            node_id = next_id;
        }
        return check_prefix ? true : not nodes[node_id].accepting.empty();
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

    bool starts_with_pref(const string &prefix) {
        return search(prefix, true);
    }

    int count(void) {
        return nodes[0].cnt_links;
    }

    size_t size(void) {
        return nodes.size();
    }
};
