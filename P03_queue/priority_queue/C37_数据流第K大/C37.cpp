#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q, k;
    if (!(std::cin >> q >> k)) return 0;
    std::priority_queue<int, std::vector<int>, std::greater<int>> best;
    while (q--) {
        std::string command;
        std::cin >> command;
        if (command == "ADD") {
            int x;
            std::cin >> x;
            best.push(x);
            if (static_cast<int>(best.size()) > k) best.pop();
        } else if (static_cast<int>(best.size()) < k) {
            std::cout << "NA\n";
        } else {
            std::cout << best.top() << '\n';
        }
    }
}
