/*
    Algorithm: Fisher-Yates random shuffle
    Author: Garzzza7
    Source: wikipedia
    Description: randomly shuffle an array with uniform distribution
    Status: Untested
    Complexity:
    Remarks:
*/
#include <chrono>
#include <random>
#include <vector>

template <typename T = int>
void fisher_yates_shuffle(std::vector<T> &vec) {
    for (int i = (int) vec.size() - 1; i >= 1; i--) {
        std::mt19937_64 rng((uint32_t) std::chrono::steady_clock::now().time_since_epoch().count());
        std::uniform_int_distribution<> dist(0, i);
        int j = dist(rng);
        std::swap(vec[i], vec[j]);
    }
}
