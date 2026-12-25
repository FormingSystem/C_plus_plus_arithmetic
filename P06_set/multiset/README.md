# multiset · 用法与题型

[仓库首页](../../README.md) › [七章目录](../../周末算法备考/01_标准库/README.md) › [04 映射与集合](../../周末算法备考/01_标准库/04_映射与集合.md) · [同组接口](../README.md) · [接口详解](../multiset.md)

**本节路线**　查预算内最大值 → 在窗口内查值域 → 动态维护中位数。先看接口的返回值，再用题目条件决定保存什么。

## 接口起步

下面的 C++20 程序可以单独运行。数据已写在程序里，先预测输出，再与下方结果核对。

```cpp
#include <iostream>
#include <set>

int main() {
    std::multiset<int> prices{3, 3, 8};
    auto it = prices.upper_bound(6);
    if (it != prices.begin()) prices.erase(--it);
    std::cout << prices.count(3);
}
```

**程序输出**　`1`

打印 `1`。第一个超预算的数是 8，退一格取得一个 3。若全部超预算，迭代器已经是开头，不可再向前走。对应练习是 [C29 Concert Tickets](C29_Concert_Tickets/题目.md)。

## 窗口滑出一个 8，另一个还能保留吗？

头文件　`<set>`。下面的片段放在 `main` 内，先预测最后一行执行后的值。

```cpp
std::multiset<int> scores{3, 8, 8};
auto it = scores.find(8);
if (it != scores.end()) scores.erase(it);
int largest = *scores.rbegin();
```

删除后仍有 3 和 8，largest 是 8。若改成 erase(8)，两个 8 都会消失，最大值变成 3。

查找 O(log n)，按迭代器删一项为摊还 O(1)。读取最大值前保证非空。中位数题用两个集合维护分界，避免每次线性移动到中间。

## 调用后发生了什么

| 调用或表达式 | 操作与边界 | 对照原题 |
|---|---|---|
| `tickets.upper_bound(budget)` | 查到的第一个严格超预算位置若为 begin()，就没有前驱。否则退一步并只删一张票。 | [C29 Concert Tickets](C29_Concert_Tickets/题目.md) · [源码](C29_Concert_Tickets/C29.cpp) |
| `values.lower_bound(x - valueDiff)` | 窗口保留下标距离合格的旧项。查第一个不小于下界的值，检查它是否仍在上界内。 | [C30 存在重复元素 III](C30_存在重复元素III/题目.md) · [源码](C30_存在重复元素III/C30.cpp) |
| `low.erase(it)` | 两半大小相等时取两端平均值。先转浮点数再加，避免 int 相加溢出。 | [M10 滑动窗口中位数](M10_滑动窗口中位数/题目.md) · [源码](M10_滑动窗口中位数/M10.cpp) |

### 对照实验 · 两张同价票，按键删除和按迭代器删除差几张？

