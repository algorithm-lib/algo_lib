#include "../data_structure/cartesian_tree.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::vector<int> vec = {9, 3, 7, 1, 8, 12, 10, 20, 15, 18, 5};
        std::vector<int> test_ct = {1, 3, 1, -1, 10, 6, 4, 8, 6, 8, 3};
        auto ct = cartesian_tree_parents(vec);
        assert(ct == test_ct);
    }
    // test 2
    {
        std::vector<int> vec = {261, 268, 161, 167, 166};
        std::vector<int> test_ct = {2, 0, -1, 4, 2};
        auto ct = cartesian_tree_parents(vec);
        assert(ct == test_ct);
    }
    // test 3
    {
        std::vector<int> vec = {6, 5, 3, 9, 7};
        std::vector<int> test_ct = {1, 2, -1, 4, 2};
        auto ct = cartesian_tree_parents(vec);
        assert(ct == test_ct);
    }
    // test 4
    {
        std::vector<int> vec = {14, 55, 22, 43, 11};
        std::vector<int> test_ct = {4, 2, 0, 2, -1};
        auto ct = cartesian_tree_parents(vec);
        assert(ct == test_ct);
    }
    return 0;
}
