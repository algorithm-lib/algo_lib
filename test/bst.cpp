#include "../data_structure/bst.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // TODO: add more tests
    // test 1
    {
        bst tree;
        assert(tree.size() == 0);
        assert(tree.validate());
        tree.insert(1);
        assert(tree.validate());
        assert(tree.size() == 1);
        tree.insert(1);
        assert(tree.validate());
        assert(tree.size() == 2);
        tree.insert(1);
        assert(tree.validate());
        assert(tree.size() == 3);
        tree.erase(3);
        assert(tree.validate());
        assert(tree.size() == 3);
        tree.erase(1);
        assert(tree.validate());
        assert(tree.size() == 2);
        tree.DSW();
        assert(tree.validate());
    }
    return 0;
}
