# queue · 选择接口

[首页](../README.md)　·　[按接口学](../周末算法备考/01_标准库/README.md)　·　[按题名找](../周末算法备考/题库.md)　·　[图论与树](../周末算法备考/图论.md)　·　[模拟卷](../周末算法备考/03_模拟/README.md)

| 接口与数据结构 | 先判断什么 | 基础 | 进阶 | 综合 |
|---|---|---|---|---|
| [queue](queue/README.md) | 先发现就能确定最少步数吗？同一位置还需分状态吗？ | [C31 约瑟夫问题](queue/C31_约瑟夫问题/题目.md) | [A14 二进制矩阵中的最短路径](queue/A14_二进制矩阵中的最短路径/题目.md) | [C12 Tree Diameter](queue/C12_Tree_Diameter/题目.md) |
| [deque](deque/README.md) | 哪一端删除过期下标，哪一端删除可被替代的候选？ | [C34 设计循环双端队列](deque/C34_设计循环双端队列/题目.md) | [A12 滑动窗口最大值](deque/A12_滑动窗口最大值/题目.md) | [M11 和至少为 K 的最短子数组](deque/M11_和至少为K的最短子数组/题目.md) |
| [priority_queue](priority_queue/README.md) | 每次拿走的是全局最小值，还是前 k 大里的最小值？ | [C36 【NOIP 2004 提高组】 合并果子](priority_queue/C36_合并果子/题目.md) | [C38 合并 K 个升序链表](priority_queue/C38_合并K个升序链表/题目.md) | [A16 【模板】单源最短路径（标准版）](priority_queue/A16_单源最短路径（标准版）/题目.md) |

## [05 栈、队列与堆](../周末算法备考/01_标准库/05_栈队列与堆.md)

### [queue](queue/README.md)

每次从最早发现的状态出发。步长相等时，先入先出自然排成一层层。 [看调用方法和样例](queue/README.md)

- [A14 二进制矩阵中的最短路径](queue/A14_二进制矩阵中的最短路径/题目.md)　[题解](queue/A14_二进制矩阵中的最短路径/题解.md) · [C++](queue/A14_二进制矩阵中的最短路径/A14.cpp) · [图解](queue/assets/A14.svg)
- [C07 岛屿数量](queue/C07_岛屿数量/题目.md)　[题解](queue/C07_岛屿数量/题解.md) · [C++](queue/C07_岛屿数量/C07.cpp) · [图解](queue/assets/C07.svg)
- [C08 腐烂的橘子](queue/C08_腐烂的橘子/题目.md)　[题解](queue/C08_腐烂的橘子/题解.md) · [C++](queue/C08_腐烂的橘子/C08.cpp) · [图解](queue/assets/C08.svg)
- [C09 判断二分图](queue/C09_判断二分图/题目.md)　[题解](queue/C09_判断二分图/题解.md) · [C++](queue/C09_判断二分图/C09.cpp) · [图解](queue/assets/C09.svg)
- [C12 Tree Diameter](queue/C12_Tree_Diameter/题目.md)　[题解](queue/C12_Tree_Diameter/题解.md) · [C++](queue/C12_Tree_Diameter/C12.cpp) · [图解](queue/assets/C12.svg)
- [A25 【模板】最近公共祖先（LCA）](queue/A25_最近公共祖先（LCA）/题目.md)　[题解](queue/A25_最近公共祖先（LCA）/题解.md) · [C++](queue/A25_最近公共祖先（LCA）/A25.cpp)
- [M04 网格中的最短路径](queue/M04_网格中的最短路径/题目.md)　[题解](queue/M04_网格中的最短路径/题解.md) · [C++](queue/M04_网格中的最短路径/M04.cpp)

### [deque](deque/README.md)

队头和队尾都要更新时，先明确每一端的职责。 [看调用方法和样例](deque/README.md)

- [A12 滑动窗口最大值](deque/A12_滑动窗口最大值/题目.md)　[题解](deque/A12_滑动窗口最大值/题解.md) · [C++](deque/A12_滑动窗口最大值/A12.cpp) · [图解](deque/assets/A12.svg)
- [A36 到达角落需要移除障碍物的最小数目](deque/A36_到达角落需要移除障碍物的最小数目/题目.md)　[题解](deque/A36_到达角落需要移除障碍物的最小数目/题解.md) · [C++](deque/A36_到达角落需要移除障碍物的最小数目/A36.cpp) · [图解](deque/assets/A36.svg)
- [M11 和至少为 K 的最短子数组](deque/M11_和至少为K的最短子数组/题目.md)　[题解](deque/M11_和至少为K的最短子数组/题解.md) · [C++](deque/M11_和至少为K的最短子数组/M11.cpp)

### [priority_queue](priority_queue/README.md)

只有代价最低或编号最小的候选有资格先被处理时，用小根堆。 [看调用方法和样例](priority_queue/README.md)

- [A16 【模板】单源最短路径（标准版）](priority_queue/A16_单源最短路径（标准版）/题目.md)　[题解](priority_queue/A16_单源最短路径（标准版）/题解.md) · [C++](priority_queue/A16_单源最短路径（标准版）/A16.cpp) · [图解](priority_queue/assets/A16.svg)
- [A21 Restricted Permutation](priority_queue/A21_Restricted_Permutation/题目.md)　[题解](priority_queue/A21_Restricted_Permutation/题解.md) · [C++](priority_queue/A21_Restricted_Permutation/A21.cpp)
- [M12 Flight Discount](priority_queue/M12_Flight_Discount/题目.md)　[题解](priority_queue/M12_Flight_Discount/题解.md) · [C++](priority_queue/M12_Flight_Discount/M12.cpp)
