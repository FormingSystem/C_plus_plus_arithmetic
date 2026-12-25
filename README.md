# C++20 机考 · 从标准库接口到经典题型

[按题意选方法](周末算法备考/选型与反例.md) · [按接口学](周末算法备考/01_标准库/README.md) · [查题名或题号](周末算法备考/题库.md) · [图论与树](周末算法备考/图论.md) · [限时模拟](周末算法备考/03_模拟/README.md) · [交卷检查](周末算法备考/考前检查.md) · [112 幅样例推演图](周末算法备考/样例推演.md)

面向允许 STL、使用标准输入输出的 C++20 机考。**7 章导读、23 节接口课、23 个接口实验、112 道平台原题、112 幅样例推演图**。每题都放在所用接口的目录下，先看题型归纳，再读题、手推样例、核对题解和 C++20 程序。

[按接口查 112 道原题](周末算法备考/题库.md)　力扣 69 道、牛客 9 道、洛谷 16 道、CSES 9 道、AtCoder 7 道、Kattis 和 UVa 各 1 道。题名打开本地中文题意，平台编号直达原题。C、A、M 分别表示经典练习、专项训练和模拟卷，编号只用于本书导航。

| 从哪开始 | 读题与提交 |
|---|---|
| [A04 两数之和](P05_map/map/A04_两数之和/题目.md) · [力扣 1](https://leetcode.cn/problems/two-sum/) | 在 `map` 课练查补数。力扣要求返回两个从 0 开始的下标，本地 `main` 把它们打印到一行。提交时保留 `Solution` 类。 |
| [A03 合并表记录](P05_map/map/A03_合并表记录/题目.md) · [牛客 HJ8](https://www.nowcoder.com/practice/de044e89123f4a7482bd2b214a685201) | 在同一课练同键累加。牛客要求按键升序输出合并记录，直接提交含 `main` 的程序。 |

| 现在要做什么 | 建议从这里开始 |
|---|---|
| 第一次在 Windows 上写算法题 | [搭好 VS Code](周末算法备考/00_环境/01_准备工具.md) → [离线编译并跑通样例](周末算法备考/00_环境/02_编译与样例.md)。看到 `Algo.Stdio` 通过，即可开始练题 |
| 学完接口想找练习 | 运行起步程序 → 对照归纳表按题意选题型 → 分基础、进阶、综合练习 → 核对题解。也可从 [64 道经典题](周末算法备考/04_经典/README.md) 选一组 |
| 读懂题意却拿不准算法 | 先看[选型与反例](周末算法备考/选型与反例.md)，再做 [36 道专项](周末算法备考/02_专项/README.md)。只改一个条件，判断原做法是否仍然成立 |
| 周末考前计时 | 按[复习路线](周末算法备考/README.md)查漏补缺，或直接做[两套 90 分钟卷和一套 120 分钟挑战卷](周末算法备考/03_模拟/README.md)，共 12 道题。停表后再看[复盘对照](周末算法备考/03_模拟/复盘对照.md) |

## 同一段代码，换一组数据会怎样？

先试 [23 个可运行的接口实验](周末算法备考/接口实验.md)。每节在起步程序后给出一组对照，分开说明 C++20 的保证和本机 GCC、MSVC 的表现。

| 观察 | 自己动手 | 题中怎么用 |
| --- | --- | --- |
| 同样 16 个字符，追加时会换缓冲区吗？ | [短串、长串和预留容量](P01_string/README.md) | [C05 只在最后截取答案](P01_string/C05_最小覆盖子串/题解.md) |
| 知道最终数量，能省下多少次搬移？ | [vector 扩容与元素移动](P07_vector/vector/README.md) | [C43 原地压缩有效前缀](P07_vector/vector/C43_移除元素/题解.md) |
| 能随机访问，是否也能把首地址当成数组？ | [deque 分块与迭代器失效](P03_queue/deque/README.md) | [A12 只保存窗口下标](P03_queue/deque/A12_滑动窗口最大值/题解.md) |

**同题换解法。** 以 [A17 背包](P07_vector/动态规划/A17_Knapsack_1/题解.md) 为例，先沿图把容量 5 算到价值 9，再看容量大而总价值小时怎样交换状态维度。每题提供可编译参考程序，另在题解中比较其他思路，用到慢算法时注明适用规模。

## C++20 接口怎么选？

先确定题目要返回什么，再点接口名看起步程序和同目录的题解。表中省略 `std::`。范围算法传入整个容器即可处理全部元素，处理局部区间时仍可传首尾迭代器。

| 题目要求 | 接口与头文件 | 做题时先想清楚 |
|---|---|---|
| 原地移除指定值 | [erase](P07_vector/vector/README.md) · `<vector>` | [C43](P07_vector/vector/C43_移除元素/题目.md) 返回剩余个数，`erase` 返回删除个数 |
| 判断文本开头或结尾 | [starts_with、ends_with](P01_string/README.md) · `<string>` | [C18](P01_string/C18_旋转字符串/题目.md) 的旋转串也可能只在中间出现，需要 `find` |
| 只查键是否存在 | [contains](P06_set/set/README.md) · `<set>` 或 `<map>` | [C27](P06_set/set/C27_两个数组的交集/题目.md) 只查存在性，[C23](P05_map/map/C23_未排序数组中累加和为给定值的最长子数组长度/题目.md) 还要取下标，直接用 `find` |
| 先排序再去重 | [ranges::sort、ranges::unique](P10_algorithm/sort/README.md) · `<algorithm>` | [C52](P10_algorithm/sort/C52_明明的随机数/题目.md) 删除返回的尾段。[C41](P04_pair/C41_等价多米诺骨牌对的数量/题目.md) 先统一骨牌两端的顺序，再排序计数，不能去重 |
| 在有序表里找边界 | [ranges::equal_range](P10_algorithm/lower_upper_bound/README.md) · `<algorithm>` | [C53](P10_algorithm/lower_upper_bound/C53_在排序数组中查找元素的第一个和最后一个位置/题目.md) 返回目标值首末位置的零基下标。[A09](P10_algorithm/lower_upper_bound/A09_整数域二分/题目.md) 查闭区间，两个端点分别用 `lower_bound`、`upper_bound` |
| 二分最小可行答案 | [midpoint](P11_numeric/README.md) · `<numeric>` | [A10](P11_numeric/A10_在D天内送达包裹的能力/题目.md) 中 `lo < hi`，整数中点向第一个参数取整 |
| 找下一个排列 | [ranges::next_permutation](P10_algorithm/next_permutation/README.md) · `<algorithm>` | [C55](P10_algorithm/next_permutation/C55_下一个更大元素III/题目.md) 读 `.found`。[C16](P10_algorithm/next_permutation/C16_套餐内商品的排列顺序/题目.md) 从最小排列开始枚举 |
| 数集合大小、枚举候选站 | [popcount、countr_zero](周末算法备考/01_标准库/07_位运算与进阶工具.md) · `<bit>` | [A30](P07_vector/动态规划/A30_Hamiltonian_Flights/题目.md) 用无符号数表示候选集合，集合非空时再取下标 |

## 同一段输入，为什么要用两种 map 写法？

给定目标和 `K = 2`，数组允许负数。先找出所有和为 2 的非空连续段，再回答下表中的两个问题。

```text
4 2
1 -1 1 2
```

把前 i 项的和记作 `sum`。若某段在 i 结束且和为 k，去掉这一段后，前面剩下的和就是 `sum - k`。两题都用 `find` 查询这个键。返回的是迭代器 `it`，只有当它不等于该表的 `end()` 时，才能读取 `it->second`。

| 题目要什么 | 读到当前位置时查什么 | 查完后怎样记录当前前缀 |
|---|---|---|
| [A07 有多少段](P05_map/map/A07_和为K的子数组/题目.md) | `freq.find(sum - k)` 找此前出现的次数 | `++freq[sum]`，相同的前缀每次都计入 |
| [C23 最长有几项](P05_map/map/C23_未排序数组中累加和为给定值的最长子数组长度/题目.md) | `first.find(sum - k)` 找最早下标 | `first.emplace(sum, i)`，相同的键保留最早的位置 |

<details>
<summary>核对手算，看看覆盖旧位置会错在哪里</summary>

计数题先写 `freq[0] = 1`，表示空前缀出现过一次。求最长时先写 `first.emplace(0, 0)`，表示空前缀位于下标 0。两者都让从第一项开始的区间有机会被找到。

前缀和依次是 `0 1 0 1 3`。前三项各自作为右端时，要查的 −1、−2、−1 都没出现过。处理第 4 项时要查 `3 - 2 = 1`。它在位置 1 和 3 各出现过一次，分别对应区间 [2,4] 和 [4,4]，所以共有 **2 段**，最长 **3 项**。

如果用 `first[sum] = i`，位置 3 会覆盖位置 1，最长长度只算出 1。再用 `0 0`、`K = 0` 检验自己，正确结果为 3 段、最长 2 项。两题都先查后记，避免把当前前缀本身当成更早的前缀。

[回到 map 接口课](P05_map/map/README.md) · [A07 计数推演](P05_map/map/A07_和为K的子数组/题解.md) · [C23 最长长度推演](P05_map/map/C23_未排序数组中累加和为给定值的最长子数组长度/题解.md) · [用 GoogleTest 重现覆盖错误](周末算法备考/00_环境/03_GoogleTest.md)

</details>

## 七章导读与 23 节接口课

点章名看导读，点接口名直接看用法和同目录例题。[七章目录](周末算法备考/01_标准库/README.md)为每节课各选了一道基础题、进阶题和综合题。[完整题库](周末算法备考/题库.md)和[经典题目录](周末算法备考/04_经典/README.md)采用相同顺序，在编辑器的文档大纲里展开任一章就能找到对应的接口课。

例如，从 **04 映射与集合 → map → C23** 进入[题面](P05_map/map/C23_未排序数组中累加和为给定值的最长子数组长度/题目.md)，做完后看[题解](P05_map/map/C23_未排序数组中累加和为给定值的最长子数组长度/题解.md)。要复习相邻题型，点题面里的接口课链接，再从课首页返回所属章。

| 章节 | 接口与数据结构 | 从题意判断 |
|---|---|---|
| [01 输入与数值](周末算法备考/01_标准库/01_输入输出与数值.md) | [cin 与 getline](P15_iostream/README.md) | [一行算一组](P15_iostream/C62_A+B（7）/题目.md)时，没有组数该怎样读到文件结束？ |
| [02 序列与记录](周末算法备考/01_标准库/02_数组与序列.md) | [vector](P07_vector/vector/README.md) · [array](P08_array/README.md) · [pair](P04_pair/README.md) · [tuple](P12_tuple/README.md) | [单点增加](P07_vector/vector/A23_树状数组1/题目.md)和区间求和交替出现，前缀表还合适吗？ |
| [03 字符与字符串](周末算法备考/01_标准库/03_字符串与字符.md) | [cctype](P02_cctype/README.md) · [string](P01_string/README.md) | [匹配成功后](P01_string/A26_kmp算法/题目.md)，还要保留哪些重叠字符？ |
| [04 映射与集合](周末算法备考/01_标准库/04_映射与集合.md) | [map](P05_map/map/README.md) · [multimap](P05_map/multimap/README.md) · [set](P06_set/set/README.md) · [multiset](P06_set/multiset/README.md) | [滑动窗口](P06_set/multiset/M10_滑动窗口中位数/题目.md)里移出一个 2，怎样留下另一个 2？ |
| [05 栈、队列与堆](周末算法备考/01_标准库/05_栈队列与堆.md) | [stack](P09_stack/README.md) · [queue](P03_queue/queue/README.md) · [deque](P03_queue/deque/README.md) · [priority_queue](P03_queue/priority_queue/README.md) | [随时查询第 k 大](P03_queue/priority_queue/C37_数据流中的第K大元素/题目.md)时，最小堆里应该留谁？ |
| [06 排序、二分与数值算法](周末算法备考/01_标准库/06_排序与常用算法.md) | [sort 与 copy](P10_algorithm/sort/README.md) · [lower_bound 与 upper_bound](P10_algorithm/lower_upper_bound/README.md) · [min 与 max](P10_algorithm/min_max/README.md) · [gcd、accumulate 与 iota](P11_numeric/README.md) | [有序表查闭区间](P10_algorithm/lower_upper_bound/A09_整数域二分/题目.md)，怎样把与右端相等的值都算进去？ |
| [07 排列、链表、位集合与动态规划](周末算法备考/01_标准库/07_位运算与进阶工具.md) | [next_permutation](P10_algorithm/next_permutation/README.md) · [list 与 unordered_map](P13_list/README.md) · [bitset](P14_bitset/README.md) · [vector 与动态规划](P07_vector/动态规划/README.md) | [每件物品只能选一次](P07_vector/动态规划/A17_Knapsack_1/题目.md)时，容量应正序还是倒序更新？ |

## 跨章节练习

- **图论与树**　[23 道图与树练习](周末算法备考/图论.md)已计入题库。先从 [C44 建邻接表](P07_vector/vector/C44_Adjacency_List/题目.md)开始，再按边权区分 [A14 八方向等步长](P03_queue/queue/A14_二进制矩阵中的最短路径/题目.md)、[A36 移除障碍的代价为 0 或 1](P03_queue/deque/A36_到达角落需要移除障碍物的最小数目/题目.md)、[A16 一般非负权](P03_queue/priority_queue/A16_单源最短路径（标准版）/题目.md)和 [C11 含负边](P07_vector/vector/C11_Single_source_shortest_path_negative_weights/题目.md)。
- **动态规划**　从 [C45 爬楼梯](P07_vector/动态规划/C45_爬楼梯/题目.md)学会定义状态，再试 [C46 网格路径](P07_vector/动态规划/C46_最小路径和/题目.md)和 [A17 背包](P07_vector/动态规划/A17_Knapsack_1/题目.md)。另有[动态规划专题大纲](Dynamic_Programming/大纲.md)，规划 10 章，目前可读[第 1 章 · 正则表达式匹配](Dynamic_Programming/P01_正则表达式匹配：从困难题建立%20DP%20总视角.md)。该章使用 `Solution::isMatch`，单独阅读，不计入 112 题。
- **读图推演**　[按题型挑一幅图](周末算法备考/样例推演.md)，先猜下一步，再看图。以 [A04 两数之和](P05_map/map/A04_两数之和/题目.md) 为例，目标是 9，遇到下标 3 的 7 时，表里应该查哪个键？[放大原图](P05_map/map/assets/A04.svg) · [核对题解](P05_map/map/A04_两数之和/题解.md)

![两数之和先查补数再登记下标](P05_map/map/assets/A04.svg)

## 在本机验证

[Windows 环境图解](周末算法备考/00_环境/README.md)含 18 张 1920×1080 截图。练习工程用 C23 演示离线样例与 GoogleTest，首次配置 GoogleTest 需要联网。本地按题面给出的输入运行。在线提交前请核对页面要求的接口。

题库自测需要 Python 3.9+ 和 PATH 中支持 C++20 的 `g++`。随书脚本使用 `-std=c++20`，已在 Windows 的 GCC 14.2.0 上验证。考场先核对可选语言标准，允许 STL 仍需确认编译器和标准库支持所用接口。在仓库根目录打开 PowerShell，保留接口目录和 `周末算法备考` 的相对位置，只运行自己信任的代码。

```powershell
# 先检查 C23 的参考程序，再对照自己的单文件解法
python .\周末算法备考\自测.py C23
python .\周末算法备考\自测.py C23 .\我的解法.cpp

# 检查题目、链接、接口对应关系及 23 个起步程序
python .\周末算法备考\自测.py CHECK

# 运行 23 个对照实验，观察输入、容量与操作顺序造成的差异
python .\周末算法备考\接口实验.py ALL

# 先完成 CHECK，再编译 112 份参考程序并运行样例和补测
python .\周末算法备考\自测.py ALL
```

准备扩充题库时，请对照[内容规范](周末算法备考/内容规范.md)。参考程序通过当前用例后，还要检查题意、复杂度、边界和反例。题型与模拟时间供自主训练使用，未绑定特定考试机构的考纲。
