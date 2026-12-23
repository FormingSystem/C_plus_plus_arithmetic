# `std::map` 有序映射与键值查询

> **[map · 接口用法与配套题](map/README.md)**　同一个数出现三次，想要次数还是首次位置？
>
> 找下标不同且和为T的一对，先最小化右端，再最小化左端。先查补数，再登记当前位置。同一个数再次出现时，保留最早下标。
>
> [A04 两数之和](map/A04_两数之和/题目.md)　[题解](map/A04_两数之和/题解.md) · [C++](map/A04_两数之和/A04.cpp) · [图解](map/assets/A04.svg)
>
> 继续练　[有序频数统计](map/A03_有序频数统计/题目.md) · [和为K的子数组](map/A07_和为K的子数组/题目.md) · [扫描线与同时在场人数](map/M02_扫描线与同时在场人数/题目.md) · [至少K种的最短区间](map/M03_至少K种的最短区间/题目.md)

针对 `std::map` 的复习，我们将深入探讨其底层的红黑树逻辑、键值对的存储本质，以及在考试中极易忽视的性能陷阱。

我们将严格遵守 **Kernel 代码风格** 与 **深度学习协议** 进行拆解。

------

## 第一章：`std::map` 的内存模型与设计哲学

`std::map` 是一个关联容器，存储的是 **键-值对 (Key-Value Pairs)**，并且始终保持键的有序性。

### 1.1 红黑树 (Red-Black Tree) 实现

`std::map` 常用红黑树等平衡二叉搜索树实现。C++20 规定了接口、有序性与复杂度，具体树形由实现选择。

- **有序性**　按键的比较器排列，默认使用 `std::less<Key>`，整数键按升序排列。
- **唯一性**　若 `comp(a, b)` 和 `comp(b, a)` 都为假，两个键等价，只能保留一条记录。
- **复杂度**　`find(key)`、无提示单项插入和 `erase(key)` 均为 $O(\log N)$。已知有效位置时，`erase(it)` 摊还 $O(1)$。

### 1.2 存储本质：`std::pair`

在 `std::map<K, V>` 中，内部存储的每一个元素实际上都是一个 `std::pair<const K, V>`。

- **注意：** 键（Key）的部分是 `const` 的，意味着你不能通过迭代器修改键，只能修改对应的值（Value）。

------

## 第二章：核心操作接口

### 2.1 插入与构造

> **动手试试**　存下标时遇到重复数字，怎样保留最早那次？
>
> [A04 两数之和](map/A04_两数之和/题目.md)　[题解](map/A04_两数之和/题解.md) · [C++](map/A04_两数之和/A04.cpp) · [图解](map/assets/A04.svg)

A04 中读到 `2 2 7`，目标为 9，答案是第 1、3 个数。逐条执行 `first.try_emplace(x, j)` 或 `first.insert({x,j})`，第二个 2 不会改写旧下标。若用 `insert_or_assign`，答案会变成 2、3。初始化列表适合下例中互不重复的键，列表中有重复键时不能依赖它保留最早记录。

```c++
#include <map>
#include <string>

void map_init_demo() {
    /* 1. 初始化列表构造 */
    std::map<int, std::string> users = {
        {1, "root"},
        {2, "lizha"}
    };

    /* 2. insert 接口 */
    /* 返回 pair<iterator, bool>，用于判断是否插入成功 */
    auto res = users.insert({3, "kernel"});
    
    if (res.second) {
        /* 插入成功逻辑 */
    }

    /* 3. insert_or_assign 用于让新值覆盖旧值 */
    /* 如果键存在则更新，不存在则插入 */
    users.insert_or_assign(1, "admin");
}
```

### 2.2 元素访问：`operator[]` 的副作用

> **动手试试**　为什么频数表要先放入空前缀，查完再加当前项？
>
> [A07 和为K的子数组](map/A07_和为K的子数组/题目.md)　[题解](map/A07_和为K的子数组/题解.md) · [C++](map/A07_和为K的子数组/A07.cpp) · [图解](map/assets/A07.svg)

`counts.contains(100)` 只问键是否存在。若用 `counts[100]` 检查，原来不存在的键会连同默认值 0 一起写入表，后续统计种数就会多算一类。

```c++
#include <map>
#include <stdexcept>

void access_danger(std::map<int, int>& counts) {
    /* C++20 的 contains 不会插入 */
    [[maybe_unused]] bool existed = counts.contains(100);
    [[maybe_unused]] int val = counts[100];
    /* 若原来不存在，existed 为假，val 为 0，现在再用 contains 已经会命中 */

    /* at() 接口会进行边界检查，找不到则抛出 std::out_of_range */
    try {
        (void)counts.at(200);
    } catch (const std::out_of_range& e) {
        /* 异常处理 */
    }
}
```

