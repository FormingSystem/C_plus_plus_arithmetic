#include <iostream>
#include <map>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    std::multimap<int, int> pending;
    while (q--) {
        std::string op;
        int t;
        std::cin >> op >> t;
        if (op == "ADD") {
            int id;
            std::cin >> id;
            pending.emplace(t, id);
            continue;
        }

        auto stop = pending.upper_bound(t);
        if (pending.begin() == stop) std::cout << -1;
        for (auto it = pending.begin(); it != stop; ++it) {
            if (it != pending.begin()) std::cout << ' ';
            std::cout << it->second;
        }
        std::cout << '\n';
        pending.erase(pending.begin(), stop);
    }
}
