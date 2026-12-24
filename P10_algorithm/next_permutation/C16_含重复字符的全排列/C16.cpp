#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    vector<string> goodsOrder(string goods) {
        auto& s = goods;
        std::ranges::sort(s);
        vector<string> answer;
        do {
            answer.push_back(s);
        } while (std::ranges::next_permutation(s).found);
        return answer;
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string goods;
    getline(cin, goods);
    for (const auto& item : Solution{}.goodsOrder(goods)) cout << item << '\n';
}
