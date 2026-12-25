// C++20 | priority_queue · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <queue>
#include <vector>

using namespace std;

struct Compare {
    size_t* count;
    bool operator()(int a, int b) const { ++*count; return a < b; }
};

int main() {
    for (int n : {8, 1024}) {
        vector<int> v(n);
        iota(v.begin(), v.end(), 0);
        for (int round = 0; round < 2; ++round) {
            size_t a = 0, b = 0;
            priority_queue<int, vector<int>, Compare> inc(Compare{&a});
            for (int x : v) inc.push(x);
            priority_queue<int, vector<int>, Compare> bulk(v.begin(), v.end(), Compare{&b});
            cout << n << " push=" << a << " heapify=" << b << " top=" << bulk.top() << '\n';
            while (!inc.empty()) {
                assert(!bulk.empty() && inc.top() == bulk.top());
                inc.pop();
                bulk.pop();
            }
            reverse(v.begin(), v.end());
        }
    }
}
