# 16 道经典题型

[首页](../../README.md)　·　[按接口学](../01_标准库/README.md)　·　[按题名找](../题库.md)　·　[图论与树](../图论.md)　·　[模拟卷](../03_模拟/README.md)

先点题名读输入输出，自己写一遍。卡在某一步时点右侧的接口名，回到用法、样例和图解。同型练习放在同一个接口目录下。

## 栈、区间与双指针

| 题面、解答与程序 | 任务 | 在哪里学这一步 |
|---|---|---|
| [C01 有效括号](../../P09_stack/C01_有效括号/题目.md)　[题解](../../P09_stack/C01_有效括号/题解.md) · [C++](../../P09_stack/C01_有效括号/C01.cpp) · [图解](../../P09_stack/assets/C01.svg) | 三类括号能否正确配对并嵌套，空行也要判断。 | [stack](../../P09_stack/README.md) · `push、top、pop` |
| [C02 最大子数组和](../../P10_algorithm/min_max/C02_最大子数组和/题目.md)　[题解](../../P10_algorithm/min_max/C02_最大子数组和/题解.md) · [C++](../../P10_algorithm/min_max/C02_最大子数组和/C02.cpp) · [图解](../../P10_algorithm/min_max/assets/C02.svg) | 求一段非空连续区间的最大和，允许全部为负。 | [min 与 max](../../P10_algorithm/min_max/README.md) · `max` |
| [C03 合并区间](../../P04_pair/C03_合并区间/题目.md)　[题解](../../P04_pair/C03_合并区间/题解.md) · [C++](../../P04_pair/C03_合并区间/C03.cpp) · [图解](../../P04_pair/assets/C03.svg) | 合并所有相交的闭区间，共用端点也要合并。 | [pair](../../P04_pair/README.md) · `first、second、sort` |
| [C04 接雨水](../../P10_algorithm/min_max/C04_接雨水/题目.md)　[题解](../../P10_algorithm/min_max/C04_接雨水/题解.md) · [C++](../../P10_algorithm/min_max/C04_接雨水/C04.cpp) · [图解](../../P10_algorithm/min_max/assets/C04.svg) | 单位宽的柱间下雨后能留下多少水。 | [min 与 max](../../P10_algorithm/min_max/README.md) · `max、下标` |

## 字符串与动态规划

| 题面、解答与程序 | 任务 | 在哪里学这一步 |
|---|---|---|
| [C05 最小覆盖子串](../../P01_string/C05_最小覆盖子串/题目.md)　[题解](../../P01_string/C05_最小覆盖子串/题解.md) · [C++](../../P01_string/C05_最小覆盖子串/C05.cpp) · [图解](../../P01_string/assets/C05.svg) | 找覆盖所需字符及其重复次数的最短子串，并列取最左。 | [string](../../P01_string/README.md) · `substr、下标` |
| [C06 编辑距离](../../P01_string/C06_编辑距离/题目.md)　[题解](../../P01_string/C06_编辑距离/题解.md) · [C++](../../P01_string/C06_编辑距离/C06.cpp) · [图解](../../P01_string/assets/C06.svg) | 插入、删除、替换单个字符各花一步，求最少步数。 | [string](../../P01_string/README.md) · `size、下标、min` |
| [C15 分割等和子集](../../P14_bitset/C15_分割等和子集/题目.md)　[题解](../../P14_bitset/C15_分割等和子集/题解.md) · [C++](../../P14_bitset/C15_分割等和子集/C15.cpp) · [图解](../../P14_bitset/assets/C15.svg) | 把正整数按位置分成两组，要求总和相等。 | [bitset](../../P14_bitset/README.md) · `set、左移、test` |
| [C16 含重复字符的全排列](../../P10_algorithm/next_permutation/C16_含重复字符的全排列/题目.md)　[题解](../../P10_algorithm/next_permutation/C16_含重复字符的全排列/题解.md) · [C++](../../P10_algorithm/next_permutation/C16_含重复字符的全排列/C16.cpp) · [图解](../../P10_algorithm/next_permutation/assets/C16.svg) | 按字典序输出所有不同的排列。 | [next_permutation](../../P10_algorithm/next_permutation/README.md) · `sort、next_permutation` |

