#include <iostream>
#include <set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::multiset<int> tickets;
    for (int i = 0; i < n; ++i) {
        int price;
        std::cin >> price;
        tickets.insert(price);
    }

    while (m--) {
        int budget;
        std::cin >> budget;
        auto it = tickets.upper_bound(budget);
        if (it == tickets.begin()) {
            std::cout << "-1\n";
            continue;
        }
        --it;
        std::cout << *it << '\n';
        tickets.erase(it);
    }
}
