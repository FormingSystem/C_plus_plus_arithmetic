#include <iostream>
#include <iterator>
#include <set>
#include <vector>
using namespace std;

struct Median {
    multiset<int> low, high;

    void balance() {
        // low 含较小的一半。总数为奇数时 low 多一个元素。
        while (low.size() > high.size() + 1) {
            auto it = prev(low.end());
            high.insert(*it);
            low.erase(it);
        }
        while (low.size() < high.size()) {
            auto it = high.begin();
            low.insert(*it);
            high.erase(it);
        }
    }

    void add(int x) {
        if (low.empty() || x <= *low.rbegin()) low.insert(x);
        else high.insert(x);
        balance();
    }

    void removeOne(int x) {
        // 一次只删除一个副本，不能用 erase(x)。
        auto it = low.find(x);
        if (it != low.end()) low.erase(it);
        else high.erase(high.find(x));
        balance();
    }

    int value() const {
        return *low.rbegin();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    Median window;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        if (i >= k) window.removeOne(a[i - k]);
        window.add(a[i]);
        if (i + 1 < k) continue;
        if (i + 1 > k) cout << ' ';
        cout << window.value();
    }
    cout << '\n';
}
