#include "../data_structure/monotonic_queue.hpp"

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        const size_t n = 9, k = 3;
        const std::vector<int> vec =
                                   {
                                       1, 2, 3, 1, 4, 5, 2, 3, 6,
                                   },
                               test_res = {
                                   3, 3, 4, 5, 5, 5, 6,
                               };
        std::vector<int> res;
        mono_queue mq;
        size_t i;
        for (i = 0; i < k; i++) {
            mq.push(vec[i]);
        }
        for (size_t iter = i; iter < n; iter++) {
            res.push_back(mq.top());
            mq.pop(vec[iter - k]);
            mq.push(vec[iter]);
        }
        res.push_back(mq.top());
        assert(test_res == res);
    }
    return 0;
}