[实验源码](接口实验.cpp) · [运行方法与两套工具链](../../周末算法备考/接口实验.md) · [接口依据](https://timsong-cpp.github.io/cppwp/n4861/multiset)

票价为 3、5、5、8。对预算 2，`upper_bound` 停在 `begin()`，没有前驱。预算 5 连来两次，每次取第一张超预算票的前一项，删一张 5。第三次预算 5 只能买 3。输出为 `-1 5 5 3`。

`erase(it)` 只删除指向的项，其他迭代器仍有效，单次摊还常数。`erase(5)` 删除全部等价项，代价 O(log n + k)，原集合里会一次删两张。`end()` 不能用于单项删除。即使查找得到 `end()`，非空时也可以先取其前驱。

[C29](C29_Concert_Tickets/题目.md) 同价票可以互换，[M10](M10_滑动窗口中位数/题目.md) 需要保证两半的总次数正确。若要追踪是窗口中的哪一项离开，键可换成 `pair<值,下标>`，按完整键精确删除。

## 题型归纳

| 顺序 | 题目要求 | 关键调用 | 题面与答案 |
|---|---|---|---|
| 基础 | 按预算拿走不超预算的最贵一张票。 | `tickets.upper_bound(budget)、tickets.erase(it)` | [C29 Concert Tickets](C29_Concert_Tickets/题目.md) · [题解](C29_Concert_Tickets/题解.md) |
| 进阶 | 能否找到同时满足下标差和值差上限的一对元素？ | `values.lower_bound(x - valueDiff)、values.erase(values.find(nums[i - indexDiff]))` | [C30 存在重复元素 III](C30_存在重复元素III/题目.md) · [题解](C30_存在重复元素III/题解.md) |
| 综合 | 逐窗报告中位数，偶数窗口取中间两项的平均数。 | `low.erase(it)、*low.rbegin()、*high.begin()` | [M10 滑动窗口中位数](M10_滑动窗口中位数/题目.md) · [题解](M10_滑动窗口中位数/题解.md) |

**练习方法**　先点原题确认平台的参数约定。用下方输入手算，写完后再打开题解。要做本地对拍，可在仓库根目录执行 `python 周末算法备考/自测.py C29`，替换题号即可换题。

## 基础例题 · 查预算内最大值

### C29　Concert Tickets

按预算拿走不超预算的最贵一张票。

[C29 Concert Tickets](C29_Concert_Tickets/题目.md) · [CSES 1091](https://cses.fi/problemset/task/1091/) · [题解](C29_Concert_Tickets/题解.md) · [C++](C29_Concert_Tickets/C29.cpp) · [放大原图](assets/C29.svg)

**调用**　`tickets.upper_bound(budget)、tickets.erase(it)`。查到的第一个严格超预算位置若为 begin()，就没有前驱。否则退一步并只删一张票。

本地样例输入

```text
4 5
5 3 5 8
5 6 4 5 10
```

对应输出

```text
5
5
3
-1
8
```

**看图前先想**　两张票同为 5，第一位顾客付 5 后，第二位预算 6 的顾客还能买到吗？

![Concert Tickets · 样例 1 的推演](assets/C29.svg)

`upper_bound(5)` 停在 8，回退一步卖出一张 5。`erase(it)` 还会留下另一张 5。第四位顾客预算 5 时仅剩 8，找不到前驱，输出 −1。

## 进阶例题 · 在窗口内查值域

### C30　存在重复元素 III

能否找到同时满足下标差和值差上限的一对元素？

[C30 存在重复元素 III](C30_存在重复元素III/题目.md) · [力扣 220](https://leetcode.cn/problems/contains-duplicate-iii/) · [题解](C30_存在重复元素III/题解.md) · [C++](C30_存在重复元素III/C30.cpp) · [放大原图](assets/C30.svg)

**调用**　`values.lower_bound(x - valueDiff)、values.erase(values.find(nums[i - indexDiff]))`。窗口保留下标距离合格的旧项。查第一个不小于下界的值，检查它是否仍在上界内。

本地样例输入

```text
4 2 1
2 8 3 9
```

对应输出

```text
YES
```

**看图前先想**　查询下标 2 时，能不能先把下标 0 的值删掉？

![存在重复元素 III · 样例 1 的推演](assets/C30.svg)

下标差恰好为 2，旧值 2 仍合法。先在 `[2,4]` 内查找，`lower_bound(2)` 返回 2，数值差也满足，不必继续读后面的 9 来判断。

## 综合例题 · 动态维护中位数

### M10　滑动窗口中位数

逐窗报告中位数，偶数窗口取中间两项的平均数。

[M10 滑动窗口中位数](M10_滑动窗口中位数/题目.md) · [力扣 480](https://leetcode.cn/problems/sliding-window-median/) · [题解](M10_滑动窗口中位数/题解.md) · [C++](M10_滑动窗口中位数/M10.cpp) · [放大原图](assets/M10.svg)

**调用**　`low.erase(it)、*low.rbegin()、*high.begin()`。两半大小相等时取两端平均值。先转浮点数再加，避免 int 相加溢出。

本地样例输入

```text
8 4
5 1 5 3 3 2 -1 5
```

对应输出

```text
4 3 3 2.5 2.5
```

**看图前先想**　首窗有两个 5，向右移动一格后，另一个 5 还在吗？

![滑动窗口中位数 · 样例 1 的推演](assets/M10.svg)

只删去一份 5，再加入 3。新窗口排序后是 1、3、3、5，中间两个数都是 3，中位数从 4 变为 3。

## 相邻题型与其他接口

- [M02 将区间分为最少组数](../../P05_map/map/M02_将区间分为最少组数/题目.md)　把闭区间分成尽量少的组。同组区间不得相交，只有一个公共端点也算相交。 在 r+1 才释放区间。最大覆盖数是组数下界，按左端点放置可以达到这个下界。
- [C27 两个数组的交集](../set/C27_两个数组的交集/题目.md)　返回两个数组中都出现过的值，每个值只保留一次。 第一张表只查存在性，第二张表负责去重。平台接受任意顺序，本地按升序输出。

[04 映射与集合](../../周末算法备考/01_标准库/04_映射与集合.md) · [七章目录](../../周末算法备考/01_标准库/README.md) · [按题名找](../../周末算法备考/题库.md) · [图论与树](../../周末算法备考/图论.md) · [模拟卷](../../周末算法备考/03_模拟/README.md) · [仓库首页](../../README.md)
