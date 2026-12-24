#include <cctype>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

class Solution {
public:
    string mostCommonWord(string paragraph, vector<string>& banned) {
        unordered_set<string> blocked(banned.begin(), banned.end());
        unordered_map<string, int> count;
        string word, best;
        int maximum = 0;
        paragraph.push_back(' ');  // 最后的单词也走同一条结算路径。
        for (unsigned char ch : paragraph) {
            if (std::isalpha(ch)) {
                word.push_back(static_cast<char>(std::tolower(ch)));
            } else if (!word.empty()) {
                if (!blocked.contains(word) && ++count[word] > maximum) {
                    maximum = count[word];
                    best = word;
                }
                word.clear();
            }
        }
        return best;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string paragraph;
    getline(cin, paragraph);
    int n;
    cin >> n;
    vector<string> banned(n);
    for (auto& word : banned) cin >> word;
    cout << Solution{}.mostCommonWord(paragraph, banned) << '\n';
}
