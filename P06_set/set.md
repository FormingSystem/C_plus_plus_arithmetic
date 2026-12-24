# `std::set` 有序集合与边界查询

> **[set · 接口用法与配套题](set/README.md)**　如何在一次插入中判断是否重复？
>
> 从左向右读小写英文字母，第一次遇到 `seen.insert(ch).second` 为假时，当前字母就是答案。原题保证至少有一个字母重复。
>
> [M01 第一个出现两次的字母](set/M01_第一个出现两次的字母/题目.md)　[题解](set/M01_第一个出现两次的字母/题解.md) · [C++](set/M01_第一个出现两次的字母/M01.cpp) · [图解](set/assets/M01.svg)

针对 `std::set` 的复习，我们将延续“深度学习协议”，从底层红黑树逻辑到考试高频的边界搜索接口进行全维拆解，并严格遵守 **Kernel 代码风格**。

------

## 第一章：`std::set` 的底层逻辑与内存模型

`std::set` 是一个关联容器，其内部存储的数据是**唯一且有序**的。

### 1.1 红黑树 (Red-Black Tree) 驱动

与 Linux 内核中的 `rbtree` 逻辑一致，`std::set` 的底层实现通常是**红黑树**。这意味着：

- **自平衡性：** 插入或删除元素后，树会通过旋转和重新着色来保持平衡。
- **时间复杂度**　`find(key)`、无提示单项插入、`erase(key)` 均为 $O(\log N)$。已知有效位置时，`erase(it)` 摊还 $O(1)$。
- **内存分布：** 节点在内存中是 **非连续分布** 的，通过指针连接。

### 1.2 核心约束

- **只读性**　不能通过迭代器改写键。可以先删除再插入新值，也可以在 C++20 中用 `extract` 取出节点，确认非空后修改其 `value()` 并重新插入。

例如 `std::set<int> s{1,2};`，把 1 改为 2 时会碰到已有键。无提示插入节点要检查返回结果。若直接忽略返回值，失败时返回的节点会随临时对象销毁。

```cpp
#include <set>
#include <utility>

void rename_key(std::set<int>& s, int from, int to) {
    auto node = s.extract(from);
    if (node.empty()) return;
    node.value() = to;
    auto result = s.insert(std::move(node));
    if (!result.inserted) {
        result.node.value() = from;
        s.insert(std::move(result.node));
    }
}
```

调用 `rename_key(s, 1, 2)` 时，首次插入失败，`result.node` 仍持有节点，改回旧键后集合恢复为 `{1,2}`。
- **唯一性**　若 `comp(a, b)` 和 `comp(b, a)` 都为假，两个键等价，集合只保留一份。若要保留重复记录，可用 `std::multiset`。

------

## 第二章：核心操作接口

### 2.1 插入与构造

> **动手试试**　字符串 `abba` 中，最早出现和最早出现第二次分别是哪一个字母？
>
> [M01 第一个出现两次的字母](set/M01_第一个出现两次的字母/题目.md)　[题解](set/M01_第一个出现两次的字母/题解.md) · [C++](set/M01_第一个出现两次的字母/M01.cpp) · [图解](set/assets/M01.svg)

在考试中，`insert` 的返回值常被忽略，但它是判断插入是否成功的关键。

```c++
#include <set>
#include <iostream>

void set_init_demo() {
    std::set<int> s;

    /* 1. 基础插入 */
    auto result = s.insert(10);
    
    /* insert() 返回 pair<iterator, bool> */
    if (result.second) {
        std::cout << "Insert successful" << std::endl;
    } else {
        std::cout << "Element already exists" << std::endl;
    }

    /* 2. 初始化列表构造 */
    std::set<int> s2 = {3, 1, 4, 1, 5}; // 自动去重并排序为 {1, 3, 4, 5}
}
```

### 2.2 元素查询与计数

对 `std::set<int> s{2, 2, 5};`，要回答的问题决定返回值的类型。以下三个接口都按比较器判断键是否等价。

| 想知道什么 | 调用和结果 | 何时选 |
|---|---|---|
| 有没有 2 | `s.contains(2)` 返回 `true` | C++20 的只读查询，适合 [C27 两个数组的交集](set/C27_两个数组的交集/题目.md) |
| 2 在哪里 | `s.find(2)` 返回指向 2 的迭代器 | 后续要访问或删除，未命中时先排除 `s.end()` |
| 有几份 2 | `s.count(2)` 返回整数 1 | `set` 只保留一个等价键，用 `multiset` 保存这批输入时才会得到 2 |

```c++
#include <iostream>
#include <set>

void search_demo(std::set<int>& s) {
    /* 1. 使用 find 查找迭代器 */
    auto it = s.find(42);
    if (it != s.end()) {
        std::cout << "Element found: " << *it << std::endl;
    }

    /* 2. 只判断是否存在 */
    if (s.contains(10)) {
        std::cout << "10 exists in set" << std::endl;
    }
}
```

------

