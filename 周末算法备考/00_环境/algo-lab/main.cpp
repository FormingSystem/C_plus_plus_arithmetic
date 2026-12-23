#include <algorithm>
#include <iostream>
#include <map>

// C23. Use the same solver for the judge and the in-memory test cases.
void solve(std::istream& in, std::ostream& out) {
    int n;
    long long k;
    if (!(in >> n >> k)) return;

    std::map<long long, int> first;
    first.emplace(0, 0);
    long long sum = 0;
    int best = 0;
    for (int i = 1; i <= n; ++i) {
        long long x;
        if (!(in >> x)) return;
        sum += x;
        auto it = first.find(sum - k);
        if (it != first.end()) best = std::max(best, i - it->second);
        first.emplace(sum, i);  // Keep the earliest position of a repeated sum.
    }
    out << best << '\n';
}

#ifndef ALGO_TEST
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    solve(std::cin, std::cout);
}
#endif
