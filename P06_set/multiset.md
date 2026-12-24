# `std::multiset` 重复元素与有序查询

> **[multiset · 接口用法与配套题](multiset/README.md)**　窗口滑出一个 5，另一个 5 还能保留吗？
>
> 每次输出窗口中位数，偶数项取两个中间数的平均值。用两个可重复集合维护较小一半和较大一半。传入迭代器，只删一个副本。
>
> [M10 滑动窗口中位数](multiset/M10_滑动窗口中位数/题目.md)　[题解](multiset/M10_滑动窗口中位数/题解.md) · [C++](multiset/M10_滑动窗口中位数/M10.cpp) · [图解](multiset/assets/M10.svg)

`std::multiset` 是处理 **动态有序序列** 且允许 **重复元素** 的核心容器。它在处理如“滑动窗口中位数”、“动态维护有序集”等问题时具有不可替代性。

我们将严格遵循 **Kernel 代码风格** 与 **深度学习协议** 进行拆解。

---

## 第一章：`std::multiset` 底层逻辑与内存模型

`std::multiset` 定义在 `<set>` 头文件中。

### 1.1 红黑树与等值节点

与 `std::set` 一样，`std::multiset` 的底层通常是**红黑树（Red-Black Tree）**。

* **逻辑演进：** 在 `std::set` 中，插入操作会先检查键是否存在；而在 `std::multiset` 中，逻辑演变为允许在树中插入具有相同键值的节点。
* **等价键顺序**　若比较器双向比较都为假，两个键等价。逐条无提示调用 `insert(value)` 或 `emplace(...)` 时，新元素排在已有等价元素之后。带位置提示的插入可能改变新元素的落点。
* **复杂度**　无提示单项插入和 `find` 均为 $O(\log N)$。已有有效迭代器时，`erase(it)` 摊还 $O(1)$。若有 $K$ 个匹配项，`erase(key)` 的成本为 $O(\log N + K)$。

### 1.2 迭代器行为

* **双向迭代器：** 支持 `++it` 和 `--it`，但不支持 `it + n`（非随机访问）。
* **有序性**　默认按非降序遍历，允许相邻元素相等。

---

## 第二章：核心接口的“差异化”行为

这是考试中最容易失分的地方，因为 `multiset` 的某些接口行为与 `set` 有显著区别。

### 2.1 插入接口 (Insert)

即使键已存在，单条 `ms.insert(value)` 仍会插入一份。正常返回时得到指向新元素的迭代器。

```cpp
#include <set>

void insert_demo() {
    std::multiset<int> ms;

    /* 插入重复元素 */
    auto it1 = ms.insert(10);
    auto it2 = ms.insert(10);

    if (ms.size() == 2 && it1 != it2) {
        /* 逻辑成立，容器内有两个 10 */
    }
}

```

### 2.2 删除接口的坑 (Erase)

> **动手试试**　首窗有两个 5，怎样只移除离开的那一个？
>
> [M10 滑动窗口中位数](multiset/M10_滑动窗口中位数/题目.md)　[题解](multiset/M10_滑动窗口中位数/题解.md) · [C++](multiset/M10_滑动窗口中位数/M10.cpp) · [图解](multiset/assets/M10.svg)

比较两种常见的 `erase` 调用。两份容器都从 `{1, 2, 2, 2, 3}` 开始。

```cpp
#include <set>

void erase_trap() {
    std::multiset<int> ms = {1, 2, 2, 2, 3};
    auto all = ms;

    /* A 按值删除三份 2，all 剩下 {1, 3} */
    [[maybe_unused]] auto removed = all.erase(2);

    /* B 只删一份 2，ms 剩下 {1, 2, 2, 3} */
    auto it = ms.find(2);
    if (it != ms.end()) {
        ms.erase(it);
    }
}

```

---

## 第三章：区间查询接口 (Range Operations)

由于存在重复元素，查询单个值往往演变为查询一个**区间**。

### 3.1 `equal_range` 接口

这是 `multiset` 的精华接口，它一次性返回 `lower_bound` 和 `upper_bound`。

未命中时两端相等，但不一定是 `end()`。例如在 `{1, 3}` 中找 `2`，两个迭代器都指向 `3`，循环一次也不执行。