------

## 第三章：遍历与解构 (Modern C++)

用结构化绑定给键和值分别命名。

```c++
#include <iostream>
#include <map>
#include <string>

void traversal_demo(std::map<int, std::string>& m)
{
    /* Kernel 风格遍历 */
    for (const auto& [id, name] : m) {
        if (!name.empty()) {
            std::cout << id << ": " << name << std::endl;
        }
    }
}
```

------

## 第四章：算法实战场景

### 4.1 频率统计与离散化

> **动手试试**　要求按编号升序输出时，还要另外排序吗？
>
> [A03 有序频数统计](map/A03_有序频数统计/题目.md)　[题解](map/A03_有序频数统计/题解.md) · [C++](map/A03_有序频数统计/A03.cpp)

`std::map` 常用于统计离散数据的出现频率，或者将大范围的坐标映射到小范围。

```c++
#include <map>
#include <vector>

void frequency_count(const std::vector<int>& data) {
    std::map<int, int> freq;

    for (int x : data) {
        /* 利用 [] 自动初始化的特性进行累加 */
        freq[x]++;
    }
}
```

### 4.2 寻找最接近的键

默认升序时，`lower_bound(target)` 只给出第一个不小于目标的键。键为 `2, 10`、目标为 `3` 时，它指向 `10`，最近的却是前驱 `2`。有序性保证左右两侧各只需比较一个候选。

```c++
#include <iterator>
#include <map>
#include <optional>
#include <string>

std::optional<int> find_closest(const std::map<int, std::string>& m, int target) {
    if (m.empty()) return std::nullopt;
    auto right = m.lower_bound(target);
    if (right == m.begin()) return right->first;
    auto left = std::prev(right);
    if (right == m.end()) return left->first;

    /* 32 位整数键先提升到 long long 再相减。等距时取较小键。 */
    long long dl = static_cast<long long>(target) - left->first;
    long long dr = static_cast<long long>(right->first) - target;
    return dl <= dr ? left->first : right->first;
}
```

空表返回 `std::nullopt`。若目标小于最小键，不能对 `begin()` 取前驱。若目标大于最大键，可取非空表中 `end()` 的前驱。上例改查 `6`，两侧距离都是 4，按约定返回 `2`。总时间 $O(\log N)$。

------

## 第五章：`std::map` vs `std::unordered_map`

在考试中，选择正确的容器决定了你的代码是否会超时（TLE）。

| **特性**       | **std::map**           | **std::unordered_map**   |
| -------------- | ---------------------- | ------------------------ |
| **常见实现**   | 红黑树                 | 哈希表                   |
| **查找复杂度** | 平均/最坏 $O(\log N)$  | 平均 $O(1)$，最坏 $O(N)$ |
| **是否有序**   | **是有序的**           | 无序                     |
| **适用场景**   | 需要按键排序、区间查询 | 仅需要快速查找、统计频数 |

> **选型建议**　仅需按键查找和统计时可考虑 `std::unordered_map`。需要前驱、后继或按键区间查询时，即使输出没有顺序要求，也可选 `std::map`。

------

## 考前 Checklist：`std::map` 避坑指南

1. **[ ] `operator[]` 风险**　在 `const std::map` 上不能使用 `[]`。只问有没有键用 `contains`，还需读值用 `find` 并检查结果，明确键存在时也可用 `at`。
2. **[ ] 迭代器失效**　`erase(it)` 要求 `it` 指向现存元素。删除只使指向被删元素的普通迭代器和引用失效。反向迭代器 `r` 依赖 `r.base()`，若删除的是基迭代器所指的元素，`r` 也失效。反过来，删去正向迭代的末项后，原 `rbegin()` 的基迭代器仍是 `end()`。表非空时，它会读到新的末项，默认升序下即当前最大键对应的记录。
3. **[ ] 比较准则**　默认比较器可使用键的 `operator<`。也可显式提供 `std::map<Key, Value, Compare>`，此时键无须重载 `<`，`Compare` 须满足严格弱序。
4. **[ ] 空间开销**　常见红黑树节点还要保存父子指针与颜色信息，实际开销取决于实现。

**延伸阅读**　要反复取出最小费用的记录，可以继续看 [优先队列与堆](../P03_queue/priority_queue.md)，再练习 Dijkstra。

