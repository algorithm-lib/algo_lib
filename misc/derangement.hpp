/*
    Algorithm: Derangement counting
    Author: Garzzza7
    Source: the Internet
    Description:
    Status:
    Complexity:
    Remarks: the ones written out or up to 18 , other maybe hard to count
*/
constexpr unsigned long long derangements[] = {1,
                                               0,
                                               1,
                                               2,
                                               9,
                                               44,
                                               265,
                                               1'854,
                                               14'833,
                                               133'496,
                                               1'334'961,
                                               14'684'570,
                                               176'214'841,
                                               2'290'792'932,
                                               32'071'101'049,
                                               481'066'515'734,
                                               7'697'064'251'745,
                                               130'850'092'279'664,
                                               2'355'301'661'033'953,
                                               44'750'731'559'645'100,
                                               895'014'631'192'902'100};

unsigned long long derangement(unsigned long long n) {
    if (n == 1ULL) return 0ULL;
    if (n == 2ULL) return 1ULL;
    unsigned long long prev1 = 1ULL, prev2 = 0ULL;
    for (unsigned long long i = 3ULL; i <= n; i++) {
        auto curr = (i - 1) * (prev1 + prev2);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}