```cpp
#include <set>

void range_demo() {
    std::multiset<int> ms = {1, 2, 2, 2, 3};

    /* 获取所有值为 2 的区间 [first, second) */
    auto range = ms.equal_range(2);

    /* 遍历所有重复的 2 */
    for (auto it = range.first; it != range.second; ++it) {
        [[maybe_unused]] int val = *it;
        // 处理逻辑
    }
}
```

### 3.2 计数接口 (Count)

在 `std::set` 中 `count` 只有 `0` 或 `1`。在 `multiset` 中，`count(key)` 返回按比较器判断与该键等价的元素总数。

* **复杂度注意**　`count(key)` 需要 $O(\log N + K)$。`equal_range` 只定位两端需 $O(\log N)$，再用 `std::distance` 数出这段的长度仍需 $O(K)$。只问是否存在时，C++20 的 `ms.contains(key)` 用时 $O(\log N)$。要删一份就用 `ms.find(key)` 获取位置，先检查返回值。

---

## 第四章：算法实战场景

### 4.1 动态维护中位数 (Sliding Window Median)

> **动手试试**　窗口长度为偶数时，两个集合各保留几项？如何避免求平均时加法溢出？
>
> [M10 滑动窗口中位数](multiset/M10_滑动窗口中位数/题目.md)　[题解](multiset/M10_滑动窗口中位数/题解.md) · [C++](multiset/M10_滑动窗口中位数/M10.cpp) · [图解](multiset/assets/M10.svg)

下面只演示窗口移出旧值这一步。对单个 `multiset` 从头走到中位数要线性移动迭代器。M10 用两个 `multiset` 分别存较小和较大的一半，较小一半的元素数与另一半相等或多 1，且较小一半的任一项都不大于另一半的任一项。窗口仅有一个 5 时，较大一半为空，不能解引用它的 `begin()`。奇数窗口取较小一半的最大值。偶数窗口再取较大一半的最小值，先把其中一个数转成 `double`，再相加并除以 2。

```cpp
#include <set>

/* 模拟滑动窗口删除最左侧过期元素 */
void sliding_window_maintenance(std::multiset<int>& ms, int outdated_val) {
    /* 这里只有旧值，先用 find 定位现存的一份 */
    /* 如果直接 ms.erase(outdated_val)，会把窗口内所有等于该值的数都删掉 */
    auto it = ms.find(outdated_val);
    
    if (it != ms.end()) {
        ms.erase(it);
    }
}

```

---

## 第五章：`std::set` vs `std::multiset` 对照表

| 特性                | `std::set`             | `std::multiset`      |
| ------------------- | ---------------------- | -------------------- |
| **重复键**          | 不允许                 | 允许                 |
| **`insert(value)` 返回值** | `pair<iterator, bool>` | `iterator`           |
| **`erase(val)`**    | 删除 0 或 1 个元素     | 删除 **所有** 匹配项 |
| **`count(val)`**    | 返回 0 或 1            | 返回实际频数 $K$     |
| **主要用途**        | 去重、存在性检查       | 排序、动态维护频数   |

---

## 考前 Checklist：`std::multiset` 避坑指南

1. **[ ] 误删风险**　`ms.erase(val)` 删除全部匹配项。只删一份时写 `if (auto it = ms.find(val); it != ms.end()) ms.erase(it);`。
2. **[ ] 查找性能**　`ms.find(val)` 按比较器判等价，用时 $O(\log N)$。`std::find` 逐项用 `==` 比较，最坏需 $O(N)$，自定义比较器下两者的匹配条件也可能不同。
3. **[ ] 迭代器失效**　普通迭代器和引用仅在所指元素被删除时失效。反向迭代器还要看 `base()`。例如 `ms={1,2}`，`auto r = std::next(ms.rbegin());` 读到 1，但 `r.base()` 指向 2。删去 2 后不要再使用 r，重新取 `ms.rbegin()` 可读到 1。`std::next` 需要 `<iterator>`。连续删除时可写 `it = ms.erase(it)`，再判断 `it != ms.end()`。
4. **[ ] 极值查询**　默认升序且非空时，用 `*ms.begin()` 取最小值、`*ms.rbegin()` 取最大值，均为摊还常数时间。

