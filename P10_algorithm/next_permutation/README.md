# next_permutation · 用法与题型

[仓库首页](../../README.md) › [七章目录](../../周末算法备考/01_标准库/README.md) › [07 排列、链表、位集合与动态规划](../../周末算法备考/01_标准库/07_位运算与进阶工具.md) · [同组接口](../README.md)

**本节路线**　只推进一步 → 枚举全部不同次序 → 评估每条候选路线。先看接口的返回值，再用题目条件决定保存什么。

## 接口起步

下面的 C++20 程序可以单独运行。数据已写在程序里，先预测输出，再与下方结果核对。

```cpp
#include <iostream>
#include <algorithm>
#include <string>

int main() {
    std::string s = "132";
    bool ok = std::ranges::next_permutation(s).found;
    std::cout << ok << ' ' << s;
}
```

**程序输出**　`1 213`

打印 `1 213`。`std::ranges::next_permutation(s)` 返回含两个成员的结果。`.in` 指向串尾，`.found` 表示是否存在后继。排列本身写回原串。输入若为 `321`，则打印 `0 123`。对应练习是 [C55 下一个更大元素 III](C55_下一个更大元素III/题目.md)。

## 输入已经是最大排列，还能列全吗？

头文件　`<algorithm>`、`<string>`、`<vector>`。下面的片段放在 `main` 内，先预测最后一行执行后的值。

```cpp
std::string s = "baa";
std::ranges::sort(s);
std::vector<std::string> out;
do {
    out.push_back(s);
} while (std::ranges::next_permutation(s).found);
```

依次写入 aab、aba、baa。最后一次调用的 `.found` 为 `false`，同时序列变回最小排列 aab。

单次操作最坏 O(n)。输出所有不同排列时从升序开始。C16 要返回所有不同排列，因此用数组保存结果，交给本地入口逐行打印。

## 调用后发生了什么

从最小排列起步，每次只前进到下一个不同排列。

下表用简写展示关键操作。点题号看题面，点「源码」查看完整参数和变量定义。

| 调用或表达式 | 返回值、状态变化与使用条件 | 应用 |
|---|---|---|
| `std::ranges::sort(s)` | 原地升序，返回 `s.end()`。必须先输出首个排列。 | [C16 套餐内商品的排列顺序](C16_套餐内商品的排列顺序/题目.md) · [源码](C16_套餐内商品的排列顺序/C16.cpp) |
| `std::ranges::next_permutation(s).found` | 为真时已改成下一排列。为假时区间恢复为最小排列。 | [C16 套餐内商品的排列顺序](C16_套餐内商品的排列顺序/题目.md) · [源码](C16_套餐内商品的排列顺序/C16.cpp) |

## 题型归纳

**从原顺序接着走，还是从字典序最小的顺序出发？**

`211` 没有更大排列，调用一次，`.found` 为假，串重排为 `112`。如果要枚举全部排列，先排序并先处理第一项，就能得到 `112 121 211`。要求固定起点的巡回路线，只排列其余城市，每轮仍需补上从末站返回的时间。

| 顺序 | 题目要求 | 关键调用 | 题面与答案 |
|---|---|---|---|
| 基础 | 重排十进制数字，求仍在 32 位有符号范围内的最小严格后继。 | `std::ranges::next_permutation(s).found` | [C55 下一个更大元素 III](C55_下一个更大元素III/题目.md) · [题解](C55_下一个更大元素III/题解.md) |
| 进阶 | 返回字符串所有不同的排列，本地按字典序列出。 | `std::ranges::sort(s)、std::ranges::next_permutation(s).found` | [C16 套餐内商品的排列顺序](C16_套餐内商品的排列顺序/题目.md) · [题解](C16_套餐内商品的排列顺序/题解.md) |
| 综合 | 从城市 1 出发访问其余城市各一次并返回，求总耗时恰好为 K 的路线数。 | `std::next_permutation(order.begin(), order.end())` | [C56 Travel](C56_Travel/题目.md) · [题解](C56_Travel/题解.md) |

