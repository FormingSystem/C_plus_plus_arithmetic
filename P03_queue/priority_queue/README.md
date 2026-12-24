# priority_queue · 用法与题型

[仓库首页](../../README.md) › [七章目录](../../周末算法备考/01_标准库/README.md) › [05 栈、队列与堆](../../周末算法备考/01_标准库/05_栈队列与堆.md) · [同组接口](../README.md) · [接口详解](../priority_queue.md)

**本节路线**　堆顶选择与固定名次 → 维护多个可选来源 → 带权图里筛掉旧状态。先看接口的返回值，再用题目条件决定保存什么。

## 接口起步

下面的 C++20 程序可以单独运行。数据已写在程序里，先预测输出，再与下方结果核对。

```cpp
#include <iostream>
#include <queue>
#include <vector>
#include <functional>

int main() {
    std::priority_queue<int, std::vector<int>, std::greater<int>> h;
    h.push(6); h.push(1); h.push(3);
    int x = h.top(); h.pop();
    std::cout << x + h.top();
}
```

**程序输出**　`4`

打印 `4`。`greater` 使小值先出堆。换成默认大根堆会取 6 和 3，第一步费用升到 9。对应练习是 [C36 【NOIP 2004 提高组】 合并果子](C36_合并果子/题目.md)。

## 先处理编号小的站，还是费用低的站？

头文件　`<queue>`、`<vector>`、`<functional>`、`<utility>`。下面的片段放在 `main` 内，先预测最后一行执行后的值。

```cpp
using State = std::pair<long long, int>;
std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
pq.emplace(10, 1);
pq.emplace(2, 3);
auto [cost, station] = pq.top();
pq.pop();
```

先取出 (2,3)。pair 首项是费用，费用相同时再比站号。若交换字段，站 1 就会先出堆。

默认是大根堆。`top()` 只读取，O(1)，先复制再 `pop()`。读取或弹出空堆的行为未定义。插入和弹出的堆调整 O(log n)。没有按键降价接口，最短路中压入新记录并跳过旧值。

## 调用后发生了什么

只有代价最低或编号最小的候选有资格先被处理时，用小根堆。

下表用简写展示关键操作。点题号看题面，点「源码」查看完整参数和变量定义。

| 调用或表达式 | 返回值、状态变化与使用条件 | 应用 |
|---|---|---|
| `pq.emplace(cost,v)` | 用参数构造记录后调整堆，无返回值。发现更短距离时插入新记录。 | [A16 【模板】单源最短路径（标准版）](A16_单源最短路径（标准版）/题目.md) · [源码](A16_单源最短路径（标准版）/A16.cpp) |
| `pq.top()` | 取最小费用记录的常量引用，非空时先复制再 pop。比较当前距离以跳过过期记录。 | [A16 【模板】单源最短路径（标准版）](A16_单源最短路径（标准版）/题目.md) · [源码](A16_单源最短路径（标准版）/A16.cpp) |
| `ready.push(v)` | 先将所有初始入度为零的任务入堆。之后每删除一条依赖，若后继入度刚降到 0，再将它入堆。push 和 pop 都无返回值。 | [A21 Restricted Permutation](A21_Restricted_Permutation/题目.md) · [源码](A21_Restricted_Permutation/A21.cpp) |

## 题型归纳

**每次拿走的是全局最小值，还是前 k 大里的最小值？**

依次来 `4 9 2 7`，要保留前两大。小根堆满后，2 被淘汰，7 替换 4，留下 7 和 9，堆顶 7 正是第二大。改成合并果子时，要拿全局最小的两堆，不能只留两项。改成最短路，入堆的是暂定费用，弹出后还需核对它是否已被改小。

