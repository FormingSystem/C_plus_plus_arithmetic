# C++17 机考 · 从标准库接口到经典题型

[按接口学](周末算法备考/01_标准库/README.md)　·　[按题名找](周末算法备考/题库.md)　·　[图论与树](周末算法备考/图论.md)　·　[模拟卷](周末算法备考/03_模拟/README.md)

打开一个接口目录，先看最小用法，再看它能解决哪些题。题目、题解、可提交的 `.cpp` 放在该接口下的同一个题号目录里。全套使用标准输入输出，允许 STL。

## 同样在找一个数，为什么用法不同？

- [map · find 和 try_emplace](P05_map/map/README.md)　读到 7，要找先前出现过的 2。若 2 有两个下标，怎么保留最早那个？试做 [两数之和](P05_map/map/A04_两数之和/题目.md)。
- [multiset · find 和 erase](P06_set/multiset/README.md)　移出窗口的那个 2，另一个还得留下来。试做 [滑动窗口中位数](P06_set/multiset/M10_滑动窗口中位数/题目.md)。
- [lower_bound 和 upper_bound](P10_algorithm/lower_upper_bound/README.md)　如果数据早已排序，又要一次次统计闭区间内的个数，找两个边界即可。试做 [有序区间计数](P10_algorithm/lower_upper_bound/A09_有序区间计数/题目.md)。

![两数之和如何保留最早位置](P05_map/map/assets/A04.svg)

## 在接口旁边练习

| 打开接口课 | 先问自己 | 直接读题 |
|---|---|---|
| [string](P01_string/README.md) | substr 的第二个参数是长度还是结束下标？ | [最小覆盖子串](P01_string/C05_最小覆盖子串/题目.md) |
| [cctype](P02_cctype/README.md) | 读到 `A-a`，连字符应该断词还是保留？ | [字符清洗与分词](P02_cctype/A01_字符清洗与分词/题目.md) |
| [queue](P03_queue/queue/README.md) | 同一步到达的格子，怎样排在下一层前面？ | [迷宫最短路](P03_queue/queue/A14_迷宫最短路/题目.md) |
| [deque](P03_queue/deque/README.md) | 队头和队尾分别应该淘汰谁？ | [滑动窗口最大值](P03_queue/deque/A12_滑动窗口最大值/题目.md) |
| [priority_queue](P03_queue/priority_queue/README.md) | 先处理编号小的站，还是费用低的站？ | [Dijkstra单源最短路](P03_queue/priority_queue/A16_Dijkstra单源最短路/题目.md) |
| [pair](P04_pair/README.md) | 两个时间放进 pair，哪个写在前面？ | [活动选择](P04_pair/A13_活动选择/题目.md) |
| [map](P05_map/map/README.md) | 同一个数出现三次，想要次数还是首次位置？ | [两数之和](P05_map/map/A04_两数之和/题目.md) |
| [multimap](P05_map/multimap/README.md) | 课程号相同，怎样逐条读回报名记录？ | [一键多条报名记录](P05_map/multimap/C13_一键多条报名记录/题目.md) |
| [set](P06_set/set/README.md) | 如何在一次插入中判断是否重复？ | [首次重复签到](P06_set/set/M01_首次重复签到/题目.md) |
| [multiset](P06_set/multiset/README.md) | 窗口滑出一个 8，另一个还能保留吗？ | [滑动窗口中位数](P06_set/multiset/M10_滑动窗口中位数/题目.md) |
| [vector](P07_vector/vector/README.md) | 分配了空间，就能用下标写入吗？ | [静态区间和](P07_vector/vector/A05_静态区间和/题目.md) |
| [vector 与动态规划](P07_vector/动态规划/README.md) | 一件重量为 2 的装备能否使用两次？ | [0-1背包](P07_vector/动态规划/A17_0-1背包/题目.md) |
| [array](P08_array/README.md) | 最近一次出现的位置没有记录时应该填什么？ | [无重复字符的最长子串](P08_array/A08_无重复字符的最长子串/题目.md) |
| [stack](P09_stack/README.md) | 读到一个右括号时先检查哪一项？ | [有效括号](P09_stack/C01_有效括号/题目.md) |
| [sort 与 copy](P10_algorithm/sort/README.md) | 排序能保留相同元素原来的次序吗？ | [多关键字排名](P10_algorithm/sort/A02_多关键字排名/题目.md) |
| [lower_bound 与 upper_bound](P10_algorithm/lower_upper_bound/README.md) | 分数恰好等于上限时，最后一个也算吗？ | [有序区间计数](P10_algorithm/lower_upper_bound/A09_有序区间计数/题目.md) |
| [min 与 max](P10_algorithm/min_max/README.md) | 只想要最大值，为什么要保存两个量？ | [最大子数组和](P10_algorithm/min_max/C02_最大子数组和/题目.md) |
| [next_permutation](P10_algorithm/next_permutation/README.md) | 输入已经是最大排列，还能列全吗？ | [含重复字符的全排列](P10_algorithm/next_permutation/C16_含重复字符的全排列/题目.md) |
| [accumulate 与 iota](P11_numeric/README.md) | 两个十亿再加十亿，怎样保证累加过程不溢出？ | [二分答案求最低运力](P11_numeric/A10_二分答案求最低运力/题目.md) |
| [tuple](P12_tuple/README.md) | 一条边有三个量，怎样让最小报价排在前面？ | [Kruskal最小生成树](P12_tuple/A22_Kruskal最小生成树/题目.md) |
| [list 与 unordered_map](P13_list/README.md) | 缓存命中，怎样把这一项移到最前而不重新找位置？ | [LRU缓存](P13_list/C14_LRU缓存/题目.md) |
| [bitset](P14_bitset/README.md) | 只能选一次的物品能组成哪些和？ | [分割等和子集](P14_bitset/C15_分割等和子集/题目.md) |
| [cin 与 getline](P15_iostream/README.md) | 读完一个整数后，下一行恰好是空行怎么办？ | [最长连续上升段](P15_iostream/M05_最长连续上升段/题目.md) |

## 按考试安排练习

[周末计划与 7 章标准库](周末算法备考/README.md)　·　[16 道经典题](周末算法备考/04_经典/README.md)　·　[36 道专项](周末算法备考/02_专项/README.md)　·　[选型与反例](周末算法备考/选型与反例.md)　·　[交卷检查](周末算法备考/考前检查.md)

两套 90 分钟卷和一套 120 分钟挑战卷共 12 题。想计时，直接从[试卷](周末算法备考/03_模拟/README.md)开始。

## 本地自测

请保留 `P01_string` 至 `P15_iostream` 和 `周末算法备考` 的目录结构。在仓库根目录运行，需要 Python 3.9+ 和 `g++`。只运行自己信任的代码。

```powershell
# 先验证一道题的参考答案，再测自己的解法
python .\周末算法备考\自测.py A04
python .\周末算法备考\自测.py A04 .\我的解法.cpp

# 运行 64 份参考程序
python .\周末算法备考\自测.py ALL
```