## 第三章：进阶查询：边界探测 (Binary Search)

这是算法考试中最常涉及的部分。`lower_bound` 和 `upper_bound` 利用红黑树的有序性实现二分搜索。

### 3.1 接口语义对照

下表采用默认升序。若没有符合条件的元素，返回 `end()`，不能解引用。若改用 `std::greater<int>` 降序排列，`lower_bound(x)` 找首个 $\le x$，`upper_bound(x)` 找首个 $< x$。

| **接口**           | **含义**                               | **数学表示** |
| ------------------ | -------------------------------------- | ------------ |
| `s.lower_bound(x)` | 返回第一个 **大于或等于** $x$ 的迭代器 | $\ge x$      |
| `s.upper_bound(x)` | 返回第一个 **严格大于** $x$ 的迭代器   | $> x$        |

```c++
#include <iostream>
#include <set>

void bound_demo() {
    std::set<int> s = {10, 20, 30, 40};

    /* 查找第一个 >= 25 的元素 */
    auto it_low = s.lower_bound(25); 
    if (it_low != s.end()) {
        std::cout << *it_low << std::endl; /* 输出 30 */
    }

    /* 查找第一个 > 20 的元素 */
    auto it_up = s.upper_bound(20);
    if (it_up != s.end()) {
        std::cout << *it_up << std::endl; /* 输出 30 */
    }
}
```

------

## 第四章：自定义排序准则 (Custom Comparator)

默认情况下，`std::set` 使用 `std::less<T>`（升序排列）。在考试中，可能需要实现降序或针对结构体的复杂排序。

### 4.1 降序排列

```c++
#include <functional>
#include <set>

/* 使用内建仿函数实现降序 */
std::set<int, std::greater<int>> desc_set;
```

### 4.2 结构体排序规则

这里把规则写进 `Task::operator<`，也可另写比较器 `Compare`，再使用 `std::set<Task, Compare>`。比较器必须满足严格弱序。若只比较优先级，优先级相同的任务即使编号不同也只能插入一个。

```c++
#include <set>

struct Task {
    int priority;
    int id;

    /* 默认比较器按这里定义的顺序排列任务 */
    bool operator<(const Task& other) const
    {
        if (priority != other.priority) {
            return priority > other.priority; // 优先级高的排在前面
        }
        return id < other.id;
    }
};

void custom_struct_demo()
{
    std::set<Task> task_list;
    task_list.insert({10, 101});
}
```

------

## 第五章：算法实战：集合论操作

`<algorithm>` 中的集合操作要求两个输入区间都按算法使用的同一比较规则有序。下例的两个 `std::set<int>` 均按默认升序排列。若两者均按降序排列，调用算法时也要在输出迭代器后传入 `std::greater<int>{}`。

| **算法**                | **功能** |
| ----------------------- | -------- |
| `std::set_intersection` | 求交集   |
| `std::set_union`        | 求并集   |
| `std::set_difference`   | 求差集   |

```c++
#include <set>

#include <algorithm>
#include <vector>
#include <iterator>

void set_algo_demo() {
    std::set<int> s1 = {1, 2, 3};
    std::set<int> s2 = {2, 3, 4};
    std::vector<int> res;

    /* 求交集 */
    std::set_intersection(s1.begin(), s1.end(),
                          s2.begin(), s2.end(),
                          std::back_inserter(res));
    /* res 变为 {2, 3} */
}
```

------

## 考前 Checklist：`std::set` 避坑指南

1. **[ ] 边界查找**　优先用成员函数。若写泛型版本，传入与集合一致的比较器。降序 `{3,1}` 查 2 时，`s.lower_bound(2)` 指向 1，默认升序比较不满足分区前提。`std::lower_bound(s.begin(), s.end(), val, s.key_comp())` 只比较 $O(\log N)$ 次，但双向迭代器可能移动 $O(N)$ 步。成员 `s.lower_bound(val)` 用时 $O(\log N)$。
2. **[ ] 迭代器失效**　`erase` 只使指向被删元素的普通迭代器和引用失效。循环中可用 `it = s.erase(it)` 接住后继，删除分支不要再自增。

   反向迭代器 `r` 读取的是 `r.base()` 的前一个元素。例如 `s={1,2}`，保存 `auto r = s.rbegin();` 后删除 2，`r.base()` 仍是有效的 `s.end()`，此时 `*r` 变为 1。若再删除 1，`r` 就不能解引用了。若删除的是 `base()` 指向的元素，原反向迭代器也失效，见 [multiset 的反例](multiset.md)。
3. **[ ] 单删重复值**　对 `multiset` 调用 `s.erase(val)` 会删除全部匹配项。只删一份时写 `if (auto it = s.find(val); it != s.end()) s.erase(it);`。未命中时不能把 `end()` 交给单位置删除。
4. **[ ] 性能开销**　若只需去重或判断存在性，可考虑 `std::unordered_set`，查找平均 $O(1)$，最坏 $O(N)$。

