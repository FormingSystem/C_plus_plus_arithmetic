#include <iostream>
#include <vector>

class Solution {
public:
    int removeElement(std::vector<int>& a, int x) {
        std::erase(a, x);  // 返回删除数。平台需要剩余数。
        return static_cast<int>(a.size());
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, x;
    std::cin >> n >> x;
    std::vector<int> a(n);
    for (int& value : a) std::cin >> value;
    int k = Solution{}.removeElement(a, x);
    std::cout << k;
    for (int i = 0; i < k; ++i) std::cout << ' ' << a[i];
    std::cout << '\n';
}