**练习方法**　先遮住对应输出手算。只看题面写完程序，再打开题解检查状态变化。仓库根目录运行 `python 周末算法备考/自测.py C55`，替换末尾题号即可换题。

## 基础例题 · 只推进一步

### C55　下一个更大元素 III

重排十进制数字，求仍在 32 位有符号范围内的最小严格后继。

[C55 下一个更大元素 III](C55_下一个更大元素III/题目.md)　[题解](C55_下一个更大元素III/题解.md) · [C++](C55_下一个更大元素III/C55.cpp) · [力扣 556 · 下一个更大元素 III](https://leetcode.cn/problems/next-greater-element-iii/)

**调用**　`std::ranges::next_permutation(s).found`。等长数字串的字典序与数值顺序一致。若有直接后继，用 `stoll` 读入，再检查是否超过 32 位有符号整数上限。

本地样例输入

```text
12543
```

对应输出

```text
13245
```

**易错点**　`330` 已经最大。若无视返回值，恢复后的 `033` 会被误读成 33。


## 进阶例题 · 枚举全部不同次序

### C16　套餐内商品的排列顺序

返回字符串所有不同的排列，本地按字典序列出。

[C16 套餐内商品的排列顺序](C16_套餐内商品的排列顺序/题目.md)　[题解](C16_套餐内商品的排列顺序/题解.md) · [C++](C16_套餐内商品的排列顺序/C16.cpp) · [放大原图](assets/C16.svg) · [力扣 LCR 157 · 套餐内商品的排列顺序](https://leetcode.cn/problems/zi-fu-chuan-de-pai-lie-lcof/)

**调用**　`std::ranges::sort(s)、std::ranges::next_permutation(s).found`。先排序到最小排列，每轮把当前串加入答案，再调用后继。`.found` 为假时排列已经恢复为最小。

本地样例输入

```text
baa
```

对应输出

```text
aab
aba
baa
```

**看图前先想**　如果直接从 baa 开始取下一个排列，会漏掉哪些字符串？

![含重复字符的全排列 · 样例推演](assets/C16.svg)

baa 已经最大。先排序到 aab，再逐次得到 aba 和 baa，两个 a 互换不产生新字符串。


## 综合例题 · 评估每条候选路线

### C56　Travel

从城市 1 出发访问其余城市各一次并返回，求总耗时恰好为 K 的路线数。

[C56 Travel](C56_Travel/题目.md)　[题解](C56_Travel/题解.md) · [C++](C56_Travel/C56.cpp) · [AtCoder ABC183 C · Travel](https://atcoder.jp/contests/abc183/tasks/abc183_c)

**调用**　`std::next_permutation(order.begin(), order.end())`。这里用迭代器接口，直接返回布尔值。固定起点，只排列其余城市，算上返程时间后恰好等于 K 才计数。

样例输入

```text
4 10
0 1 2 3
1 0 2 5
2 2 0 4
3 5 4 0
```

对应输出

```text
2
```

**易错点**　两个城市只有一种次序。若把更新排列写到循环体之前，第一次就返回 false，唯一路线会漏算。

## 相邻题型与其他接口

- [A20 组合](../../P07_vector/vector/A20_组合/题目.md)　向路径尾部加一个编号，递归返回就弹出它。避免污染下一个分支。 [vector 用法与题型](../../P07_vector/vector/README.md)
- [A30 Hamiltonian Flights](../../P07_vector/动态规划/A30_Hamiltonian_Flights/题目.md)　状态要同时保存到过的站点集合和当前站点。只在全员到齐时进终点。 [vector 与动态规划 用法与题型](../../P07_vector/动态规划/README.md)

[07 排列、链表、位集合与动态规划](../../周末算法备考/01_标准库/07_位运算与进阶工具.md) · [七章目录](../../周末算法备考/01_标准库/README.md) · [按题名找](../../周末算法备考/题库.md) · [图论与树](../../周末算法备考/图论.md) · [模拟卷](../../周末算法备考/03_模拟/README.md) · [仓库首页](../../README.md)
