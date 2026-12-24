# `std::priority_queue` 优先队列与堆

> **[priority_queue · 接口用法与配套题](priority_queue/README.md)**　先处理编号小的站，还是费用低的站？
>
> 道路有方向、耗时非负，求从源点 1 到每个顶点的最短距离。费用放在 `pair` 的第一项。弹出记录后先比距离，跳过已经过期的旧值。
>
> [A16 【模板】单源最短路径（标准版）](priority_queue/A16_单源最短路径（标准版）/题目.md)　[题解](priority_queue/A16_单源最短路径（标准版）/题解.md) · [C++](priority_queue/A16_单源最短路径（标准版）/A16.cpp) · [图解](priority_queue/assets/A16.svg) · [洛谷 P4779](https://www.luogu.com.cn/problem/P4779)
>
> 继续练　[Restricted Permutation](priority_queue/A21_Restricted_Permutation/题目.md) · [Flight Discount](priority_queue/M12_Flight_Discount/题目.md)

在待处理记录中反复挑出最小费用或最大分数，可以使用 `std::priority_queue`。查看堆顶为 O(1)。插入时，堆调整需要 O(log(N+1)) 次比较，默认底层 `vector` 扩容还可能搬移 N 项。对固定大小的整数，连续插入的单次均摊时间为 O(log(N+1))。

## 第一章：`std::priority_queue` 的底层逻辑与堆模型

`std::priority_queue` 定义在 `<queue>` 头文件中，它是一个**容器适配器**。

### 1.1 二叉堆 (Binary Heap) 驱动

其底层通常由 `std::vector` 作为存储载体，逻辑上则维护了一棵**完全二叉树**：

- **堆序**　默认大根堆的每个父节点都不小于它的子节点，兄弟之间无需排序。例如按层排列的 `[4,1,3,2]` 虽然根为最大值，但 1 小于子节点 2，仍不满足堆序。
- **复杂度：**
  - **插入 (`push`)**　堆调整比较次数 O(log(N+1))。底层还要追加元素，默认 `vector` 的单次尾插若遇到扩容，可能需要移动原有元素。
  - **删除堆顶 (`pop`)：** $O(\log N)$（下滤操作）。
  - **查看堆顶 (`top`)：** $O(1)$。
- **默认行为：** 默认是一个 **大顶堆 (Max-Heap)**，即 `top()` 返回的是当前队列中的最大值。

------

## 第二章：核心操作接口与 Kernel 风格示例

### 2.1 基础操作矩阵

在算法实现中，必须确保在调用 `top()` 或 `pop()` 之前容器非空。

```c++
#include <queue>
#include <vector>
#include <iostream>

void priority_queue_basic_demo()
{
    /* 1. 声明：默认大顶堆 */
    std::priority_queue<int> max_heap;

    /* 2. 入堆 */
    max_heap.push(10);
    max_heap.push(30);
    max_heap.push(20);

    /* 3. 访问与处理 */
    while (!max_heap.empty()) {
        /* 获取当前最大值 */
        int current_max = max_heap.top();

        if (current_max > 0) {
            std::cout << "Max element: " << current_max << std::endl;
        }

        /* 弹出堆顶。注意：不返回任何值 */
        max_heap.pop();
    }
}
```

------

## 第三章：自定义优先级（考试高频考点）

在算法题中，经常需要使用 **小顶堆 (Min-Heap)** 或针对自定义结构体进行排序。这是最容易在语法上出错的地方。

### 3.1 声明小顶堆

> **动手试试**　已经能开工的任务有多个时，如何得到字典序最小的方案？
>
> [A21 Restricted Permutation](priority_queue/A21_Restricted_Permutation/题目.md)　[题解](priority_queue/A21_Restricted_Permutation/题解.md) · [C++](priority_queue/A21_Restricted_Permutation/A21.cpp)

下面直接写出模板参数。比较器位于第三个位置，选 `std::greater<int>` 时需要同时写出第二个参数 `std::vector<int>`。若已有 `std::vector<int> v`，也可以用类模板实参推导写 `std::priority_queue pq(v.begin(), v.end(), std::greater<int>{});`。

```c++
#include <functional>
#include <queue>
#include <vector>

void min_heap_demo()
{
    /* 格式：priority_queue<类型, 底层容器, 比较准则> */
    std::priority_queue<int, std::vector<int>, std::greater<int>> min_heap;

    min_heap.push(30);
    min_heap.push(10);
    min_heap.push(20);

    /* 此时 top() 返回 10 */
}
```

### 3.2 自定义结构体优先级

对于内核任务调度等复杂场景，通常需要重载结构体的 `operator<`。

**关键逻辑**　默认比较器是 `std::less<T>`。在这个比较器下，若 `a < b` 为真，b 的优先级就更高。使用其他比较器时，按该比较器的规则确定优先级。

```c++
struct kernel_node {
    int priority_val;
    int task_id;

    // 这里用 const 成员函数，让两个只读节点也能比较。
    bool operator<(const kernel_node& other) const
    {
        /* 如果优先级数值相同，则比较 ID */
        if (priority_val == other.priority_val) {
            return task_id > other.task_id;
        }
        
        /* 默认大顶堆逻辑：数值小的排在后面 */
        return priority_val < other.priority_val;
    }
};
```

------

## 第四章：算法实战场景

### 4.1 贪心算法：Top-K 问题

[C37 数据流中的第 K 大元素](priority_queue/C37_数据流中的第K大元素/题目.md) · [力扣 703](https://leetcode.cn/problems/kth-largest-element-in-a-stream/) 要求每次加入一个数后都返回当前第 k 大的值。小顶堆最多保留 k 项，超过 k 项就删掉最小值。重复值分别占名次。堆满后，`top()` 正好读到第 k 大的值。共读入 N 个数耗时 O(N log(k+1))，额外空间 O(k)。

### 4.2 图论：Dijkstra 堆优化

> **动手试试**　同一个站点有两条费用不同的堆记录，如何识别过期项？
>
> [A16 【模板】单源最短路径（标准版）](priority_queue/A16_单源最短路径（标准版）/题目.md)　[题解](priority_queue/A16_单源最短路径（标准版）/题解.md) · [C++](priority_queue/A16_单源最短路径（标准版）/A16.cpp) · [图解](priority_queue/assets/A16.svg) · [洛谷 P4779](https://www.luogu.com.cn/problem/P4779)

非负权最短路中，小顶堆存放 `(距离, 节点编号)`。当一个节点的距离变小时，可以直接压入新记录，取出旧记录时再对照当前距离表。以下片段演示到达顶点 2 的费用先为 8，随后降至 3 的情况。完整的邻接表与松弛过程见 [A16 程序](priority_queue/A16_单源最短路径（标准版）/A16.cpp)。

```c++
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

void dijkstra_heap_logic()
{
    using State = std::pair<long long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    std::vector<long long> current_min_dist(3);
    current_min_dist[2] = 8;
    pq.emplace(8, 2);
    current_min_dist[2] = 3;
    pq.emplace(3, 2);

    while (!pq.empty()) {
        auto [dist, u] = pq.top();
        pq.pop();
        if (dist != current_min_dist[u]) {
            continue;
        }
        std::cout << u << ' ' << dist << '\n';
    }
}
```

调用后只输出一行 `2 3`。费用为 8 的记录弹出时，距离表已经记为 3，因此被跳过。

------

## 考前 Checklist：`std::priority_queue` 避坑指南

1. **[ ] `top()` 与 `pop()` 分离：** 永远记住 `pop()` 不返回值。
2. **[ ] 判空防御**　对空堆调用 `top()` 或 `pop()` 会引发未定义行为。访问前先确认非空。
3. **[ ] 比较器陷阱：** * `std::less` 对应 **大顶堆**（最大值在顶）。
   - `std::greater` 对应 **小顶堆**（最小值在顶）。
   - 在自定义 `operator<` 时，逻辑要与预期的优先级方向一致。
4. **[ ] 修改元素**　优先队列没有按键定位和修改任意元素的接口。若更新堆顶，先复制该值再弹出，修改副本后重新压入。A16 和 M12 只在距离严格变小时入堆，故能用当前距离排除旧记录。若通用任务的费用从 1 改到 2 又改回 1，只比较费用会处理两次。每次修改时递增该任务的版本号，把版本号随记录入堆，取出时只处理版本仍匹配的项。
5. **[ ] 性能开销：** 批量构建堆时，传入 `vector` 的迭代器区间构造堆 `std::priority_queue<int> pq(v.begin(), v.end())` 的复杂度是 $O(N)$，而逐个 `push` 是 $O(N \log N)$。
