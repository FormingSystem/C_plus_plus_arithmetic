# algorithm · 选择接口

[首页](../README.md)　·　[按接口学](../周末算法备考/01_标准库/README.md)　·　[按题名找](../周末算法备考/题库.md)　·　[图论与树](../周末算法备考/图论.md)　·　[模拟卷](../周末算法备考/03_模拟/README.md)

| 接口与数据结构 | 先判断什么 | 基础 | 进阶 | 综合 |
|---|---|---|---|---|
| [sort 与 copy](sort/README.md) | 排序后还能恢复题目要求的信息吗？ | [C52 明明的随机数](sort/C52_明明的随机数/题目.md) | [C64 救生艇](sort/C64_救生艇/题目.md) | [A33 逆序对](sort/A33_逆序对/题目.md) |
| [lower_bound 与 upper_bound](lower_upper_bound/README.md) | 在有序表里，等于目标的元素应算在哪一边？ | [C53 在排序数组中查找元素的第一个和最后一个位置](lower_upper_bound/C53_在排序数组中查找元素的第一个和最后一个位置/题目.md) | [C63 找到 K 个最接近的元素](lower_upper_bound/C63_找到K个最接近的元素/题目.md) | [A19 最长递增子序列](lower_upper_bound/A19_最长递增子序列/题目.md) |
| [min 与 max](min_max/README.md) | 最优值取决于过去最低点、上一步，还是左右两边？ | [C54 买卖股票的最佳时机](min_max/C54_买卖股票的最佳时机/题目.md) | [C02 最大子数组和](min_max/C02_最大子数组和/题目.md) | [C04 接雨水](min_max/C04_接雨水/题目.md) |
| [next_permutation](next_permutation/README.md) | 从原顺序接着走，还是从字典序最小的顺序出发？ | [C55 下一个更大元素 III](next_permutation/C55_下一个更大元素III/题目.md) | [C16 套餐内商品的排列顺序](next_permutation/C16_套餐内商品的排列顺序/题目.md) | [C56 Travel](next_permutation/C56_Travel/题目.md) |

## [06 排序、二分与数值算法](../周末算法备考/01_标准库/06_排序与常用算法.md)

### [sort 与 copy](sort/README.md)

先决定相等时如何处理，再决定排序、去重或保留原序。 [看调用方法和样例](sort/README.md)

- [A02 Guidebook](sort/A02_Guidebook/题目.md)　[题解](sort/A02_Guidebook/题解.md) · [C++](sort/A02_Guidebook/A02.cpp) · [图解](sort/assets/A02.svg)
- [A32 三数之和](sort/A32_三数之和/题目.md)　[题解](sort/A32_三数之和/题解.md) · [C++](sort/A32_三数之和/A32.cpp)
- [A33 逆序对](sort/A33_逆序对/题目.md)　[题解](sort/A33_逆序对/题解.md) · [C++](sort/A33_逆序对/A33.cpp)

### [lower_bound 与 upper_bound](lower_upper_bound/README.md)

已排好序的数组中，用两个位置表达一个范围。 [看调用方法和样例](lower_upper_bound/README.md)

- [A09 【模板】整数域二分](lower_upper_bound/A09_整数域二分/题目.md)　[题解](lower_upper_bound/A09_整数域二分/题解.md) · [C++](lower_upper_bound/A09_整数域二分/A09.cpp) · [图解](lower_upper_bound/assets/A09.svg)
- [A19 最长递增子序列](lower_upper_bound/A19_最长递增子序列/题目.md)　[题解](lower_upper_bound/A19_最长递增子序列/题解.md) · [C++](lower_upper_bound/A19_最长递增子序列/A19.cpp) · [图解](lower_upper_bound/assets/A19.svg)
- [M06 和有限的最长子序列](lower_upper_bound/M06_和有限的最长子序列/题目.md)　[题解](lower_upper_bound/M06_和有限的最长子序列/题解.md) · [C++](lower_upper_bound/M06_和有限的最长子序列/M06.cpp)
- [M08 规划兼职工作](lower_upper_bound/M08_规划兼职工作/题目.md)　[题解](lower_upper_bound/M08_规划兼职工作/题解.md) · [C++](lower_upper_bound/M08_规划兼职工作/M08.cpp)

### [min 与 max](min_max/README.md)

先辨认要保留的是当前位置的最优值，还是所有位置中的最优值。 [看调用方法和样例](min_max/README.md)

- [C02 最大子数组和](min_max/C02_最大子数组和/题目.md)　[题解](min_max/C02_最大子数组和/题解.md) · [C++](min_max/C02_最大子数组和/C02.cpp) · [图解](min_max/assets/C02.svg)
- [C04 接雨水](min_max/C04_接雨水/题目.md)　[题解](min_max/C04_接雨水/题解.md) · [C++](min_max/C04_接雨水/C04.cpp) · [图解](min_max/assets/C04.svg)

## [07 排列、链表、位集合与动态规划](../周末算法备考/01_标准库/07_位运算与进阶工具.md)

### [next_permutation](next_permutation/README.md)

从最小排列起步，每次只前进到下一个不同排列。 [看调用方法和样例](next_permutation/README.md)

- [C16 套餐内商品的排列顺序](next_permutation/C16_套餐内商品的排列顺序/题目.md)　[题解](next_permutation/C16_套餐内商品的排列顺序/题解.md) · [C++](next_permutation/C16_套餐内商品的排列顺序/C16.cpp) · [图解](next_permutation/assets/C16.svg)
