#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <tuple>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    // 事件字段依次为时刻、类型、原始编号。释放为 0，借用为 1。
    std::vector<std::tuple<int, int, int>> events;
    events.reserve(2 * n);
    for (int i = 0; i < n; ++i) {
        int start, end;
        std::cin >> start >> end;
        events.emplace_back(start, 1, i);
        events.emplace_back(end, 0, i);
    }
    std::sort(events.begin(), events.end());

    std::priority_queue<int, std::vector<int>, std::greater<int>> freeRooms;
    std::vector<int> room(n);
    int opened = 0;
    for (const auto& event : events) {
        int type = std::get<1>(event), i = std::get<2>(event);
        if (type == 0) {
            freeRooms.push(room[i]);
        } else if (freeRooms.empty()) {
            room[i] = ++opened;
        } else {
            room[i] = freeRooms.top();
            freeRooms.pop();
        }
    }

    std::cout << opened << '\n';
    for (int i = 0; i < n; ++i) {
        if (i) std::cout << ' ';
        std::cout << room[i];
    }
    std::cout << '\n';
}