| 顺序 | 题目要求 | 关键调用 | 题面与答案 |
|---|---|---|---|
| 基础 | 任选两堆合并，费用等于两堆之和，求最小总费用。 | `heap.top()、heap.pop()、heap.push(a + b)` | [C36 【NOIP 2004 提高组】 合并果子](C36_合并果子/题目.md) · [题解](C36_合并果子/题解.md) |
| 基础 | 给出初始数组，每次加入一个新值后返回当前第 k 大。 | `best.push(x)、best.pop()、best.top()` | [C37 数据流中的第 K 大元素](C37_数据流中的第K大元素/题目.md) · [题解](C37_数据流中的第K大元素/题解.md) |
| 进阶 | 将 k 条升序链表合成一条有序链表，保留全部结点。 | `heap.top()、heap.pop()、heap.push(p->next)` | [C38 合并 K 个升序链表](C38_合并K个升序链表/题目.md) · [题解](C38_合并K个升序链表/题解.md) |
| 进阶 | 任务有先后依赖，求字典序最小的合法顺序。 | `ready.top()、ready.push(v)` | [A21 Restricted Permutation](A21_Restricted_Permutation/题目.md) · [题解](A21_Restricted_Permutation/题解.md) |
| 综合 | 所有点都能从源点 1 到达，求非负权有向图中的单源最短距离。 | `heap.top()、heap.emplace(dist[v], v)` | [A16 【模板】单源最短路径（标准版）](A16_单源最短路径（标准版）/题目.md) · [题解](A16_单源最短路径（标准版）/题解.md) |
| 综合 | 航线票价为正，一次半价向下取整，求从 1 到 n 的最低总票价。 | `pq.emplace(cost, v, used)、pq.top()` | [M12 Flight Discount](M12_Flight_Discount/题目.md) · [题解](M12_Flight_Discount/题解.md) |

**练习方法**　先遮住对应输出手算。只看题面写完程序，再打开题解检查状态变化。仓库根目录运行 `python 周末算法备考/自测.py C36`，替换末尾题号即可换题。

## 基础例题 · 堆顶选择与固定名次

### C36　【NOIP 2004 提高组】 合并果子

任选两堆合并，费用等于两堆之和，求最小总费用。

