#include <iostream>
#include <iterator>
#include <map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    multimap<int, int> records;
    for (int i = 0; i < n; ++i) {
        int course, student;
        cin >> course >> student;
        records.emplace(course, student);
    }

    while (q--) {
        int course;
        cin >> course;
        auto [first, last] = records.equal_range(course);
        // 先计算条数。distance 只移动迭代器的副本。
        cout << distance(first, last);
        for (auto it = first; it != last; ++it) {
            cout << ' ' << it->second;
        }
        cout << '\n';
    }
}
