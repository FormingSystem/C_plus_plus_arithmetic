#include <functional>
#include <iostream>
#include <map>
#include <string>

template<class Compare>
void report(int n, Compare order) {
    std::multimap<int, std::string, Compare> board(order);
    while (n--) {
        std::string name;
        int score;
        std::cin >> name >> score;
        board.emplace(score, name);
    }
    for (const auto& [score, name] : board)
        std::cout << name << ' ' << score << '\n';
}

int main() {
    int n, op;
    std::cin >> n >> op;
    if (op == 0) report(n, std::greater<int>{});
    else report(n, std::less<int>{});
}
