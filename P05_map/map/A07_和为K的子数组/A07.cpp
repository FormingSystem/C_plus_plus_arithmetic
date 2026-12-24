#include <iostream>
#include <map>
#include <vector>
using namespace std;

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        map<long long, int> freq;
        freq[0] = 1;
        long long sum = 0;
        int answer = 0;
        for (int x : nums) {
            sum += x;
            auto it = freq.find(sum - k);
            if (it != freq.end()) answer += it->second;
            ++freq[sum];
        }
        return answer;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << Solution{}.subarraySum(nums, k) << '\n';
}
