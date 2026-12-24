# 从一个标准库接口开始练习

[仓库首页](../../README.md) · [备考总览](../README.md) · [按题意选方法](../选型与反例.md) · [按题名找](../题库.md) · [图论与树](../图论.md) · [模拟卷](../03_模拟/README.md)

七章共 23 节接口课。点章名看本章导读，点表格第一列进入接口课，先运行起步程序，核对返回值和边界。遇到新题，先回答第二列的问题，再沿后三列各做一道代表题。

## [01 输入与数值](01_输入输出与数值.md)

| 接口与数据结构 | 先判断什么 | 基础 | 进阶 | 综合 |
|---|---|---|---|---|
| [cin 与 getline](../../P15_iostream/README.md) | 一组数据靠字段数、换行还是文件结尾划分？ | [C61 A+B(1)](../../P15_iostream/C61_读到文件结束的两数之和/题目.md) | [C62 A+B(7)](../../P15_iostream/C62_逐行求和/题目.md) | [M05 最长连续递增序列](../../P15_iostream/M05_最长连续上升段/题目.md) |

## [02 序列与记录](02_数组与序列.md)

| 接口与数据结构 | 先判断什么 | 基础 | 进阶 | 综合 |
|---|---|---|---|---|
| [vector](../../P07_vector/vector/README.md) | 数据是一次建好、批量修改，还是边改边查？ | [C43 移除元素](../../P07_vector/vector/C43_原地删除指定值/题目.md) | [A06 航班预订统计](../../P07_vector/vector/A06_差分数组/题目.md) | [A23 【模板】树状数组 1](../../P07_vector/vector/A23_树状数组/题目.md) |
| [array](../../P08_array/README.md) | 字母作下标，格中存频次、最近位置还是子节点编号？ | [C21 有效的字母异位词](../../P08_array/C21_有效异位词/题目.md) | [C22 找到字符串中所有字母异位词](../../P08_array/C22_找出全部异位词起点/题目.md) | [A27 【模板】字典树 / Trie](../../P08_array/A27_Trie前缀计数/题目.md) |
| [pair](../../P04_pair/README.md) | 两个字段能否互换？比较记录前要先统一顺序吗？ | [C41 等价多米诺骨牌对的数量](../../P04_pair/C41_坐标排序去重/题目.md) | [C03 合并区间](../../P04_pair/C03_合并区间/题目.md) | [C42 用最少数量的箭引爆气球](../../P04_pair/C42_区间最少放点/题目.md) |
| [tuple](../../P12_tuple/README.md) | 三个字段中，哪一个最先决定处理顺序？ | [C50 【NOIP 2007 普及组】 奖学金](../../P12_tuple/C50_多字段成绩排序/题目.md) | [C51 Room Allocation](../../P12_tuple/C51_最少会议室与编号分配/题目.md) | [A22 【模板】最小生成树](../../P12_tuple/A22_Kruskal最小生成树/题目.md) |

## [03 字符与字符串](03_字符串与字符.md)

| 接口与数据结构 | 先判断什么 | 基础 | 进阶 | 综合 |
|---|---|---|---|---|
| [cctype](../../P02_cctype/README.md) | 符号出现时是拒绝、跳过，还是结束一个词？ | [C20 有效单词](../../P02_cctype/C20_合法标识符/题目.md) | [C19 验证回文串](../../P02_cctype/C19_忽略标点的回文/题目.md) | [A01 最常见的单词](../../P02_cctype/A01_字符清洗与分词/题目.md) |
| [string](../../P01_string/README.md) | 要匹配顺序、覆盖次数，还是允许编辑？ | [C18 旋转字符串](../../P01_string/C18_字符串旋转判定/题目.md) | [C17 最长回文子串](../../P01_string/C17_最长回文子串/题目.md) | [A26 kmp算法](../../P01_string/A26_KMP重叠匹配/题目.md) |

## [04 映射与集合](04_映射与集合.md)

