#include "../string/manacher.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        const std::string s = "mississippi";
        auto res = manacher(s);
        const std::vector<int> test_manacher = {1, 0, 1, 0, 1, 4, 1, 0, 7, 0, 1,
                                                4, 1, 0, 1, 0, 1, 4, 1, 0, 1};
        const std::string test_largest_palindrome = "ississi";
        const std::vector<std::pair<int, std::string>> test_all_palindromes = {
            {0, "m"},    {1, "i"}, {2, "s"}, {1, "issi"}, {3, "s"},    {1, "ississi"}, {5, "s"},
            {4, "issi"}, {6, "s"}, {7, "i"}, {8, "p"},    {7, "ippi"}, {9, "p"},       {10, "i"},
        };
        const std::size_t n = res.size();
        for (std::size_t i = 2; i < n - 2; i++) {
            assert(res[i] == test_manacher[i - 2]);
        }
        assert(test_largest_palindrome == largest_palindrome(s));
        auto pali = all_palindromes(s);
        for (std::size_t i = 0; i < pali.size(); i++) {
            assert(test_all_palindromes[i].first == pali[i].first);
            assert(test_all_palindromes[i].second == pali[i].second);
        }
    }

    return 0;
}