## 网格、图与树

| 题面、解答与程序 | 任务 | 在哪里学这一步 |
|---|---|---|
| [C07 岛屿数量](../../P03_queue/queue/C07_岛屿数量/题目.md)　[题解](../../P03_queue/queue/C07_岛屿数量/题解.md) · [C++](../../P03_queue/queue/C07_岛屿数量/C07.cpp) · [图解](../../P03_queue/queue/assets/C07.svg) | 只沿上下左右走，数出彼此分开的陆地块。 | [queue](../../P03_queue/queue/README.md) · `emplace、front、pop` |
| [C08 腐烂的橘子](../../P03_queue/queue/C08_腐烂的橘子/题目.md)　[题解](../../P03_queue/queue/C08_腐烂的橘子/题解.md) · [C++](../../P03_queue/queue/C08_腐烂的橘子/C08.cpp) · [图解](../../P03_queue/queue/assets/C08.svg) | 多个源同时向四周传播，求全部变坏的最早分钟数。 | [queue](../../P03_queue/queue/README.md) · `emplace、size、front、pop` |
| [C09 二分图判定](../../P03_queue/queue/C09_二分图判定/题目.md)　[题解](../../P03_queue/queue/C09_二分图判定/题解.md) · [C++](../../P03_queue/queue/C09_二分图判定/C09.cpp) · [图解](../../P03_queue/queue/assets/C09.svg) | 每条无向边要求两端分属不同组，判断能否满足。 | [queue](../../P03_queue/queue/README.md) · `push、front、pop` |
| [C10 Floyd多点对最短路](../../P07_vector/vector/C10_Floyd多点对最短路/题目.md)　[题解](../../P07_vector/vector/C10_Floyd多点对最短路/题解.md) · [C++](../../P07_vector/vector/C10_Floyd多点对最短路/C10.cpp) · [图解](../../P07_vector/vector/assets/C10.svg) | 小规模有向图中反复询问任意两点最短费用。 | [vector](../../P07_vector/vector/README.md) · `二维vector、min` |
| [C11 Bellman-Ford与负环](../../P07_vector/vector/C11_Bellman-Ford与负环/题目.md)　[题解](../../P07_vector/vector/C11_Bellman-Ford与负环/题解.md) · [C++](../../P07_vector/vector/C11_Bellman-Ford与负环/C11.cpp) · [图解](../../P07_vector/vector/assets/C11.svg) | 单源有负权，区分有限费用、不可达及可无限降低。 | [vector](../../P07_vector/vector/README.md) · `vector、swap、queue` |
| [C12 树的直径](../../P03_queue/queue/C12_树的直径/题目.md)　[题解](../../P03_queue/queue/C12_树的直径/题解.md) · [C++](../../P03_queue/queue/C12_树的直径/C12.cpp) · [图解](../../P03_queue/queue/assets/C12.svg) | 无权树上最远的两点相隔几条边。 | [queue](../../P03_queue/queue/README.md) · `push、front、pop` |

## 同键记录与缓存

| 题面、解答与程序 | 任务 | 在哪里学这一步 |
|---|---|---|
| [C13 一键多条报名记录](../../P05_map/multimap/C13_一键多条报名记录/题目.md)　[题解](../../P05_map/multimap/C13_一键多条报名记录/题解.md) · [C++](../../P05_map/multimap/C13_一键多条报名记录/C13.cpp) · [图解](../../P05_map/multimap/assets/C13.svg) | 按课程号找出所有报名记录，保留同键输入顺序和重复项。 | [multimap](../../P05_map/multimap/README.md) · `emplace、equal_range` |
| [C14 LRU缓存](../../P13_list/C14_LRU缓存/题目.md)　[题解](../../P13_list/C14_LRU缓存/题解.md) · [C++](../../P13_list/C14_LRU缓存/C14.cpp) · [图解](../../P13_list/assets/C14.svg) | 容量有限，满时淘汰最久未访问的项，求命中次数。 | [list 与 unordered_map](../../P13_list/README.md) · `splice、pop_back、find` |