| 接口与数据结构 | 先判断什么 | 基础 | 进阶 | 综合 |
|---|---|---|---|---|
| [set](../../P06_set/set/README.md) | 重复出现还会改变答案吗？ | [M01 第一个出现两次的字母](../../P06_set/set/M01_首次重复签到/题目.md) | [C27 两个数组的交集](../../P06_set/set/C27_集合交集去重/题目.md) | [C28 最长连续序列](../../P06_set/set/C28_最长连续整数序列/题目.md) |
| [map](../../P05_map/map/README.md) | 同一键重复出现，应累加、记首次，还是覆盖？ | [A03 合并表记录](../../P05_map/map/A03_有序频数统计/题目.md) | [A04 两数之和](../../P05_map/map/A04_两数之和/题目.md) | [M02 将区间分为最少组数](../../P05_map/map/M02_扫描线与同时在场人数/题目.md) |
| [multimap](../../P05_map/multimap/README.md) | 同键的每条记录都要保留吗？读完以后还需要它吗？ | [C13 字母异位词分组](../../P05_map/multimap/C13_一键多条报名记录/题目.md) | [C25 成绩排序](../../P05_map/multimap/C25_稳定分数榜区间查询/题目.md) | [C26 拼车](../../P05_map/multimap/C26_任务按时刻批量执行/题目.md) |
| [multiset](../../P06_set/multiset/README.md) | 有重复值时，怎样找预算内最大值、查询值域或只移除一份？ | [C29 Concert Tickets](../../P06_set/multiset/C29_音乐会售票/题目.md) | [C30 存在重复元素 III](../../P06_set/multiset/C30_动态最近邻/题目.md) | [M10 滑动窗口中位数](../../P06_set/multiset/M10_滑动窗口中位数/题目.md) |

## [05 栈、队列与堆](05_栈队列与堆.md)

| 接口与数据结构 | 先判断什么 | 基础 | 进阶 | 综合 |
|---|---|---|---|---|
| [stack](../../P09_stack/README.md) | 新元素到来时，最近的哪一项还没处理完？ | [C01 有效的括号](../../P09_stack/C01_有效括号/题目.md) | [A11 每日温度](../../P09_stack/A11_每日温度/题目.md) | [A31 表达式求值](../../P09_stack/A31_四则表达式求值/题目.md) |
| [queue](../../P03_queue/queue/README.md) | 先发现就能确定最少步数吗？同一位置还需分状态吗？ | [C31 约瑟夫问题](../../P03_queue/queue/C31_约瑟夫环报数出列/题目.md) | [A14 二进制矩阵中的最短路径](../../P03_queue/queue/A14_迷宫最短路/题目.md) | [C12 Tree Diameter](../../P03_queue/queue/C12_树的直径/题目.md) |
| [deque](../../P03_queue/deque/README.md) | 哪一端表示过期，哪一端表示不可能再赢？ | [C34 设计循环双端队列](../../P03_queue/deque/C34_双端排队模拟/题目.md) | [A12 滑动窗口最大值](../../P03_queue/deque/A12_滑动窗口最大值/题目.md) | [M11 和至少为 K 的最短子数组](../../P03_queue/deque/M11_和至少为K的最短子数组/题目.md) |
| [priority_queue](../../P03_queue/priority_queue/README.md) | 每次拿走的是全局最小值，还是前 k 大里的最小值？ | [C36 【NOIP 2004 提高组】 合并果子](../../P03_queue/priority_queue/C36_合并果子/题目.md) | [C38 合并 K 个升序链表](../../P03_queue/priority_queue/C38_多路归并/题目.md) | [A16 【模板】单源最短路径（标准版）](../../P03_queue/priority_queue/A16_Dijkstra单源最短路/题目.md) |

## [06 排序、二分与数值算法](06_排序与常用算法.md)

