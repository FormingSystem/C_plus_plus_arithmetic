#include <iostream>
#include <iterator>
#include <list>
#include <map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::list<int> line;
    std::map<int, std::list<int>::iterator> pos;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        pos.emplace(x, line.insert(line.end(), x));
    }
    int q;
    std::cin >> q;
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        auto it = pos.find(x);
        if (type == 1) {
            int y;
            std::cin >> y;
            auto inserted = line.insert(std::next(it->second), y);
            pos.emplace(y, inserted);
        } else {
            line.erase(it->second);
            pos.erase(it);
        }
    }
    for (auto it = line.begin(); it != line.end(); ++it) {
        if (it != line.begin()) std::cout << ' ';
        std::cout << *it;
    }
    std::cout << '\n';
}
