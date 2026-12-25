# vector · 用法与题型

[仓库首页](../../README.md) › [七章目录](../../周末算法备考/01_标准库/README.md) › [02 序列与记录](../../周末算法备考/01_标准库/02_数组与序列.md) · [同组接口](../README.md)

**本节路线**　连续存储与按下标查表 → 改变写入时机或维度 → 区间维护与图算法。先看接口的返回值，再用题目条件决定保存什么。

## 接口起步

下面的 C++20 程序可以单独运行。数据已写在程序里，先预测输出，再与下方结果核对。

```cpp
#include <iostream>
#include <vector>

int main() {
    std::vector<int> a{2, 1, 2};
    auto removed = std::erase(a, 2);
    std::cout << removed << ' ' << a.size();
    if (!a.empty()) std::cout << ' ' << a[0];
}
```

**程序输出**　`2 1 1`

`<vector>` 中的 `std::erase(a, 2)` 删除所有值为 2 的元素。先输出删除数 2，再输出剩余数 1 和首项 1。若把中间的 1 也改为 2，输出 `3 0`，此时不能再访问 `a[0]`。[C43 移除元素](C43_移除元素/题目.md) 在平台上返回剩余数并让判题器读取有效前缀。仅本地程序打印剩余数和保留项。

**换成按条件删。** 对同一初始序列，`std::erase_if(a, [](int v) { return v < 2; })` 只删去中间的 1，返回 1，保留 `[2,2]`。判断函数对要删的元素返回 `true`。若只想删第一个 2，用 `<algorithm>` 的 `std::find` 找到位置，确认命中后调用 `a.erase(it)`。

## 分配了空间，就能用下标写入吗？

头文件　`<vector>`。下面的片段放在 `main` 内，先预测最后一行执行后的值。

```cpp
std::vector<long long> prefix;
prefix.reserve(4);
prefix.push_back(0);
for (int x : {3, -2, 2}) prefix.push_back(prefix.back() + x);
long long sum = prefix[3] - prefix[1];
```

得到 [0,3,1,3]，第 2 至 3 项的和为 0。若预先确定表长，可直接构造 `std::vector<long long> prefix(4, 0);`。这时删除所有 `push_back`，从 `i=1` 起用 `prefix[i] = prefix[i-1] + x;` 写入现有位置。若仍用追加，新数据将从下标 4 开始。把最后一项改为 3，区间和应得 1，这种混用却会读到 0。

reserve 只改变容量，resize 才改变元素数。下标访问 O(1)，尾插摊还 O(1)。重新分配会使原迭代器和引用失效。

## 调用后发生了什么

已知表长时按下标访问，需要试探和撤销选择时在尾部增删。

下表用简写展示关键操作。点题号看题面，点「源码」查看完整参数和变量定义。

| 调用或表达式 | 返回值、状态变化与使用条件 | 应用 |
|---|---|---|
| `std::erase(a, x)` | 保留其余元素的相对次序，返回删除数。扫描整表需 O(n)，删完用 `a.size()` 取剩余数。 | [C43 移除元素](C43_移除元素/题目.md) · [源码](C43_移除元素/C43.cpp) |
| `prefix[r]-prefix[l-1]` | 用两次下标访问求和。表长 n+1，下标 0 保存空前缀。下标运算不做越界检查。 | [A05 Static Range Sum Queries](A05_Static_Range_Sum_Queries/题目.md) · [源码](A05_Static_Range_Sum_Queries/A05.cpp) |
| `path.push_back(x)` | 尾部加入本次选择，递归后用 pop_back() 撤销。两者都无返回值。 | [A20 组合](A20_组合/题目.md) · [源码](A20_组合/A20.cpp) |
| `dist.swap(next)` | 交换两轮的距离表，无返回值。只有一轮所有候选都已合并才能交换。 | [C11 Single source shortest path, negative weights](C11_Single_source_shortest_path_negative_weights/题目.md) · [源码](C11_Single_source_shortest_path_negative_weights/C11.cpp) |

### 对照实验 · 前 64 次 emplace_back 合计移动多少个已有元素？