| 接口与数据结构 | 先判断什么 | 基础 | 进阶 | 综合 |
|---|---|---|---|---|
| [sort 与 copy](../../P10_algorithm/sort/README.md) | 排序后还能恢复题目要求的信息吗？ | [C52 明明的随机数](../../P10_algorithm/sort/C52_排序去重/题目.md) | [C64 救生艇](../../P10_algorithm/sort/C64_救生艇最少数量/题目.md) | [A33 逆序对](../../P10_algorithm/sort/A33_归并统计逆序对/题目.md) |
| [lower_bound 与 upper_bound](../../P10_algorithm/lower_upper_bound/README.md) | 在有序表里，等于目标的元素应算在哪一边？ | [C53 在排序数组中查找元素的第一个和最后一个位置](../../P10_algorithm/lower_upper_bound/C53_有序数组的首末位置/题目.md) | [C63 找到 K 个最接近的元素](../../P10_algorithm/lower_upper_bound/C63_最近的有序数/题目.md) | [A19 最长递增子序列](../../P10_algorithm/lower_upper_bound/A19_最长递增子序列/题目.md) |
| [min 与 max](../../P10_algorithm/min_max/README.md) | 最优值取决于过去最低点、上一步，还是左右两边？ | [C54 买卖股票的最佳时机](../../P10_algorithm/min_max/C54_一次买卖的最大利润/题目.md) | [C02 最大子数组和](../../P10_algorithm/min_max/C02_最大子数组和/题目.md) | [C04 接雨水](../../P10_algorithm/min_max/C04_接雨水/题目.md) |
| [gcd、accumulate 与 iota](../../P11_numeric/README.md) | 要求公约数、求和，还是填连续编号？ | [C49 卡牌分组](../../P11_numeric/C49_多个整数的最大公约数/题目.md) | [A10 在 D 天内送达包裹的能力](../../P11_numeric/A10_二分答案求最低运力/题目.md) | [M07 修复公路](../../P11_numeric/M07_最早全线连通/题目.md) |

## [07 排列、链表、位集合与动态规划](07_位运算与进阶工具.md)

| 接口与数据结构 | 先判断什么 | 基础 | 进阶 | 综合 |
|---|---|---|---|---|
| [next_permutation](../../P10_algorithm/next_permutation/README.md) | 从原顺序接着走，还是从字典序最小的顺序出发？ | [C55 下一个更大元素 III](../../P10_algorithm/next_permutation/C55_下一个更大的数/题目.md) | [C16 套餐内商品的排列顺序](../../P10_algorithm/next_permutation/C16_含重复字符的全排列/题目.md) | [C56 Travel](../../P10_algorithm/next_permutation/C56_最短巡回路线/题目.md) |
| [list 与 unordered_map](../../P13_list/README.md) | 你能否直接定位要移动的节点？ | [C57 Broken Keyboard (a.k.a. Beiju Text)](../../P13_list/C57_破损键盘/题目.md) | [C58 Insert or Erase](../../P13_list/C58_队列调位/题目.md) | [C14 LRU 缓存](../../P13_list/C14_LRU缓存/题目.md) |
| [bitset](../../P14_bitset/README.md) | 位号代表数组中的值、可凑出的总和，还是可到达的课程？ | [C59 多个数组求交集](../../P14_bitset/C59_共同关注人数/题目.md) | [C15 分割等和子集](../../P14_bitset/C15_分割等和子集/题目.md) | [C60 课程表 IV](../../P14_bitset/C60_有向图可达性/题目.md) |
| [vector 与动态规划](../../P07_vector/动态规划/README.md) | 同一个下标在覆盖前后分别代表哪一轮？ | [C45 爬楼梯](../../P07_vector/动态规划/C45_爬楼梯/题目.md) | [A17 Knapsack 1](../../P07_vector/动态规划/A17_0-1背包/题目.md) | [A29 Slimes](../../P07_vector/动态规划/A29_区间DP合并石堆/题目.md) |
