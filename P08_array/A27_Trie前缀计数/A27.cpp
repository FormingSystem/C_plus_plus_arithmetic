#include <array>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Node {
    array<int, 26> child{};  // 0 表示没有该方向的子节点。
    int pass = 0;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<Node> trie(1);  // 根编号为 0，新建的节点从 1 开始。
    trie.reserve(300001);
    string word;
    while (n--) {
        cin >> word;
        int u = 0;
        for (char c : word) {
            int k = c - 'a';
            if (trie[u].child[k] == 0) {
                int v = static_cast<int>(trie.size());
                trie.emplace_back();
                trie[u].child[k] = v;  // 重新用下标定位，避免持有旧引用。
            }
            u = trie[u].child[k];
            ++trie[u].pass;
        }
    }

    while (q--) {
        cin >> word;
        int u = 0;
        for (char c : word) {
            u = trie[u].child[c - 'a'];
            if (u == 0) break;
        }
        // 未匹配时 u 为 0，根的 pass 始终为 0。
        cout << trie[u].pass << '\n';
    }
}
