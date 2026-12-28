#include "../geometry/monotone_chain.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        const std::vector<point<long long>> points = {};
        const std::vector<point<long long>> test_hull = {};
        auto res = convex_hull<long long, false, true>(points);
        assert(res.size() == 0);
        assert(res.empty());
    }
    // test 2
    {
        const std::vector<point<long long>> points = {{1, 1}};
        const std::vector<point<long long>> test_hull = {{1, 1}};
        auto res = convex_hull<long long, false, true>(points);
        assert(res.size() == 1);
        assert(res == test_hull);
    }
    // test 3
    {
        const std::vector<point<long long>> points = {{1, 1}, {1, 1}, {1, 1}};
        const std::vector<point<long long>> test_hull = {{1, 1}};
        auto res = convex_hull<long long, false, true>(points);
        assert(res.size() == 1);
        assert(res == test_hull);
    }
    // test 4
    {
        const std::vector<point<long long>> points = {{-2, -2}, {-1, -1}, {0, 0}, {0, 0}};
        const std::vector<point<long long>> test_hull = {{-2, -2}, {0, 0}};
        auto res = convex_hull<long long, false, true>(points);
        assert(res.size() == 2);
        assert(res == test_hull);
    }

    return 0;
}
