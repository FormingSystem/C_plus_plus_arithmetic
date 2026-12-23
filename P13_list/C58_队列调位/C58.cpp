#include <iostream>
#include <list>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::list<int> line;
    std::vector<std::list<int>::iterator> pos(n + 1);
    for (int i = 1; i <= n; ++i) pos[i] = line.insert(line.end(), i);
    while (m--) {
        int x, y;
        std::cin >> x >> y;
        if (x != y) line.splice(pos[y], line, pos[x]);
    }
    bool first = true;
    for (int x : line) {
        if (!first) std::cout << ' ';
        std::cout << x;
        first = false;
    }
    std::cout << '\n';
}
