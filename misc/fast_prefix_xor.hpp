/*
    Algorithm: Prefix XOR formula
    Author: Garzzza7
    Source:
    https://cs.stackexchange.com/questions/157353/calculating-xor-of-all-numbers-from-1-to-n-why-does-this-method-work
    Description:
    Status:
    Complexity: O(1)
    Remarks: <0 , n> queries
*/
template <typename T>
T fast_xor(T n) {
    if (n % 4 == 0) return n;
    if (n % 4 == 1) return 1;
    if (n % 4 == 2) return n + 1;
    return 0;
}
