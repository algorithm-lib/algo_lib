#include "../data_structure/fenwick_tree.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        int n = 123;
        std::vector<long long> vec = {};
        fen fen(n);
        for (int i = 0; i < n; i++) {
            fen.add(i, vec[i]);
        }
        // TODO: test
        assert(false);
    }
    return 0;
}
