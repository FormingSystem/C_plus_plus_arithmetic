#include <algorithm>
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    // 第一天必须选一个非空段，两个状态都从首项开始。
    long long ending = x, best = x;
    for (int i = 2; i <= n; ++i) {
        cin >> x;
        ending = max(x, ending + x);
        best = max(best, ending);
    }
    cout << best << '\n';
}
