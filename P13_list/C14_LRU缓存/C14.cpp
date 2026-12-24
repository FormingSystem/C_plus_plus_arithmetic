#include <iostream>
#include <list>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

class LRUCache {
    using Entries = list<pair<int, int>>;
    int limit;
    Entries recent;  // 从最近到最久，每个节点保存键和值。
    unordered_map<int, Entries::iterator> pos;

public:
    LRUCache(int capacity) : limit(capacity) {}

    int get(int key) {
        auto it = pos.find(key);
        if (it == pos.end()) return -1;
        recent.splice(recent.begin(), recent, it->second);
        return it->second->second;
    }

    void put(int key, int value) {
        auto it = pos.find(key);
        if (it != pos.end()) {
            it->second->second = value;
            recent.splice(recent.begin(), recent, it->second);
            return;
        }
        if (static_cast<int>(recent.size()) == limit) {
            pos.erase(recent.back().first);
            recent.pop_back();
        }
        recent.emplace_front(key, value);
        pos.emplace(key, recent.begin());
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int capacity, q;
    cin >> capacity >> q;
    LRUCache cache(capacity);
    while (q--) {
        string op;
        int key;
        cin >> op >> key;
        if (op == "get") cout << cache.get(key) << '\n';
        else {
            int value;
            cin >> value;
            cache.put(key, value);
        }
    }
}
