#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, prevValue;
    cin >> n >> prevValue;
    int len = 1, best = 1, start = 1;
    for (int i = 2; i <= n; ++i) {
        int x;
        cin >> x;
        len = (x > prevValue) ? len + 1 : 1;
        // 相同长度的后一个区间起点更靠后。
        if (len > best) {
            best = len;
            start = i - len + 1;
        }
        prevValue = x;
    }
    cout << best << ' ' << start << '\n';
}
