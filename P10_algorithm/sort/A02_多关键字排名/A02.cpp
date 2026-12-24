#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Restaurant {
    std::string city;
    int score, id;
};

bool ahead(const Restaurant& a, const Restaurant& b) {
    if (a.city != b.city) return a.city < b.city;
    return a.score > b.score;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<Restaurant> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i].city >> a[i].score;
        a[i].id = i + 1;
    }
    std::ranges::sort(a, ahead);
    for (const auto& shop : a) std::cout << shop.id << '\n';
}