[实验源码](接口实验.cpp) · [运行方法与两套工具链](../../周末算法备考/接口实验.md) · [接口依据](https://timsong-cpp.github.io/cppwp/n4861/vector.capacity)

先区分三件事。`reserve(64)` 只预留原始存储，大小仍为 0。`resize(64)` 构造出 64 个可访问元素。`clear()` 销毁元素，保留容量。普通 `vector<T>` 的元素连续，`data()` 指向这段存储，不能把尚未构造的容量当作可写元素。

本机逐个加入元素，GCC 观察到容量 1、2、4、8、16、32、64、128。MSVC 观察到 1、2、3、4、6、9、13、19、28、42、63、94。C++20 只承诺尾插的摊还常数代价，不能靠“总是翻倍”推断指针是否有效。

把计数器放在元素的移动与复制构造函数中。直接构造新项的 `emplace_back(i)` 在扩容时仍要转移已有元素。GCC 和 MSVC 前 64 次合计移动 63 次和 190 次。单看第 64 次，前者容量已是 64，移动 0 项。后者从 63 扩到 94，移动 63 项。先预留 64 后两边都为 0。尝试去掉 `Item(Item&&)` 的 `noexcept` 再比较。复制可用而移动可能抛出时，库可能改用复制来维护异常保证。每次都只预留 `size()+1` 还可能造成平方级搬移。

**失效边界。** 扩容会使所有原有指针、引用和迭代器失效。没扩容的尾插也会使旧 `end()` 失效。中间插入在没有重分配时会使插入处及以后的迭代器和引用失效。[C43](C43_移除元素/题目.md) 删除后按新的 `size()` 遍历，不能靠原来的下标找原来的元素。

**布尔特化。** `vector<bool>` 可以把多个标记打包。实验里 `auto proxy = bits[0]` 得到代理，`bool snapshot = bits[0]` 保存值。置位后前者读出 1，后者仍为 0。需要连续可取址的独立字节时用 `vector<unsigned char>`，也不能让代理跨过扩容。

## 题型归纳

**数据是一次建好、批量修改，还是边改边查？**

对 `2 5 1` 查前两项，前缀表 `0 2 7 8` 一减得 7。若第 2 项加 3，后两个前缀都变了。修改全做完才读结果，用差分记录两端。单点改与查询交错时，树状数组只修改覆盖该点的若干块。整段加还要查区间和，则用带懒标记的线段树，让整段和增加「增量 × 区间长度」。`vector` 提供存储，每一格代表什么由算法决定。

| 顺序 | 题目要求 | 关键调用 | 题面与答案 |
|---|---|---|---|
| 基础 | 原地移除所有指定值，返回有效前缀的长度。 | `std::erase(a, x)` | [C43 移除元素](C43_移除元素/题目.md) · [题解](C43_移除元素/题解.md) |
| 基础 | 无向简单图中，对每个城市列出升序排列的邻居。 | `graph[u].push_back(v)、std::ranges::sort(row)` | [C44 Adjacency List](C44_Adjacency_List/题目.md) · [题解](C44_Adjacency_List/题解.md) |
| 基础 | 数组不变，多次求闭区间的和。 | `prefix[i - 1] + x、prefix[r] - prefix[l - 1]` | [A05 Static Range Sum Queries](A05_Static_Range_Sum_Queries/题目.md) · [题解](A05_Static_Range_Sum_Queries/题解.md) |
| 进阶 | 若干批订票各覆盖连续航班，求每班总订座数。 | `delta[l] += d、delta[r + 1] -= d` | [A06 航班预订统计](A06_航班预订统计/题目.md) · [题解](A06_航班预订统计/题解.md) |
| 进阶 | 矩阵固定，多次询问闭矩形中元素之和。 | `sum[r2 + 1][c2 + 1]、sum[r1][c1]` | [M09 二维区域和检索 - 矩阵不可变](M09_二维区域和检索-矩阵不可变/题目.md) · [题解](M09_二维区域和检索-矩阵不可变/题解.md) |
| 进阶 | 统计闭区间里的质数个数，越界查询单独报告。 | `prime[x] = 0、prefix[r + 1] - prefix[l]` | [A28 A % B Problem](A28_A％BProblem/题目.md) · [题解](A28_A％BProblem/题解.md) |
| 进阶 | 从 1 到 n 中选出 k 个不同整数，列出全部组合。 | `path.push_back(x)、path.pop_back()` | [A20 组合](A20_组合/题目.md) · [题解](A20_组合/题解.md) |
| 综合 | 单点增量与区间求和交替到来。 | `bit[i] += delta、tree.prefix(b) - tree.prefix(a - 1)` | [A23 【模板】树状数组 1](A23_树状数组1/题目.md) · [题解](A23_树状数组1/题解.md) |
| 综合 | 整段加与区间和查询交错发生。 | `sum[p] += delta * length、lazy[p] += delta` | [A24 【模板】线段树 1](A24_线段树1/题目.md) · [题解](A24_线段树1/题解.md) |
| 综合 | 城市间道路双向、长度为正，反复询问两城最短距离。 | `std::vector<long long>(n + 1, inf)、dist[i][k] + dist[k][j]` | [C10 Shortest Routes II](C10_Shortest_Routes_II/题目.md) · [题解](C10_Shortest_Routes_II/题解.md) |
| 综合 | 从固定起点沿有向边到达指定点，区分有限最短路、不可达和无下界。 | `graph[e.from].push_back(e.to)、dist.swap(next)` | [C11 Single source shortest path, negative weights](C11_Single_source_shortest_path_negative_weights/题目.md) · [题解](C11_Single_source_shortest_path_negative_weights/题解.md) |

**练习方法**　先遮住对应输出手算。只看题面写完程序，再打开题解检查状态变化。仓库根目录运行 `python 周末算法备考/自测.py C43`，替换末尾题号即可换题。

## 基础例题 · 连续存储与按下标查表

### C43　移除元素

原地移除所有指定值，返回有效前缀的长度。

[C43 移除元素](C43_移除元素/题目.md) · [力扣 27](https://leetcode.cn/problems/remove-element/) · [题解](C43_移除元素/题解.md) · [C++](C43_移除元素/C43.cpp) · [放大原图](assets/C43.svg)

**调用**　`std::erase(a, x)`。平台允许重排。参考程序稳定删除，用 `a.size()` 取得剩余数，返回给平台。本地另打印有效前缀。

本地样例输入

```text
7 3
3 2 3 3 8 2 3
```

对应输出

```text
3 2 8 2
```

**看图前先想**　七项里删掉四个 3，函数应该返回 4 还是 3？

![移除元素 · 样例 1 的推演](assets/C43.svg)

`std::erase(a, 3)` 返回移除的个数 4，剩下的是 `2 8 2`。平台要返回剩余长度 3，所以删除后再读 `a.size()`。

### C44　Adjacency List

无向简单图中，对每个城市列出升序排列的邻居。

[C44 Adjacency List](C44_Adjacency_List/题目.md) · [AtCoder ABC276 B](https://atcoder.jp/contests/abc276/tasks/abc276_b?lang=en) · [题解](C44_Adjacency_List/题解.md) · [C++](C44_Adjacency_List/C44.cpp) · [放大原图](assets/C44.svg)

**调用**　`graph[u].push_back(v)、std::ranges::sort(row)`。每条道路在两个端点各追加一次。所有邻接表建好后分别升序排序，再输出每个城市的度数和邻居。

样例输入

```text
5 4
2 4
1 3
1 2
2 3
```

对应输出

```text
2 2 3
3 1 3 4
2 1 2
1 2
0
```

**看图前先想**　道路 2—4 出现在两行里，会让度数统计多算吗？

![Adjacency List · 样例 1 的推演](assets/C44.svg)

一条无向边在两个端点各执行一次 `push_back`。城市 2 的邻居排序后为 1、3、4，城市 4 只有邻居 2。总度数为道路数的两倍，正好是 8。

### A05　Static Range Sum Queries

数组不变，多次求闭区间的和。

[A05 Static Range Sum Queries](A05_Static_Range_Sum_Queries/题目.md) · [CSES 1646](https://cses.fi/problemset/task/1646/) · [题解](A05_Static_Range_Sum_Queries/题解.md) · [C++](A05_Static_Range_Sum_Queries/A05.cpp) · [放大原图](assets/A05.svg)

**调用**　`prefix[i - 1] + x、prefix[r] - prefix[l - 1]`。用下标 0 保存空前缀。扣掉前 l−1 项后，恰好留下闭区间 [l,r]。

样例输入

```text
5 4
3 2 5 1 4
1 1
2 4
1 5
5 5
```

对应输出

```text
3
8
15
4
```

**看图前先想**　第 2 至 4 项的和，为什么不能减去前两项的和？

![Static Range Sum Queries · 样例 1 的推演](assets/A05.svg)

`prefix[4]` 包含前四项。去掉第 1 项就得到 `11 − 3 = 8`，若减 `prefix[2]` 会把第 2 项也删掉。

## 进阶例题 · 改变写入时机或维度

### A06　航班预订统计

若干批订票各覆盖连续航班，求每班总订座数。

[A06 航班预订统计](A06_航班预订统计/题目.md) · [力扣 1109](https://leetcode.cn/problems/corporate-flight-bookings/) · [题解](A06_航班预订统计/题解.md) · [C++](A06_航班预订统计/A06.cpp) · [放大原图](assets/A06.svg)

**调用**　`delta[l] += d、delta[r + 1] -= d`。在第 l 班增加订座量，在第 r+1 班撤销。预留 n+1 号位置，最后一班也能统一处理。

本地样例输入

```text
5 3
1 2 10
2 3 20
2 5 25
```

对应输出

```text
10 55 45 25 25
```

**看图前先想**　最后一份记录覆盖到第 5 班，减去 25 应写在哪里？

![航班预订统计 · 样例 1 的推演](assets/A06.svg)

`delta[2] += 25` 从第 2 班开始生效，`delta[6] -= 25` 在第 5 班之后撤销。只累计并输出第 1 至 5 班。

### M09　二维区域和检索 - 矩阵不可变

矩阵固定，多次询问闭矩形中元素之和。

[M09 二维区域和检索 - 矩阵不可变](M09_二维区域和检索-矩阵不可变/题目.md) · [力扣 304](https://leetcode.cn/problems/range-sum-query-2d-immutable/) · [题解](M09_二维区域和检索-矩阵不可变/题解.md) · [C++](M09_二维区域和检索-矩阵不可变/M09.cpp) · [放大原图](assets/M09.svg)

**调用**　`sum[r2 + 1][c2 + 1]、sum[r1][c1]`。第 0 行和第 0 列留作空前缀。零基闭区间的右下坐标先各加一，再用四个前缀和做容斥。

本地样例输入

```text
3 4 4
1 2 -3 4
5 -6 7 8
-9 10 11 12
0 0 2 3
1 1 2 2
0 2 0 2
0 0 1 1
```

对应输出

```text
42
22
-3
2
```

**看图前先想**　第二次查询去掉第 0 行和第 0 列后，为什么还要补回左上角？

![二维区域和检索 - 矩阵不可变 · 样例 1 的推演](assets/M09.svg)

在前三行与前三列的交集中，第 0 行之和为 0，第 0 列之和为 −3。两者都含坐标 `(0,0)`，所以要加回 1。直接核对绿色四格，−6 + 7 + 10 + 11 = 22。

### A28　A % B Problem

统计闭区间里的质数个数，越界查询单独报告。

[A28 A % B Problem](A28_A％BProblem/题目.md) · [洛谷 P1865](https://www.luogu.com.cn/problem/P1865) · [题解](A28_A％BProblem/题解.md) · [C++](A28_A％BProblem/A28.cpp) · [放大原图](assets/A28.svg)

**调用**　`prime[x] = 0、prefix[r + 1] - prefix[l]`。先判断两端是否在 [1,m] 内。合法查询才用两个前缀相减，越界时直接输出 `Crossing the line`。

样例输入

```text
5 20
1 1
2 2
3 11
10 20
1 20
```

对应输出

```text
0
1
4
4
8
```

**看图前先想**　对区间 3 至 11，为什么要查 `prefix[12]`？

![A % B Problem · 样例 1 的推演](assets/A28.svg)

`prefix[t]` 只计入小于 t 的质数。查 3 至 11 时取 `prefix[12] - prefix[3]`，从 5 个质数中减掉 2 这一个，剩下 4 个。

### A20　组合

从 1 到 n 中选出 k 个不同整数，列出全部组合。

[A20 组合](A20_组合/题目.md) · [力扣 77](https://leetcode.cn/problems/combinations/) · [题解](A20_组合/题解.md) · [C++](A20_组合/A20.cpp) · [放大原图](assets/A20.svg)

**调用**　`path.push_back(x)、path.pop_back()`。向路径尾部加一个编号，递归返回就弹出它。避免污染下一个分支。

本地样例输入

```text
4 2
```

对应输出

```text
1 2
1 3
1 4
2 3
2 4
3 4
```

**看图前先想**　第一层能直接选 4 吗？选了 2 后下一层又该从哪里开始？

![组合 · 样例 1 的推演](assets/A20.svg)

选 4 就凑不齐两个数。把 2 用 `push_back` 放入路径后，只从 3 和 4 中选第二个数；沿分支返回时用 `pop_back` 撤销选择。

## 综合例题 · 区间维护与图算法

**区间维护**　[A05 Static Range Sum Queries](A05_Static_Range_Sum_Queries/题目.md) → [A06 航班预订统计](A06_航班预订统计/题目.md) → [A23 【模板】树状数组 1](A23_树状数组1/题目.md) → [A24 【模板】线段树 1](A24_线段树1/题目.md)。先看修改和查询是否交错，再看每次改变一个点还是整段。

**图算法**　从 [C44 Adjacency List](C44_Adjacency_List/题目.md) 出发，按[图的边权和查询类型](../../周末算法备考/图论.md)选算法。多点对最短费用练 C10，单源且有负边练 C11。若只问能否到达，再对照 [C60 课程表 IV](../../P14_bitset/C60_课程表IV/题目.md)。

### A23　【模板】树状数组 1

单点增量与区间求和交替到来。

[A23 【模板】树状数组 1](A23_树状数组1/题目.md) · [洛谷 P3374](https://www.luogu.com.cn/problem/P3374) · [题解](A23_树状数组1/题解.md) · [C++](A23_树状数组1/A23.cpp) · [放大原图](assets/A23.svg)

**调用**　`bit[i] += delta、tree.prefix(b) - tree.prefix(a - 1)`。用下标最低的置位决定下一段。更新必须从正下标开始。

样例输入

```text
6 5
3 -2 1 5 4 -1
2 2 6
1 3 -4
2 2 6
1 6 2
2 6 6
```

对应输出

```text
7
3
1
```

**看图前先想**　给第 3 项加 −4 后，第 6 块为什么没有变化？

![【模板】树状数组 1 · 样例 1 的推演](assets/A23.svg)

`i += i & -i` 让更新从 3 跳到 4，再到越界的 8。第 6 块只管第 5、6 项，仍等于 3。新查询用 `prefix(6) - prefix(1)` 得到 3。

### A24　【模板】线段树 1

整段加与区间和查询交错发生。

[A24 【模板】线段树 1](A24_线段树1/题目.md) · [洛谷 P3372](https://www.luogu.com.cn/problem/P3372) · [题解](A24_线段树1/题解.md) · [C++](A24_线段树1/A24.cpp) · [放大原图](assets/A24.svg)

**调用**　`sum[p] += delta * length、lazy[p] += delta`。整段每项加 delta 时，区间和增加段长乘增量。需要访问子段时再下传增量。

样例输入

```text
4 6
5 2 7 4
2 1 3
1 1 4 3
2 3 4
1 2 3 6
2 1 3
2 1 4
```

对应输出

```text
14
17
35
42
```

**看图前先想**　给整个区间加 3，右半段的总和增加 3 还是 6？

![【模板】线段树 1 · 样例 1 的推演](assets/A24.svg)

根节点的和先变为 `18 + 4 × 3 = 30`。查询右半段时执行 `push`，两个子段各增加 6，右段得到 17，根的标记清零。

### C10　Shortest Routes II

城市间道路双向、长度为正，反复询问两城最短距离。

[C10 Shortest Routes II](C10_Shortest_Routes_II/题目.md) · [CSES 1672](https://cses.fi/problemset/task/1672/) · [题解](C10_Shortest_Routes_II/题解.md) · [C++](C10_Shortest_Routes_II/C10.cpp) · [放大原图](assets/C10.svg)

**调用**　`std::vector<long long>(n + 1, inf)、dist[i][k] + dist[k][j]`。双向道路写入两个方向，重边取短。把允许中转的城市放在最外层，逐轮更新距离表。

样例输入

```text
5 5 6
1 2 2
1 2 8
2 3 3
1 3 9
3 4 1
1 4
4 3
3 1
2 2
1 2
5 4
```

对应输出

```text
6
1
5
0
2
-1
```

**看图前先想**　允许从 2 中转后，城市 1 到 3 的距离是多少？

![Shortest Routes II · 样例 1 的推演](assets/C10.svg)

经 2 只要 2 + 3 = 5，短于直达的 9。再允许从 3 中转，到 4 的距离变为 5 + 1 = 6。

### C11　Single source shortest path, negative weights

从固定起点沿有向边到达指定点，区分有限最短路、不可达和无下界。

[C11 Single source shortest path, negative weights](C11_Single_source_shortest_path_negative_weights/题目.md) · [Kattis shortestpath3](https://open.kattis.com/problems/shortestpath3) · [题解](C11_Single_source_shortest_path_negative_weights/题解.md) · [C++](C11_Single_source_shortest_path_negative_weights/C11.cpp) · [放大原图](assets/C11.svg)

**调用**　`graph[e.from].push_back(e.to)、dist.swap(next)`。起点不可达的边不参与松弛。先按轮次求有限距离，再把负环影响沿出边传播到查询点。

样例输入

```text
8 7 8 1
1 2 3
2 3 -4
3 2 1
3 4 2
1 5 6
5 6 -2
7 7 -1
1
2
3
4
5
6
7
0
0 0 0 0
```

对应输出

```text
0
-Infinity
-Infinity
-Infinity
6
4
Impossible
Impossible
```

**看图前先想**　同样有负环，为什么问 4 和问 7 得到不同的答案？

![Single source shortest path, negative weights · 样例 1 的推演](assets/C11.svg)

从 1 能到达 2，绕 2 → 3 → 2 每圈减少 3，再从 3 走到 4，故答 `-Infinity`。从 1 到不了 7，故答 `Impossible`。

## 接口实验 · 插入邻居后引用是否还有效？

在 [C44 Adjacency List](C44_Adjacency_List/题目.md) 的样例 1 中，城市 2 的邻接表先后加入 4、1、3。假定第一次追加后 `size() == capacity() == 1`，立即保存 `int& first = graph[2][0];`。第二次追加后还能用它读第一个邻居吗？

**核对。** 不能。追加 1 需要重新分配存储，旧引用失效。保留下标 0，重新用 `graph[2][0]` 读取可得 4。再执行升序排序，位置 0 上的值会变成 1。下标表示位置，顺序改变后同一个位置不保证仍是同一个邻居。

[回到第 2 章推导依据](../../周末算法备考/01_标准库/02_数组与序列.md)

## 相邻题型与其他接口

- [A27 【模板】字典树 / Trie](../../P08_array/A27_字典树_Trie/题目.md)　第一层按字符直接查数组。更深处只保存实际出现的分支，新增节点后用下标定位，避免引用失效。 [array 用法与题型](../../P08_array/README.md)
- [A17 Knapsack 1](../动态规划/A17_Knapsack_1/题目.md)　容量倒序更新，读取的较小容量仍是上一轮的结果。 [vector 与动态规划 用法与题型](../动态规划/README.md)
- [A16 【模板】单源最短路径（标准版）](../../P03_queue/priority_queue/A16_单源最短路径（标准版）/题目.md)　费用放在 `pair` 的第一项。弹出记录后先比距离，跳过已经过期的旧值。 [priority_queue 用法与题型](../../P03_queue/priority_queue/README.md)

[02 序列与记录](../../周末算法备考/01_标准库/02_数组与序列.md) · [七章目录](../../周末算法备考/01_标准库/README.md) · [按题名找](../../周末算法备考/题库.md) · [图论与树](../../周末算法备考/图论.md) · [模拟卷](../../周末算法备考/03_模拟/README.md) · [仓库首页](../../README.md)
