# C++17 机考 · 从标准库接口到经典题型

第一次用 VS Code 练题？从[配置编译环境和 GoogleTest](周末算法备考/00_环境/README.md)开始。先离线编译 C23，再用测试视图找出覆盖最早下标的错误。

[按接口学](周末算法备考/01_标准库/README.md)　·　[按题名找](周末算法备考/题库.md)　·　[图论与树](周末算法备考/图论.md)　·　[模拟卷](周末算法备考/03_模拟/README.md)

打开一个接口目录，先看最小用法，再看它能解决哪些题。题目、题解、可提交的 `.cpp` 放在该接口下的同一个题号目录里。全套采用 C++17 标准输入输出，允许 STL。共 [64 道经典题](周末算法备考/04_经典/README.md)、[36 道专项](周末算法备考/02_专项/README.md) 和 [12 道模拟题](周末算法备考/03_模拟/README.md)。

## 同样在找一个数，为什么用法不同？

- [map · find 和 try_emplace](P05_map/map/README.md)　读到 7，要找先前出现过的 2。若 2 有两个下标，怎么保留最早那个？试做 [两数之和](P05_map/map/A04_两数之和/题目.md)。
- [multiset · find 和 erase](P06_set/multiset/README.md)　移出窗口的那个 2，另一个还得留下来。试做 [滑动窗口中位数](P06_set/multiset/M10_滑动窗口中位数/题目.md)。
- [lower_bound 和 upper_bound](P10_algorithm/lower_upper_bound/README.md)　如果数据早已排序，又要一次次统计闭区间内的个数，找两个边界即可。试做 [有序区间计数](P10_algorithm/lower_upper_bound/A09_有序区间计数/题目.md)。

![两数之和如何保留最早位置](P05_map/map/assets/A04.svg)

## 23 节接口课 · 按题型递进

选择左侧接口学习用法，或直接点后三列的代表题。每节课都列出了对应的全部例题、题解和程序。难度以本节的学习顺序为准。

