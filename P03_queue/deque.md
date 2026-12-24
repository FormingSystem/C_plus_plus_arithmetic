# `std::deque` 双端队列与单调队列

> **[deque · 接口用法与配套题](deque/README.md)**　队头和队尾分别应该淘汰谁？
>
> 求每个长度为 k 的连续窗口的最大值。从队头删除过期下标，从队尾删除值小于或等于新值的候选。值相等时，新下标更晚过期。
>
> [A12 滑动窗口最大值](deque/A12_滑动窗口最大值/题目.md)　[题解](deque/A12_滑动窗口最大值/题解.md) · [C++](deque/A12_滑动窗口最大值/A12.cpp) · [图解](deque/assets/A12.svg) · [力扣 239](https://leetcode.cn/problems/sliding-window-maximum/)
>
> 继续练　[到达角落需要移除障碍物的最小数目](deque/A36_到达角落需要移除障碍物的最小数目/题目.md) · [和至少为 K 的最短子数组](deque/M11_和至少为K的最短子数组/题目.md)

`std::deque`（双端队列）是一个非常独特的“混合型”容器。它既拥有 `vector` 的随机访问能力，又具备类似 `list` 的两端高效操作性能。

我们将严格按照 **Kernel 代码风格**、**snake_case 命名规范**。

------

## 第一章：`std::deque` 的底层内存架构

`deque` 支持常数时间的随机访问，但标准不保证全部元素连续存储。下面以常见的分段实现解释两端增长和迭代器失效。

### 1.1 中控器与缓冲区 (Map & Buffers)

这种实现把元素分散放在若干个固定大小的连续缓冲区（Buffer）内，另用一张指针表（Map）记录各缓冲区的位置。

- **随机访问原理：** 当你访问 `dq[i]` 时，迭代器会先计算该索引落在哪个 Buffer，再计算在该 Buffer 内的偏移量。
- **两端增长：** 空间不足时可以增加缓冲区，指针表本身也可能需要调整。已有元素可以留在原地，依赖旧指针表的迭代器却不能继续使用。

### 1.2 性能特性总结

- **头尾操作：** `push_front` / `pop_front` 和 `push_back` / `pop_back` 均为常数时间 $O(1)$。
- **随机访问：** `operator[]` 为 $O(1)$，但由于需要二次寻址，常数开销略高于 `vector`。
- **迭代器：** 属于 **Random Access Iterator**，支持 `it + n` 等操作。

------

## 第二章：核心接口与 Kernel 风格示例

### 2.1 基础增删与访问

> **动手试试**　免费边和收费边分别往哪一端排？
>
> [A36 到达角落需要移除障碍物的最小数目](deque/A36_到达角落需要移除障碍物的最小数目/题目.md)　[题解](deque/A36_到达角落需要移除障碍物的最小数目/题解.md) · [C++](deque/A36_到达角落需要移除障碍物的最小数目/A36.cpp) · [图解](deque/assets/A36.svg)

`deque` 与 `list` 都支持常数时间的两端增删。若还要用下标直接读取中间元素，可以选 `deque`。

```c++
#include <deque>
#include <iostream>

void deque_basic_demo()
{
    std::deque<int> dq;

    /* 1. 两端高效插入 */
    dq.push_back(100);
    dq.push_front(200);

    /* 2. 元素访问 */
    if (!dq.empty()) {
        /* 使用 front/back 访问两端 */
        int head_val = dq.front();
        int tail_val = dq.back();
        
        /* 使用下标随机访问 */
        int mid_val = dq[dq.size() / 2];
    }

    /* 3. 边界安全弹出 */
    if (dq.size() >= 2) {
        dq.pop_front();
        dq.pop_back();
    }
}
```

### 2.2 内存管理：`shrink_to_fit`

`shrink_to_fit()` 向实现提出减少多余存储的请求，标准不保证一定释放内存。如果发生重分配，原引用、指针和迭代器会失效。收缩后重新取得需要的位置，非空时再访问 `dq.front()`。

```c++
#include <deque>

void deque_memory_management() {
    std::deque<int> dq(1000, 42);
    
    dq.erase(dq.begin(), dq.begin() + 500);

    /* 请求释放多余存储 */
    dq.shrink_to_fit();
}
```

------

## 第三章：算法考试高频场景：单调队列

> **动手试试**　两个相同的最大值先后出现，哪个下标可以先淘汰？
>
> [A12 滑动窗口最大值](deque/A12_滑动窗口最大值/题目.md)　[题解](deque/A12_滑动窗口最大值/题解.md) · [C++](deque/A12_滑动窗口最大值/A12.cpp) · [图解](deque/assets/A12.svg) · [力扣 239](https://leetcode.cn/problems/sliding-window-maximum/)

`std::deque` 最经典的算法应用是实现**单调队列**，用于解决“滑动窗口最大/最小值”问题。

```c++
#include <vector>
#include <deque>

/* 前提为 1 <= k <= nums.size()，且数组长度能用 int 表示。 */
std::vector<int> max_sliding_window(const std::vector<int>& nums, int k) {
    std::deque<int> dq; // 保存下标，对应数值从队头到队尾非递增
    std::vector<int> res;

    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        /* 1. 弹出离开窗口的下标 */
        if (!dq.empty() && dq.front() <= i - k) {
            dq.pop_front();
        }

        /* 2. 保持单调性：新元素比队尾大，则队尾永无出头之日，弹出 */
        while (!dq.empty() && nums[dq.back()] < nums[i]) {
            dq.pop_back();
        }

        dq.push_back(i);

        /* 3. 窗口形成后记录答案 */
        if (i >= k - 1) {
            res.push_back(nums[dq.front()]);
        }
    }

    return res;
}
```

这里用 `<`，相同的值会保留多个下标。以 `9 9 1`、窗口宽度 2 为例，前两项入队后保留 `[0,1]`。配套的 [A12 程序](deque/A12_滑动窗口最大值/A12.cpp) 用 `<=`，保留到期更晚的 `[1]`。两种做法都输出 `9 9`，若还需要最早的最大值下标，就要保留相等的旧项。

------

## 第四章：容器对比与选型指南

| **特性**       | **std::vector**    | **std::deque**          | **std::list**       |
| -------------- | ------------------ | ----------------------- | ------------------- |
| **内存分布**   | 单一连续           | 分段连续                | 离散节点            |
| **随机访问**   | 极快 ($O(1)$)      | 快 ($O(1)$)             | 不支持 ($O(N)$)     |
| **头部插入**   | 慢 ($O(N)$)        | **极快 ($O(1)$)**       | 极快 ($O(1)$)       |
| **尾部插入**   | 极快 (均摊 $O(1)$) | **极快 ($O(1)$)**       | 极快 ($O(1)$)       |
| **插入后的迭代器** | 重分配时全部失效，否则插入位置及其后的迭代器失效 | 两端插入使全部迭代器失效，原有元素的引用仍有效 | 原有迭代器仍有效 |

> **内核建议：** 除非你需要频繁在头部插入，或者你的数据量巨大且不希望出现 `vector` 扩容时的长暂停，否则默认优先选择 `vector`。

------

## 考前 Checklist：`std::deque` 避坑指南

1. **[ ] 迭代器失效**　在任一端插入会使全部迭代器失效，已有元素的引用仍有效。例如在非空的 `deque<int> dq` 上先保存 `auto it = dq.begin()` 和 `int& x = dq.front()`，执行 `dq.push_back(7)` 后仍能读 x，不能再用旧 it。中间插入或删除会让迭代器和引用都失效。两端删除后不要再访问被删元素，删除末项还会使旧的 `end()` 失效。
2. **[ ] 排序性能**　`std::sort` 需要随机访问迭代器，`deque` 和 `vector` 均满足。二者排序所需的实际时间受实现和输入影响，没有统一的倍数关系。
3. **[ ] 内存布局：** 记住 `deque` 并没有 `capacity()` 接口，只有 `size()`。它不保证所有元素在物理地址上是连续的（不要尝试用 `&dq[0]` 获取整块数组指针）。
4. **[ ] BFS 默认容器：** `std::queue` 的底层就是 `deque`。
