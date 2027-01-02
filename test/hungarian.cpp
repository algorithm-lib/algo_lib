#include "../graph/hungarian.hpp"

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<std::vector<int>> mat = {
            {4, 3, 5},
            {3, 5, 9},
            {4, 1, 4},
        };
        auto [tot, p] = hungarian<int>(mat);
        int test_tot = 9;
        std::vector<int> test_p = {2, 0, 1};
        std::sort(p.begin(), p.end());
        std::sort(test_p.begin(), test_p.end());
        assert(test_tot == tot);
        assert(test_p == p);
    }
    return 0;
}