| 接口与数据结构 | 先判断什么 | 基础 | 进阶 | 综合 |
|---|---|---|---|---|
| [cin 与 getline](P15_iostream/README.md) | 一组数据靠字段数、换行还是文件结尾划分？ | [C61 读到文件结束的两数之和](P15_iostream/C61_读到文件结束的两数之和/题目.md) | [C62 逐行求和](P15_iostream/C62_逐行求和/题目.md) | [M05 最长连续上升段](P15_iostream/M05_最长连续上升段/题目.md) |
| [vector](P07_vector/vector/README.md) | 数据是一次建好、批量修改，还是边改边查？ | [C43 原地删除指定值](P07_vector/vector/C43_原地删除指定值/题目.md) | [A06 差分数组](P07_vector/vector/A06_差分数组/题目.md) | [A23 树状数组](P07_vector/vector/A23_树状数组/题目.md) |
| [array](P08_array/README.md) | 字母作下标，格中存频次、最近位置还是子节点编号？ | [C21 有效异位词](P08_array/C21_有效异位词/题目.md) | [C22 找出全部异位词起点](P08_array/C22_找出全部异位词起点/题目.md) | [A27 Trie前缀计数](P08_array/A27_Trie前缀计数/题目.md) |
| [pair](P04_pair/README.md) | 区间题是求并集、命中所有区间，还是选最多场次？ | [C41 坐标排序去重](P04_pair/C41_坐标排序去重/题目.md) | [C03 合并区间](P04_pair/C03_合并区间/题目.md) | [C42 区间最少放点](P04_pair/C42_区间最少放点/题目.md) |
| [tuple](P12_tuple/README.md) | 三个字段中，哪一个最先决定处理顺序？ | [C50 多字段成绩排序](P12_tuple/C50_多字段成绩排序/题目.md) | [C51 最少会议室与编号分配](P12_tuple/C51_最少会议室与编号分配/题目.md) | [A22 Kruskal最小生成树](P12_tuple/A22_Kruskal最小生成树/题目.md) |
| [cctype](P02_cctype/README.md) | 符号出现时是拒绝、跳过，还是结束一个词？ | [C20 合法标识符](P02_cctype/C20_合法标识符/题目.md) | [C19 忽略标点的回文](P02_cctype/C19_忽略标点的回文/题目.md) | [A01 字符清洗与分词](P02_cctype/A01_字符清洗与分词/题目.md) |
| [string](P01_string/README.md) | 要匹配顺序、覆盖次数，还是允许编辑？ | [C18 字符串旋转判定](P01_string/C18_字符串旋转判定/题目.md) | [C17 最长回文子串](P01_string/C17_最长回文子串/题目.md) | [A26 KMP重叠匹配](P01_string/A26_KMP重叠匹配/题目.md) |
| [set](P06_set/set/README.md) | 重复出现还会改变答案吗？ | [M01 首次重复签到](P06_set/set/M01_首次重复签到/题目.md) | [C27 集合交集去重](P06_set/set/C27_集合交集去重/题目.md) | [C28 最长连续整数序列](P06_set/set/C28_最长连续整数序列/题目.md) |
| [map](P05_map/map/README.md) | 同一键重复出现，应累加、记首次，还是覆盖？ | [A03 有序频数统计](P05_map/map/A03_有序频数统计/题目.md) | [A04 两数之和](P05_map/map/A04_两数之和/题目.md) | [M02 扫描线与同时在场人数](P05_map/map/M02_扫描线与同时在场人数/题目.md) |
| [multimap](P05_map/multimap/README.md) | 同键的每条记录都要保留吗？读完以后还需要它吗？ | [C13 一键多条报名记录](P05_map/multimap/C13_一键多条报名记录/题目.md) | [C25 稳定分数榜区间查询](P05_map/multimap/C25_稳定分数榜区间查询/题目.md) | [C26 任务按时刻批量执行](P05_map/multimap/C26_任务按时刻批量执行/题目.md) |
| [multiset](P06_set/multiset/README.md) | 每次取走一份，下一次还要利用有序性吗？ | [C29 音乐会售票](P06_set/multiset/C29_音乐会售票/题目.md) | [C30 动态最近邻](P06_set/multiset/C30_动态最近邻/题目.md) | [M10 滑动窗口中位数](P06_set/multiset/M10_滑动窗口中位数/题目.md) |
| [stack](P09_stack/README.md) | 新元素到来时，最近的哪一项还没处理完？ | [C01 有效括号](P09_stack/C01_有效括号/题目.md) | [A11 每日温度](P09_stack/A11_每日温度/题目.md) | [A31 四则表达式求值](P09_stack/A31_四则表达式求值/题目.md) |
| [queue](P03_queue/queue/README.md) | 先发现就能确定最少步数吗？同一位置还需分状态吗？ | [C31 约瑟夫环报数出列](P03_queue/queue/C31_约瑟夫环报数出列/题目.md) | [A14 迷宫最短路](P03_queue/queue/A14_迷宫最短路/题目.md) | [C12 树的直径](P03_queue/queue/C12_树的直径/题目.md) |
| [deque](P03_queue/deque/README.md) | 哪一端表示过期，哪一端表示不可能再赢？ | [C34 双端排队模拟](P03_queue/deque/C34_双端排队模拟/题目.md) | [A12 滑动窗口最大值](P03_queue/deque/A12_滑动窗口最大值/题目.md) | [M11 和至少为K的最短子数组](P03_queue/deque/M11_和至少为K的最短子数组/题目.md) |
| [priority_queue](P03_queue/priority_queue/README.md) | 每次拿走的是全局最小值，还是前 k 大里的最小值？ | [C36 合并果子](P03_queue/priority_queue/C36_合并果子/题目.md) | [C38 多路归并](P03_queue/priority_queue/C38_多路归并/题目.md) | [A16 Dijkstra单源最短路](P03_queue/priority_queue/A16_Dijkstra单源最短路/题目.md) |
| [sort 与 copy](P10_algorithm/sort/README.md) | 排序后还能恢复题目要求的信息吗？ | [C52 排序去重](P10_algorithm/sort/C52_排序去重/题目.md) | [C64 救生艇最少数量](P10_algorithm/sort/C64_救生艇最少数量/题目.md) | [A33 归并统计逆序对](P10_algorithm/sort/A33_归并统计逆序对/题目.md) |
| [lower_bound 与 upper_bound](P10_algorithm/lower_upper_bound/README.md) | 在有序表里，等于目标的元素应算在哪一边？ | [C53 有序数组的首末位置](P10_algorithm/lower_upper_bound/C53_有序数组的首末位置/题目.md) | [C63 最近的有序数](P10_algorithm/lower_upper_bound/C63_最近的有序数/题目.md) | [A19 最长递增子序列](P10_algorithm/lower_upper_bound/A19_最长递增子序列/题目.md) |
| [min 与 max](P10_algorithm/min_max/README.md) | 最优值取决于过去最低点、上一步，还是左右两边？ | [C54 一次买卖的最大利润](P10_algorithm/min_max/C54_一次买卖的最大利润/题目.md) | [C02 最大子数组和](P10_algorithm/min_max/C02_最大子数组和/题目.md) | [C04 接雨水](P10_algorithm/min_max/C04_接雨水/题目.md) |
| [accumulate 与 iota](P11_numeric/README.md) | 累加器保存的是和、公约数，还是给另一算法的初值？ | [C49 多个整数的最大公约数](P11_numeric/C49_多个整数的最大公约数/题目.md) | [A10 二分答案求最低运力](P11_numeric/A10_二分答案求最低运力/题目.md) | [M07 最早全线连通](P11_numeric/M07_最早全线连通/题目.md) |
| [next_permutation](P10_algorithm/next_permutation/README.md) | 从原顺序接着走，还是从字典序最小的顺序出发？ | [C55 下一个更大的数](P10_algorithm/next_permutation/C55_下一个更大的数/题目.md) | [C16 含重复字符的全排列](P10_algorithm/next_permutation/C16_含重复字符的全排列/题目.md) | [C56 最短巡回路线](P10_algorithm/next_permutation/C56_最短巡回路线/题目.md) |
| [list 与 unordered_map](P13_list/README.md) | 你能否直接定位要移动的节点？ | [C57 破损键盘](P13_list/C57_破损键盘/题目.md) | [C58 队列调位](P13_list/C58_队列调位/题目.md) | [C14 LRU缓存](P13_list/C14_LRU缓存/题目.md) |
| [bitset](P14_bitset/README.md) | 位号代表编号、总和，还是可到达的终点？ | [C59 共同关注人数](P14_bitset/C59_共同关注人数/题目.md) | [C15 分割等和子集](P14_bitset/C15_分割等和子集/题目.md) | [C60 有向图可达性](P14_bitset/C60_有向图可达性/题目.md) |
| [vector 与动态规划](P07_vector/动态规划/README.md) | 同一个下标在覆盖前后分别代表哪一轮？ | [C45 爬楼梯](P07_vector/动态规划/C45_爬楼梯/题目.md) | [A17 0-1背包](P07_vector/动态规划/A17_0-1背包/题目.md) | [A29 区间DP合并石堆](P07_vector/动态规划/A29_区间DP合并石堆/题目.md) |

## 按考试安排练习

[周末计划与 7 章标准库](周末算法备考/README.md)　·　[64 道经典题](周末算法备考/04_经典/README.md)　·　[36 道专项](周末算法备考/02_专项/README.md)　·　[选型与反例](周末算法备考/选型与反例.md)　·　[交卷检查](周末算法备考/考前检查.md)

两套 90 分钟卷和一套 120 分钟挑战卷共 12 题。想计时，直接从[试卷](周末算法备考/03_模拟/README.md)开始。

## 本地自测

请保留 `P01_string` 至 `P15_iostream` 和 `周末算法备考` 的目录结构。在仓库根目录运行，需要 Python 3.9+ 和 `g++`。只运行自己信任的代码。

```powershell
# 先验证一道题的参考答案，再测自己的解法
python .\周末算法备考\自测.py A04
python .\周末算法备考\自测.py A04 .\我的解法.cpp

# 核对题库关联，编译并运行 23 个接口起步程序
python .\周末算法备考\自测.py CHECK

# 先做上述检查，再运行 112 份参考程序
python .\周末算法备考\自测.py ALL
```

整理或扩充题库时，按[题面、答案与接口课的验收要求](周末算法备考/内容规范.md)检查。单题自测仍可单独运行。
