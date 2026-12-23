#include <functional>
#include <iostream>
#include <map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::multimap<int, int, std::greater<int>> board;
    for (int i = 0; i < n; ++i) {
        int id, score;
        std::cin >> id >> score;
        board.emplace(score, id);
    }

    while (q--) {
        int lo, hi;
        std::cin >> lo >> hi;
        auto first = board.lower_bound(hi);
        auto stop = board.upper_bound(lo);
        if (first == stop) {
            std::cout << "-1\n";
            continue;
        }
        for (auto it = first; it != stop; ++it) {
            if (it != first) std::cout << ' ';
            std::cout << it->second;
        }
        std::cout << '\n';
    }
}
