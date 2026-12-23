#include <cstddef>
#include <iostream>
#include <list>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    size_t k;
    cin >> n >> k;
    list<int> recent;
    unordered_map<int, list<int>::iterator> pos;
    int hits = 0;
    for (int i = 0; i < n; ++i) {
        int id;
        cin >> id;
        if (k == 0) continue;
        auto it = pos.find(id);
        if (it != pos.end()) {
            ++hits;
            // 移动原节点，pos 中的链表迭代器仍然有效。
            recent.splice(recent.begin(), recent, it->second);
        } else {
            if (recent.size() == k) {
                pos.erase(recent.back());
                recent.pop_back();
            }
            recent.push_front(id);
            pos.emplace(id, recent.begin());
        }
    }
    cout << hits << '\n';
}
