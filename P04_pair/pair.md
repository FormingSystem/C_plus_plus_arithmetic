# `std::pair` 二元组与排序

> **[pair · 接口用法与配套题](README.md)**　两个时间放进 pair，哪个写在前面？
>
> 相邻电影允许首尾相接，求最多能完整观看几场。把结束时间放到 `first`，默认排序后优先试最早结束的电影。
>
> [A13 Movie Festival](A13_Movie_Festival/题目.md)　[题解](A13_Movie_Festival/题解.md) · [C++](A13_Movie_Festival/A13.cpp) · [图解](assets/A13.svg)
>
> 继续练　[合并区间](C03_合并区间/题目.md)

针对 `std::pair` 的复习，我们将从底层结构、现代 C++ 特性以及算法竞赛中的高频应用三个维度进行深度拆解。

`std::pair` 的核心逻辑是将两个可能具有不同类型的数据组合成一个单一的单元。这在算法中处理“关联性数据”（如点坐标、带权边、区间等）时具有极高的便利性。

------

## 第一章：`std::pair` 底层结构与初始化

`std::pair` 是定义在 `<utility>` 头文件中的一个结构体模板。它的设计哲学非常纯效：提供一个简单的异质容器。

### 1.1 成员定义

`std::pair` 只有两个公有成员变量：`first` 和 `second`。

```c++
/* std::pair 的逻辑原型简述 */
template <typename T1, typename T2>
struct pair {
    T1 first;
    T2 second;
};
```

### 1.2 多样化构造方式

在考试中，掌握多种构造方式可以根据不同的场景灵活选择：

```c++
#include <utility>
#include <string>
#include <vector>

void pair_init_demo() {
    /* 1. 默认构造 */
    std::pair<int, std::string> p1;

    /* 2. 带值构造 */
    std::pair<int, double> p2(1, 3.14);

    /* 3. 使用 std::make_pair (C++11 之前常用，支持自动类型推导) */
    auto p3 = std::make_pair(100, "Kernel");

    /* 4. 初始化列表构造 (C++11 之后最推荐，语义清晰) */
    std::pair<int, int> p4 = {10, 20};

    /* 5. 嵌套构造 (常用于处理三维坐标或带权边) */
    std::pair<int, std::pair<int, int>> triple = {1, {2, 3}};
}
```

------

## 第二章：元素访问与比较运算

### 2.1 基础访问

由于成员是 `public` 的，直接通过点运算符访问。

```c++
#include <utility>

void access_demo() {
    std::pair<int, int> node = {1024, 2048};

    if (node.first > 1000) {
        node.second = 0;
    }
}
```

### 2.2 比较规则 (算法考试核心)

> **动手试试**　端点顺序如何影响排序后能否一次扫描完成合并？
>
> [C03 合并区间](C03_合并区间/题目.md)　[题解](C03_合并区间/题解.md) · [C++](C03_合并区间/C03.cpp) · [图解](assets/C03.svg)

`std::pair` 默认实现了所有的比较运算符（`==`, `!=`, `<`, `>`, `<=`, `>=`）。

**核心规则：字典序比较 (Lexicographical Comparison)**

1. 先比较 `first`。
2. 如果 `first` 相等，再比较 `second`。

这一特性使得 `std::pair` 在放入 `std::vector` 并调用 `std::ranges::sort` 时，不需要手写比较函数即可实现“首项为主关键字，次项为次关键字”的排序。

```c++
#include <utility>

void compare_demo() {
    std::pair<int, int> a = {1, 10};
    std::pair<int, int> b = {2, 1};

    /* 虽然 b.second 小于 a.second，但因为 b.first > a.first，所以 b > a */
    if (a < b) {
        // 执行逻辑
    }
}
```

------

## 第三章：现代 C++ 增强特性

### 3.1 结构化绑定 (Structured Bindings)

> **动手试试**　按结束时间排序后，如何取回开始时间判断冲突？
>
> [A13 Movie Festival](A13_Movie_Festival/题目.md)　[题解](A13_Movie_Festival/题解.md) · [C++](A13_Movie_Festival/A13.cpp) · [图解](assets/A13.svg)

这是在考试中节省时间、提高代码可读性的神器。

```c++
#include <iostream>
#include <string>
#include <utility>

void modern_access() {
    std::pair<int, std::string> p = {1, "root"};

    /* 将 pair 的成员直接解构到变量名中 */
    auto [id, name] = p;

    if (!name.empty()) {
        std::cout << "ID: " << id << " Name: " << name << std::endl;
    }
}
```

