#include "../string/levenstein_distance.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::string s1 = "obasfoid;asbd;fbasdkjfbasdfsdfnasjlfnasfn",
                    s2 = "as;kdfjbaskdjfbaskdjfaskf;bk;sadbfaskdjfb";
        assert(levenshtein_distance(s1, s2) == 26);
    }
    // test 2
    {
        std::string s1 = "kitten", s2 = "sitting";
        assert(levenshtein_distance(s1, s2) == 3);
    }
    // test 3
    {
        std::string s1 = "Saturday", s2 = "Sunday";
        assert(levenshtein_distance(s1, s2) == 3);
    }
    return 0;
}
