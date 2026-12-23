#include <deque>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    if (!(std::cin >> q)) return 0;
    std::deque<int> d;
    bool reversed = false;
    while (q--) {
        std::string op;
        std::cin >> op;
        if (op == "REV") {
            reversed = !reversed;
            continue;
        }
        bool left = op == "L" || op == "PL";
        bool useFront = left != reversed;
        if (op == "L" || op == "R") {
            int x;
            std::cin >> x;
            if (useFront) d.push_front(x);
            else d.push_back(x);
        } else if (d.empty()) {
            std::cout << "EMPTY\n";
        } else if (useFront) {
            std::cout << d.front() << '\n';
            d.pop_front();
        } else {
            std::cout << d.back() << '\n';
            d.pop_back();
        }
    }
}
