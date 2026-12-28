#include "../string/dp_regex.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::string s1 = "aaaaaaaaaaaaaaaaaa";
        std::string s2 = "a*";
        assert(dp_regex(s1, s2));
    }
    // test 2
    {
        std::string s1 = "gaaab";
        std::string s2 = "ga*.";
        assert(dp_regex(s1, s2));
    }
    // test 3
    {
        std::string s1 = "xaabyc";
        std::string s2 = "xa*b.c";
        assert(dp_regex(s1, s2));
    }
    // test 4
    {
        std::string s1 = "asdasdasd";
        std::string s2 = "a.......d*";
        assert(dp_regex(s1, s2));
    }
    // test 5
    {
        std::string s1 = "gab";
        std::string s2 = "bar";
        assert(not dp_regex(s1, s2));
    }
    // test 6
    {
        std::string s1 = "asd";
        std::string s2 = "...";
        assert(dp_regex(s1, s2));
    }
    // test 7
    {
        std::string s1 = "tralalalalala";
        std::string s2 = "t*.alalala*a*l";
        assert(not dp_regex(s1, s2));
    }
    return 0;
}