[C36 【NOIP 2004 提高组】 合并果子](C36_合并果子/题目.md)　[题解](C36_合并果子/题解.md) · [C++](C36_合并果子/C36.cpp) · [洛谷 P1090](https://www.luogu.com.cn/problem/P1090)

**调用**　`heap.top()、heap.pop()、heap.push(a + b)`。最轻两堆可以放在最深的一对兄弟位置，合并后放回小根堆。

样例输入

```text
4
1 2 4 8
```

对应输出

```text
25
```

**易错点**　若只允许合并相邻两堆，全局最小的两堆未必可选。

### C37　数据流中的第 K 大元素

给出初始数组，每次加入一个新值后返回当前第 k 大。

[C37 数据流中的第 K 大元素](C37_数据流中的第K大元素/题目.md)　[题解](C37_数据流中的第K大元素/题解.md) · [C++](C37_数据流中的第K大元素/C37.cpp) · [力扣 703](https://leetcode.cn/problems/kth-largest-element-in-a-stream/)

**调用**　`best.push(x)、best.pop()、best.top()`。小根堆最多保留 k 项。构造时可以只有 k−1 个值，第一次 add 后一定有足够的元素。

样例输入

```text
2 2 4
-1 4
4 2 6 5
```

对应输出

```text
4
4
4
5
```

**易错点**　重复值分别占据名次。堆顶只读不删，不能让一次查询影响下一次结果。

## 进阶例题 · 维护多个可选来源

### C38　合并 K 个升序链表

将 k 条升序链表合成一条有序链表，保留全部结点。

[C38 合并 K 个升序链表](C38_合并K个升序链表/题目.md)　[题解](C38_合并K个升序链表/题解.md) · [C++](C38_合并K个升序链表/C38.cpp) · [力扣 23](https://leetcode.cn/problems/merge-k-sorted-lists/)

**调用**　`heap.top()、heap.pop()、heap.push(p->next)`。小根堆只存各条链表当前的首结点。弹出最小项后，补入同一条链的后继。

样例输入

```text
4
3 1 4 9
0
3 1 2 7
2 -3 8
```

对应输出

```text
-3 1 1 2 4 7 8 9
```

**易错点**　空表不能读首项，数值相同也要按来源分别推进。

### A21　Restricted Permutation

任务有先后依赖，求字典序最小的合法顺序。

[A21 Restricted Permutation](A21_Restricted_Permutation/题目.md)　[题解](A21_Restricted_Permutation/题解.md) · [C++](A21_Restricted_Permutation/A21.cpp) · [AtCoder ABC223 D](https://atcoder.jp/contests/abc223/tasks/abc223_d?lang=en)

**调用**　`ready.top()、ready.push(v)`。只把入度为零的点放入小根堆。取出的总数不足n说明存在环。

样例输入

```text
5 4
1 2
2 4
1 4
3 4
```

对应输出

```text
1 2 3 4 5
```

## 综合例题 · 带权图里筛掉旧状态

### A16　【模板】单源最短路径（标准版）

所有点都能从源点 1 到达，求非负权有向图中的单源最短距离。

[A16 【模板】单源最短路径（标准版）](A16_单源最短路径（标准版）/题目.md)　[题解](A16_单源最短路径（标准版）/题解.md) · [C++](A16_单源最短路径（标准版）/A16.cpp) · [放大原图](assets/A16.svg) · [洛谷 P4779](https://www.luogu.com.cn/problem/P4779)

**调用**　`heap.top()、heap.emplace(dist[v], v)`。费用放在 `pair` 的第一项。弹出记录后先比距离，跳过已经过期的旧值。

样例输入

```text
5 6 1
1 2 8
1 3 2
3 2 1
2 4 0
3 4 7
4 5 1
```

对应输出

```text
0 3 2 3 4
```

**看图前先想**　先发现的费用 8 为什么不能成为到 2 的最终答案？

![Dijkstra 单源最短路 · 样例推演](assets/A16.svg)

经过 3 只花 2 + 1 = 3。费用 8 的旧记录仍在堆中，弹出时需要跳过。

### M12　Flight Discount

航线票价为正，一次半价向下取整，求从 1 到 n 的最低总票价。

[M12 Flight Discount](M12_Flight_Discount/题目.md)　[题解](M12_Flight_Discount/题解.md) · [C++](M12_Flight_Discount/M12.cpp) · [CSES 1195](https://cses.fi/problemset/task/1195/)

**调用**　`pq.emplace(cost, v, used)、pq.top()`。堆中记录费用、城市和用券状态。所有票价为正且终点可达，最优路线一定用券。

样例输入

```text
4 4
1 2 4
2 4 4
1 3 1
3 4 8
```

对应输出

```text
5
```

## 原题复验 · 堆顶的值能否直接作为答案

[A16](A16_单源最短路径（标准版）/题目.md) 的样例 1 中，旧记录 `(8,2)` 仍会被弹出。此时能否据此把顶点 2 的答案写为 8？

**核对**　不能，当前 `dist[2]` 已经是 3，先跳过过期记录。再看 [C37](C37_数据流中的第K大元素/题目.md) 的样例 1，两个 4 都在有效范围内，重复值仍应分别保留。

## 相邻题型与其他接口

- [C51 Room Allocation](../../P12_tuple/C51_Room_Allocation/题目.md)　用三元组排事件，用最小堆取空闲房号。同一天先分配房间，再处理离店。

- [A22 【模板】最小生成树](../../P12_tuple/A22_最小生成树/题目.md)　把费用放在三元组首位，排序后用并查集拒绝形成环的边。 [tuple 用法与题型](../../P12_tuple/README.md)
- [A14 二进制矩阵中的最短路径](../queue/A14_二进制矩阵中的最短路径/题目.md)　坐标入队时写距离。先把队首坐标拷贝出来，再弹出。 [queue 用法与题型](../queue/README.md)

[05 栈、队列与堆](../../周末算法备考/01_标准库/05_栈队列与堆.md) · [七章目录](../../周末算法备考/01_标准库/README.md) · [按题名找](../../周末算法备考/题库.md) · [图论与树](../../周末算法备考/图论.md) · [模拟卷](../../周末算法备考/03_模拟/README.md) · [仓库首页](../../README.md)
