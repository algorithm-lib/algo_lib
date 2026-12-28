#include "../string/rolling_hash.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::string s;
        auto hashed = rolling_hash(s);
        // TODO: how to test it?
        // my idea: hash text and pattern and compare queries on text with hashed patterns
        assert(false);
    }
    return 0;
}
