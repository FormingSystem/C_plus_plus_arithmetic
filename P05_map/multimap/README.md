# multimap · 用法与题型

[仓库首页](../../README.md) › [七章目录](../../周末算法备考/01_标准库/README.md) › [04 映射与集合](../../周末算法备考/01_标准库/04_映射与集合.md) · [同组接口](../README.md) · [接口详解](../multimap.md)

**本节路线**　读取同键记录 → 同分保序 → 按站合并事件。先看接口的返回值，再用题目条件决定保存什么。

## 接口起步

下面的 C++20 程序可以单独运行。数据已写在程序里，先预测输出，再与下方结果核对。

```cpp
#include <iostream>
#include <map>

int main() {
    std::multimap<int, char> m;
    m.emplace(3, 'D');
    m.emplace(3, 'A');
    auto [l, r] = m.equal_range(3);
    for (; l != r; ++l) std::cout << l->second;
}
```

**程序输出**　`DA`

打印 `DA`。无提示插入让同键记录按加入顺序排列，`r` 是区间之后的位置，不能当最后一条读。对应练习是 [C13 字母异位词分组](C13_字母异位词分组/题目.md)。

## 把同一键的所有记录一起取出

若键是排序后的字母，值是原单词，`arc` 和 `car` 都属于键 `acr`。下面的片段使用 `<map>` 和 `<string>`，放在 `main` 内。把 `"acr"` 换成 `"xyz"`，两个迭代器相等，循环一次也不执行。

```cpp
std::multimap<std::string, std::string> records;
records.emplace("acr", "arc");
records.emplace("acr", "car");
auto [first, last] = records.equal_range("acr");
std::string joined;
for (; first != last; ++first) joined += first->second;
```

`joined` 是 `"arccar"`。对可视作常量时间比较的键，定位一组再遍历 k 条记录耗时 O(log(n+1)+k)。字符串比较还需考虑公共前缀长度。`erase(key)` 会删除这一键的所有记录。

## 调用后发生了什么

| 调用或表达式 | 操作与边界 | 对照原题 |
|---|---|---|
| `records.emplace(key, word)` | 排序后的副本作键，原词作值。相同单词重复出现也必须保留每一份。 | [C13 字母异位词分组](C13_字母异位词分组/题目.md) · [源码](C13_字母异位词分组/C13.cpp) |
| `board.emplace(score, name)` | 在建表时指定比较方向。从尾到头输出升序表，会反转同分组内的输入次序。 | [C25 成绩排序](C25_成绩排序/题目.md) · [源码](C25_成绩排序/C25.cpp) |
| `events.emplace(t[1], t[0])` | 先合并同一站的全部人数变化，再判断能否发车。若每条事件都检查容量，上车事件先读到会造成误判。 | [C26 拼车](C26_拼车/题目.md) · [源码](C26_拼车/C26.cpp) |

## 题型归纳

| 顺序 | 题目要求 | 关键调用 | 题面与答案 |
|---|---|---|---|
| 基础 | 将字母种类和频次相同的词归在同一组。 | `records.emplace(key, word)、records.equal_range(it->first)` | [C13 字母异位词分组](C13_字母异位词分组/题目.md) · [题解](C13_字母异位词分组/题解.md) |
| 进阶 | 按指定方向排列成绩，同分时保持输入顺序。 | `board.emplace(score, name)` | [C25 成绩排序](C25_成绩排序/题目.md) · [题解](C25_成绩排序/题解.md) |
| 综合 | 同一位置可上下车，所有行程能否都不超载？ | `events.emplace(t[1], t[0])、events.upper_bound(it->first)` | [C26 拼车](C26_拼车/题目.md) · [题解](C26_拼车/题解.md) |

**练习方法**　先点原题确认平台的参数约定。用下方输入手算，写完后再打开题解。要做本地对拍，可在仓库根目录执行 `python 周末算法备考/自测.py C13`，替换题号即可换题。

## 基础例题 · 读取同键记录

### C13　字母异位词分组

将字母种类和频次相同的词归在同一组。

[C13 字母异位词分组](C13_字母异位词分组/题目.md) · [力扣 49](https://leetcode.cn/problems/group-anagrams/) · [题解](C13_字母异位词分组/题解.md) · [C++](C13_字母异位词分组/C13.cpp) · [放大原图](assets/C13.svg)

**调用**　`records.emplace(key, word)、records.equal_range(it->first)`。排序后的副本作键，原词作值。相同单词重复出现也必须保留每一份。

本地样例输入

```text
5
arc
tea
car
arc
eat
```

对应输出

```text
"arc" "car" "arc"
"tea" "eat"
```

**看图前先想**　第二次读到 `arc` 时，键 `acr` 下面会留下几个词？

![字母异位词分组 · 样例 1 的推演](assets/C13.svg)

依次保留 `arc`、`car`、`arc` 三项。`equal_range` 取出整组，重复词也占一项。

## 进阶例题 · 同分保序

### C25　成绩排序

按指定方向排列成绩，同分时保持输入顺序。

[C25 成绩排序](C25_成绩排序/题目.md) · [牛客 HJ68](https://www.nowcoder.com/practice/8e400fd9905747e4acc2aeed7240978b) · [题解](C25_成绩排序/题解.md) · [C++](C25_成绩排序/C25.cpp)

**调用**　`board.emplace(score, name)`。在建表时指定比较方向。从尾到头输出升序表，会反转同分组内的输入次序。

本地样例输入

```text
4
0
Li 80
Qin 90
An 80
Li 70
```

对应输出

```text
Qin 90
Li 80
An 80
Li 70
```

## 综合例题 · 按站合并事件

### C26　拼车

同一位置可上下车，所有行程能否都不超载？

[C26 拼车](C26_拼车/题目.md) · [力扣 1094](https://leetcode.cn/problems/car-pooling/) · [题解](C26_拼车/题解.md) · [C++](C26_拼车/C26.cpp)

**调用**　`events.emplace(t[1], t[0])、events.upper_bound(it->first)`。先合并同一站的全部人数变化，再判断能否发车。若每条事件都检查容量，上车事件先读到会造成误判。

本地样例输入

```text
2 3
3 4 7
2 1 4
```

对应输出

```text
YES
```

## 相邻题型与其他接口

- [A03 合并表记录](../map/A03_合并表记录/题目.md)　合并相同索引的记录，按索引升序输出数值之和。 索引首次出现时映射值从 0 开始。累加的是数值 y，不能每条都只加 1。
- [M02 将区间分为最少组数](../map/M02_将区间分为最少组数/题目.md)　闭区间分组，同组区间不能共享端点，求最少组数。 在 r+1 才释放区间。最大覆盖数是组数下界，按左端点放置可以达到这个下界。

[04 映射与集合](../../周末算法备考/01_标准库/04_映射与集合.md) · [七章目录](../../周末算法备考/01_标准库/README.md) · [按题名找](../../周末算法备考/题库.md) · [图论与树](../../周末算法备考/图论.md) · [模拟卷](../../周末算法备考/03_模拟/README.md) · [仓库首页](../../README.md)
