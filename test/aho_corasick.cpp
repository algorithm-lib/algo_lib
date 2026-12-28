#include "../string/aho_corasick.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        aho_corasick<26, 'a'> AC;
        const std::vector<std::string> test_strings = {"aaa", "a", "aa", "aaaaa", "a"};
        const std::vector<std::pair<int, int>> test_parent_suffix_link = {
            {0, 0}, {1, 1}, {2, 2}, {3, 3}, {4, 4},
        };
        const std::vector<int> test_search_string = {3, 1, 2, 5, 1};

        for (const auto &s : test_strings) {
            AC.insert(s);
        }

        AC.build();
        assert(AC.nodes.size() == 6);

        for (std::size_t i = 1, j = 0; i < AC.nodes.size(); i++, j++) {
            assert(AC.nodes[i].parent == test_parent_suffix_link[j].first);
            assert(AC.nodes[i].suffix_link == test_parent_suffix_link[j].second);
        }

        for (std::size_t i = 0; i < test_strings.size(); i++) {
            assert(AC.search_string(test_strings[i]) == test_search_string[i]);
        }
    }
    // test 2
    {
        constexpr std::size_t limit = 10000;
        aho_corasick<26, 'a'> ac;
        std::vector<std::string> strings;
        std::set<std::string> not_found;
        for (std::size_t _ = 0; _ < limit; _++) {
            std::string curr = algo_test::random_string_lowercase(100);
            ac.insert(curr);
            strings.push_back(curr);
            not_found.insert(algo_test::random_string_lowercase(100));
        }
        ac.build();
        for (const auto &s : strings) {
            assert(ac.search_string(s));
            if (not_found.contains(s)) { not_found.erase(s); }
        }
        /*
            Despite being guaranteed to not be in the automaton , these might still be valid
            prefixes.
        */
        for (const auto &s : not_found) {
            assert(ac.search_string(s) != s.size());
        }
        for (const auto &s : strings) {
            std::string sub = s.substr(
                0,
                std::max(0UL, s.size() -
                                  algo_test::random_numeric_range<int>(0, (int) s.size() - 1) - 1));
            if (not sub.empty()) {
                assert(ac.longest_common_prefix(sub) > 0 and
                       ac.longest_common_prefix(sub) <= sub.size());
            }
        }
    }
    return 0;
}
