#include <array>
#include <iostream>
#include <string>
#include <vector>

struct Node {
    int first = 0;
    int sibling = 0;
    int count = 0;
    unsigned char label = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int tests;
    std::cin >> tests;
    std::vector<Node> trie;
    trie.reserve(3000000);  // 所有组共至多 300 万个输入字符，单组至少还有一次查询。
    while (tests--) {
        int n, q;
        std::cin >> n >> q;
        trie.clear();
        trie.emplace_back();  // 编号 0 同时表示根和查找失败。
        std::array<int, 256> root{};

        auto walk = [&](const std::string& s, bool insert) {
            int u = 0;
            for (unsigned char c : s) {
                // 第一层用数组直接定位，其余层只遍历实际存在的孩子。
                int v = u == 0 ? root[c] : trie[u].first;
                while (v && trie[v].label != c) v = trie[v].sibling;
                if (v == 0) {
                    if (!insert) return 0;
                    v = static_cast<int>(trie.size());
                    trie.emplace_back();
                    trie[v].label = c;
                    if (u == 0) root[c] = v;
                    else {
                        trie[v].sibling = trie[u].first;
                        trie[u].first = v;
                    }
                }
                u = v;
                if (insert) ++trie[u].count;
            }
            return trie[u].count;
        };

        std::string s;
        while (n--) {
            std::cin >> s;
            walk(s, true);
        }
        while (q--) {
            std::cin >> s;
            std::cout << walk(s, false) << '\n';
        }
    }
}
