#include <iostream>
#include <vector>

class Solution {
public:
    std::vector<int> corpFlightBookings(std::vector<std::vector<int>>& bookings, int n) {
        std::vector<int> delta(n + 2);
        for (const auto& booking : bookings) {
            int l = booking[0], r = booking[1], d = booking[2];
            delta[l] += d;
            delta[r + 1] -= d;  // 最后一班的撤销点也有位置。
        }
        std::vector<int> answer(n);
        int seats = 0;
        for (int i = 1; i <= n; ++i) {
            seats += delta[i];
            answer[i - 1] = seats;
        }
        return answer;
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> bookings(m, std::vector<int>(3));
    for (auto& b : bookings) std::cin >> b[0] >> b[1] >> b[2];
    auto answer = Solution{}.corpFlightBookings(bookings, n);

    for (std::size_t i = 0; i < answer.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << answer[i];
    }
    std::cout << '\n';
}
