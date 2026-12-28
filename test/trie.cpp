#include "../string/trie.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        trie trie;
        trie.insert("gabgabgabgabgab");
        trie.insert("dziekan");
        trie.insert("orzech");
        assert(trie.find("dziekan"));
        assert(trie.starts_with_pref("gab"));
        assert(trie.starts_with_pref("dziek"));
        assert(not trie.starts_with_pref("apple"));
        assert(not trie.find("gabgab"));
        assert(not trie.find("asd"));
    }
    // test 2
    {
        constexpr std::size_t limit = 10000;
        trie trie;
        std::vector<std::string> strings;
        std::set<std::string> not_found;
        for (std::size_t _ = 0; _ < limit; _++) {
            std::string curr = algo_test::random_string_lowercase(100);
            trie.insert(curr);
            strings.push_back(curr);
            not_found.insert(algo_test::random_string_lowercase(100));
        }
        for (const auto &s : strings) {
            assert(trie.find(s));
            if (not_found.contains(s)) { not_found.erase(s); }
        }
        /*
            Despite being guaranteed to not be in the automaton , these might still be valid
            prefixes.
        */
        for (const auto &s : not_found) {
            assert(trie.find(s) != s.size());
        }
        for (const auto &s : strings) {
            std::string sub = s.substr(
                0,
                std::max(0UL, s.size() -
                                  algo_test::random_numeric_range<int>(0, (int) s.size() - 1) - 1));
            if (not sub.empty()) {
                assert(trie.longest_common_prefix(sub) > 0 and
                       trie.longest_common_prefix(sub) <= sub.size());
            }
        }
    }
    return 0;
}
