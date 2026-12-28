#include "../string/boyer_moore.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        std::string text = "AAAAAAAAAAAAAAAAAAAAAAAA";
        std::string pattern = "AAAAAAAAAAA";
        std::string bad = "GAB";
        auto shifts = boyer_moore_get_shifts(text, pattern);
        std::vector<long> test_good_shifts = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
        assert(shifts == test_good_shifts);
        assert(boyer_moore_find(text, pattern));
        shifts = boyer_moore_get_shifts(text, bad);
        assert(shifts.empty());
        assert(not boyer_moore_find(text, bad));
    }
    // test 2
    {
        std::string text = "AAAaAAaAaAAaAAAAAaAAAAAA";
        std::string pattern = "AAAaAaaAaAA";
        std::string bad = "GaB";
        auto shifts = boyer_moore_get_shifts<long int, 256, true>(text, pattern);
        std::vector<long> test_good_shifts = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
        assert(shifts == test_good_shifts);
        bool res = boyer_moore_find<long int, 256, true>(text, pattern);
        assert(res);
        shifts = boyer_moore_get_shifts<long int, 256, true>(text, bad);
        assert(shifts.empty());
        assert(not boyer_moore_find(text, bad));
        res = boyer_moore_find<long int, 256, true>(text, bad);
        assert(not res);
    }
    return 0;
}
