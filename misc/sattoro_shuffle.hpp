/*
    Algorithm: Sattoro's cyclic shuffle
    Author: Garzzza7
    Source: wikipedia
    Description:
    Status:
    Complexity:
    Remarks:
*/
#include <chrono>
#include <random>
#include <vector>
using namespace std;

template <typename T = int>
void sattoro_cyclic_shuffle(vector<T> &vec) {
    int i = (int) vec.size() - 1;
    while (i > 1) {
        mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
        uniform_int_distribution<> dist(0, i - 1);
        int j = dist(rng);
        swap(vec[i], vec[j]);
        i--;
    }
}
