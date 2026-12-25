// C++20 | queue · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <list>
#include <queue>

using namespace std;

// 编号 0 是根。给队头依次分配孩子，总顶点数固定。
template<class Q>
size_t walk(int width) {
    Q q;
    q.push(0);
    int next = 1, processed = 0;
    size_t peak = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        assert(u == processed);
        ++processed;
        for (int j = 0; j < width && next < 100; ++j) q.push(next++);
        peak = max(peak, q.size());
    }
    assert(processed == 100);
    return peak;
}

int main() {
    for (int width : {1, 4, 99}) {
        cout << "width=" << width << " peak=" << walk<queue<int>>(width)
             << " list-peak=" << walk<queue<int, list<int>>>(width) << '\n';
    }
}
