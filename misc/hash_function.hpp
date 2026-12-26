/*
    Algorithm: Hash functions
    Author: Jan
    Source:
    Description:
    Status:
    Complexity:
    Remarks:
*/
unsigned hash32(unsigned x) {
    x = (x >> 16 ^ x) * 0x45D9F3Bu;
    x = (x >> 16 ^ x) * 0x45D9F3Bu;
    return x >> 16 ^ x;
}
unsigned unhash32(unsigned x) {
    x = (x >> 16 ^ x) * 0x119DE1F3u;
    x = (x >> 16 ^ x) * 0x119DE1F3u;
    return x >> 16 ^ x;
}
unsigned long long hash64(unsigned long long x) {
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9uLL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBuLL;
    return x ^ (x >> 31);
}
unsigned long long unhash64(unsigned long long x) {
    x = (x ^ (x >> 31) ^ (x >> 62)) * 0x319642B2D24D8EC3uLL;
    x = (x ^ (x >> 27) ^ (x >> 54)) * 0x96DE1B173F119089uLL;
    return x ^ (x >> 30) ^ (x >> 60);
}
