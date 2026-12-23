#include <bitset>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::bitset<10000> a, b;
    int id;
    while (n--) { std::cin >> id; a.set(id); }
    while (m--) { std::cin >> id; b.set(id); }
    std::cout << (a & b).count() << '\n';
}
