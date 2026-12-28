#include "../number_theory/pollard_rho.hpp"

#include <cassert>

#include "test_helpers.hpp"

int main(void) {
    // test 1
    {
        unsigned long long a = 1;
        const std::vector<unsigned long long> test_res = {};
        factorizer factorizer;
        auto res = factorizer.factorize(a);
        assert(res.size() == test_res.size());
        assert(res == test_res);
    }
    // test 2
    {
        unsigned long long a = 2;
        const std::vector<unsigned long long> test_res = {2};
        factorizer factorizer;
        auto res = factorizer.factorize(a);
        assert(res.size() == test_res.size());
        assert(res == test_res);
    }
    // test 3
    {
        unsigned long long a = 3;
        const std::vector<unsigned long long> test_res = {3};
        factorizer factorizer;
        auto res = factorizer.factorize(a);
        assert(res.size() == test_res.size());
        assert(res == test_res);
    }
    // test 4
    {
        unsigned long long a = 4;
        const std::vector<unsigned long long> test_res = {2, 2};
        factorizer factorizer;
        auto res = factorizer.factorize(a);
        assert(res.size() == test_res.size());
        assert(res == test_res);
    }
    // test 5
    {
        unsigned long long a = 5;
        const std::vector<unsigned long long> test_res = {5};
        factorizer factorizer;
        auto res = factorizer.factorize(a);
        assert(res.size() == test_res.size());
        assert(res == test_res);
    }
    // test 6
    {
        unsigned long long a = 6;
        const std::vector<unsigned long long> test_res = {2, 3};
        factorizer factorizer;
        auto res = factorizer.factorize(a);
        assert(res.size() == test_res.size());
        assert(res == test_res);
    }
    // test 7
    {
        unsigned long long a = 7;
        const std::vector<unsigned long long> test_res = {7};
        factorizer factorizer;
        auto res = factorizer.factorize(a);
        assert(res.size() == test_res.size());
        assert(res == test_res);
    }
    // test 8
    {
        unsigned long long a = 8;
        const std::vector<unsigned long long> test_res = {2, 2, 2};
        factorizer factorizer;
        auto res = factorizer.factorize(a);
        assert(res.size() == test_res.size());
        assert(res == test_res);
    }
    // test 9
    {
        unsigned long long a = 9;
        const std::vector<unsigned long long> test_res = {3, 3};
        factorizer factorizer;
        auto res = factorizer.factorize(a);
        assert(res.size() == test_res.size());
        assert(res == test_res);
    }
    // test 10
    {
        unsigned long long a = 10;
        const std::vector<unsigned long long> test_res = {2, 5};
        factorizer factorizer;
        auto res = factorizer.factorize(a);
        assert(res.size() == test_res.size());
        assert(res == test_res);
    }
    return 0;
}