------

## 第四章：算法竞赛实战场景

### 4.1 等价多米诺骨牌对的数量

[C41 等价多米诺骨牌对的数量](C41_等价多米诺骨牌对的数量/题目.md) · [力扣 1128](https://leetcode.cn/problems/number-of-equivalent-domino-pairs/) · [题解](C41_等价多米诺骨牌对的数量/题解.md) · [C++](C41_等价多米诺骨牌对的数量/C41.cpp)

骨牌 `(2,1)` 可以翻转，和 `(1,2)` 属于同一类。先把小数放在第一位，再用 `pair` 的字典序把等价的骨牌排到一起。只做排序不会自动交换一张牌的两端。

```cpp
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    int numEquivDominoPairs(vector<vector<int>>& dominoes) {
        vector<pair<int, int>> points;
        for (const auto& card : dominoes) {
            points.emplace_back(min(card[0], card[1]), max(card[0], card[1]));
        }
        std::ranges::sort(points);
        int answer = 0;
        for (int i = 0, n = static_cast<int>(points.size()); i < n; ) {
            int j = i + 1;
            while (j < n && points[j] == points[i]) ++j;
            int count = j - i;
            answer += count * (count - 1) / 2;
            i = j;
        }
        return answer;
    }
};
```

首组样例排完后有 3 张 `(1,2)`、1 张 `(3,3)` 和 2 张 `(4,5)`。一段有 c 张时，任选两张不同的牌有 `c × (c−1) / 2` 种选法，得到 3 + 0 + 1 = 4 对。若直接去重就会丢掉计数所需的段长。

### 4.2 图论中的邻接表 (带权边)

> **动手试试**　邻接表和堆都可以存 pair，为什么第一项的含义不同？
>
> [A16 【模板】单源最短路径（标准版）](../P03_queue/priority_queue/A16_单源最短路径（标准版）/题目.md)　[题解](../P03_queue/priority_queue/A16_单源最短路径（标准版）/题解.md) · [C++](../P03_queue/priority_queue/A16_单源最短路径（标准版）/A16.cpp) · [图解](../P03_queue/priority_queue/assets/A16.svg)

使用 `std::pair<int, int>` 存储 `(终点, 权值)`。顶点数量 n 在运行时才确定时，标准 C++20 可以用外层 `vector` 创建 n 份邻接表，顶点编号为 0 到 n−1。局部数组 `adj[n]` 要求 n 是常量表达式，不能照搬运行时读入的长度。

```c++
#include <utility>
#include <vector>

void adjacency_list_demo() {
    int n = 10;
    std::vector<std::vector<std::pair<int, int>>> adj(n);

    /* 添加一条从 u 到 v 权值为 w 的边 */
    int u = 0, v = 1, w = 50;
    adj[u].push_back({v, w});
}
```

### 4.3 结合 `std::map`

`std::map<K, V>` 的底层存储单元实际上就是 `std::pair<const K, V>`。

```c++
#include <map>
#include <string>

void map_pair_demo() {
    std::map<std::string, int> counts;
    counts["kernel"] = 1;

    /* 遍历 map 时，每个元素都是一个 pair */
    for (const auto& item : counts) {
        if (item.second > 0) {
            // item.first 是 key, item.second 是 value
        }
    }
}
```

------

## 考前 Checklist：`std::pair` 避坑指南

1. **[ ] 类型匹配**　若两个成员分别可赋值，`pair` 可以跨类型赋值。例如 `std::pair<int,int> a{1,2};` 和 `std::pair<long long,long long> b;` 可以执行 `b = a;`。若要在 C++20 中比较这两种类型的值，先把双方转换成同一种 `pair` 类型，避免依赖编译器对异构比较的支持。
2. **[ ] 嵌套深度：** 虽然 `pair<int, pair<int, int>>` 可以表示三元组，但如果维度更高，建议定义 `struct` 以提高代码可读性。
3. **[ ] `make_pair` 的坑：** `std::make_pair(1, 2)` 会推导为 `pair<int, int>`。如果你需要 `long long`，请写成 `std::make_pair(1LL, 2LL)` 或 `auto p = std::pair{1LL, 2LL};`。只写 `auto p = {1LL, 2LL};` 得到的是 `std::initializer_list<long long>`，没有 `first` 与 `second`。
4. **[ ] 比较运算：** 记住是先比较 `first` 再比较 `second`。如果题目要求第一个升序第二个降序，则需要自定义 `cmp` 函数。
