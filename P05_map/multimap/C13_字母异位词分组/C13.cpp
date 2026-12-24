#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        multimap<string, string> records;
        for (const string& word : strs) {
            string key = word;
            ranges::sort(key);
            records.emplace(key, word);
        }
        vector<vector<string>> groups;
        for (auto it = records.begin(); it != records.end();) {
            auto [first, last] = records.equal_range(it->first);
            auto& group = groups.emplace_back();
            for (; first != last; ++first) group.push_back(first->second);
            it = last;
        }
        return groups;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cin.ignore(1000, '\n');
    vector<string> words(n);
    for (auto& word : words) getline(cin, word);
    for (const auto& group : Solution{}.groupAnagrams(words)) {
        for (size_t i = 0; i < group.size(); ++i) {
            if (i) cout << ' ';
            cout << quoted(group[i]);
        }
        cout << '\n';
    }
}
