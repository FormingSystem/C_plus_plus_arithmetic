#include <algorithm>
#include <iostream>
#include <vector>

struct Player {
    int id, score, penalty;
};

bool ahead(const Player& a, const Player& b) {
    if (a.score != b.score) return a.score > b.score;
    if (a.penalty != b.penalty) return a.penalty < b.penalty;
    return a.id < b.id;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<Player> a(n);
    for (auto& p : a) std::cin >> p.id >> p.score >> p.penalty;
    std::sort(a.begin(), a.end(), ahead);
    for (int i = 0; i < n; ++i) {
        if (i) std::cout << ' ';
        std::cout << a[i].id;
    }
    std::cout << '\n';
}
