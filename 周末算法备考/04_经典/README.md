# 64 道经典题 · 从接口到解法

[仓库首页](../../README.md) · [备考总览](../README.md) · [按题意选方法](../选型与反例.md) · [七章目录](../01_标准库/README.md) · [按题名找](../题库.md) · [图论与树](../图论.md) · [模拟卷](../03_模拟/README.md) · [112 幅样例推演图](../样例推演.md)

点题名打开练习，点平台编号核对原题。基础、进阶和综合表示本节的学习顺序。首题已是进阶时，可以回到接口课补前置例题。

## [01 输入与数值](../01_标准库/01_输入输出与数值.md)

### [cin 与 getline](../../P15_iostream/README.md)

一组数据靠字段数、换行还是文件结尾划分？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 连续读数 | [C61 A+B(1)](../../P15_iostream/C61_A+B（1）/题目.md) · [牛客 5657/A](https://ac.nowcoder.com/acm/contest/5657/A) · [题解](../../P15_iostream/C61_A+B（1）/题解.md) · [C++](../../P15_iostream/C61_A+B（1）/C61.cpp) | 每组恰有两个正整数，按组求和，读到文件结束。 | `while (std::cin >> a >> b)` |
| 进阶 · 按行分组 | [C62 A+B(7)](../../P15_iostream/C62_A+B（7）/题目.md) · [牛客 5657/G](https://ac.nowcoder.com/acm/contest/5657/G) · [题解](../../P15_iostream/C62_A+B（7）/题解.md) · [C++](../../P15_iostream/C62_A+B（7）/C62.cpp) | 每行 1 至 100 个整数，分别求和，读到文件结束。 | `std::getline(std::cin, line)` |

## [02 序列与记录](../01_标准库/02_数组与序列.md)

### [vector](../../P07_vector/vector/README.md)

C44 练的是存图。做完后，先用 [A14 二进制矩阵中的最短路径](../../P03_queue/queue/A14_二进制矩阵中的最短路径/题目.md) 练每步等价的搜索，再用 [A16 【模板】单源最短路径（标准版）](../../P03_queue/priority_queue/A16_单源最短路径（标准版）/题目.md) 练非负边权的单源最短路。回到 C10、C11 时，先看起点是否固定、边权能否为负。

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 连续存储与按下标查表 | [C43 移除元素](../../P07_vector/vector/C43_移除元素/题目.md) · [力扣 27](https://leetcode.cn/problems/remove-element/) · [题解](../../P07_vector/vector/C43_移除元素/题解.md) · [C++](../../P07_vector/vector/C43_移除元素/C43.cpp) | 原地移除所有指定值，返回有效前缀的长度。 | `std::erase(a, x)` |
| 基础 · 连续存储与按下标查表 | [C44 Adjacency List](../../P07_vector/vector/C44_Adjacency_List/题目.md) · [AtCoder ABC276 B](https://atcoder.jp/contests/abc276/tasks/abc276_b?lang=en) · [题解](../../P07_vector/vector/C44_Adjacency_List/题解.md) · [C++](../../P07_vector/vector/C44_Adjacency_List/C44.cpp) | 无向简单图中，对每个城市列出升序排列的邻居。 | `graph[u].push_back(v)、std::ranges::sort(row)` |
| 综合 · 区间维护与图算法 | [C10 Shortest Routes II](../../P07_vector/vector/C10_Shortest_Routes_II/题目.md) · [CSES 1672](https://cses.fi/problemset/task/1672/) · [题解](../../P07_vector/vector/C10_Shortest_Routes_II/题解.md) · [C++](../../P07_vector/vector/C10_Shortest_Routes_II/C10.cpp) | 城市间道路双向、长度为正，反复询问两城最短距离。 | `std::vector<long long>(n + 1, inf)、dist[i][k] + dist[k][j]` |
| 综合 · 区间维护与图算法 | [C11 Single source shortest path, negative weights](../../P07_vector/vector/C11_Single_source_shortest_path_negative_weights/题目.md) · [Kattis shortestpath3](https://open.kattis.com/problems/shortestpath3) · [题解](../../P07_vector/vector/C11_Single_source_shortest_path_negative_weights/题解.md) · [C++](../../P07_vector/vector/C11_Single_source_shortest_path_negative_weights/C11.cpp) | 从固定起点沿有向边到达指定点，区分有限最短路、不可达和无下界。 | `graph[e.from].push_back(e.to)、dist.swap(next)` |

### [array](../../P08_array/README.md)

字母作下标，格中存频次、最近位置还是子节点编号？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 整串频次 | [C21 有效的字母异位词](../../P08_array/C21_有效的字母异位词/题目.md) · [力扣 242](https://leetcode.cn/problems/valid-anagram/) · [题解](../../P08_array/C21_有效的字母异位词/题解.md) · [C++](../../P08_array/C21_有效的字母异位词/C21.cpp) | 只含小写字母，两串能否通过重排变得相同？ | `++delta[ch - 'a']` |
| 进阶 · 滑窗更新 | [C22 找到字符串中所有字母异位词](../../P08_array/C22_找到字符串中所有字母异位词/题目.md) · [力扣 438](https://leetcode.cn/problems/find-all-anagrams-in-a-string/) · [题解](../../P08_array/C22_找到字符串中所有字母异位词/题解.md) · [C++](../../P08_array/C22_找到字符串中所有字母异位词/C22.cpp) | 在小写字母串中找出所有可重排成模式串的窗口。 | `window == need` |

### [pair](../../P04_pair/README.md)

两个字段能否互换？比较记录前要先统一顺序吗？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 两个字段的次序 | [C41 等价多米诺骨牌对的数量](../../P04_pair/C41_等价多米诺骨牌对的数量/题目.md) · [力扣 1128](https://leetcode.cn/problems/number-of-equivalent-domino-pairs/) · [题解](../../P04_pair/C41_等价多米诺骨牌对的数量/题解.md) · [C++](../../P04_pair/C41_等价多米诺骨牌对的数量/C41.cpp) | 两端可互换的骨牌，求有多少对不同下标代表相同牌面。 | `std::ranges::sort(points)、points[j] == points[i]` |
| 进阶 · 按左端合并 | [C03 合并区间](../../P04_pair/C03_合并区间/题目.md) · [力扣 56](https://leetcode.cn/problems/merge-intervals/) · [题解](../../P04_pair/C03_合并区间/题解.md) · [C++](../../P04_pair/C03_合并区间/C03.cpp) | 合并所有相交的闭区间，共用端点也要合并。 | `merged.emplace_back(l, r)、merged.back().second` |
| 综合 · 按右端贪心 | [C42 用最少数量的箭引爆气球](../../P04_pair/C42_用最少数量的箭引爆气球/题目.md) · [力扣 452](https://leetcode.cn/problems/minimum-number-of-arrows-to-burst-balloons/) · [题解](../../P04_pair/C42_用最少数量的箭引爆气球/题解.md) · [C++](../../P04_pair/C42_用最少数量的箭引爆气球/C42.cpp) | 每支箭命中同一横坐标上的全部气球，求最少箭数。 | `segments.emplace_back(r, l)` |

### [tuple](../../P12_tuple/README.md)

三个字段中，哪一个最先决定处理顺序？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 按多字段排序 | [C50 【NOIP 2007 普及组】 奖学金](../../P12_tuple/C50_奖学金/题目.md) · [洛谷 P1093](https://www.luogu.com.cn/problem/P1093) · [题解](../../P12_tuple/C50_奖学金/题解.md) · [C++](../../P12_tuple/C50_奖学金/C50.cpp) | 按总分、语文成绩、学号排序，只输出前五名的学号和总分。 | `rank.emplace_back(-total, -a, id)` |
| 进阶 · 安排同刻事件 | [C51 Room Allocation](../../P12_tuple/C51_Room_Allocation/题目.md) · [CSES 1164](https://cses.fi/problemset/task/1164/) · [题解](../../P12_tuple/C51_Room_Allocation/题解.md) · [C++](../../P12_tuple/C51_Room_Allocation/C51.cpp) | 入住和离店日均占用房间，给出最少房间数与房间分配。 | `events.emplace_back(start, 0, i)、events.emplace_back(end, 1, i)` |

## [03 字符与字符串](../01_标准库/03_字符串与字符.md)

### [cctype](../../P02_cctype/README.md)

符号出现时是拒绝、跳过，还是结束一个词？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 判断字符类别 | [C20 有效单词](../../P02_cctype/C20_有效单词/题目.md) · [力扣 3136](https://leetcode.cn/problems/valid-word/) · [题解](../../P02_cctype/C20_有效单词/题解.md) · [C++](../../P02_cctype/C20_有效单词/C20.cpp) | 单词是否满足长度、字符范围、元音和辅音四个条件？ | `std::isdigit(ch)、std::isalpha(ch)` |
| 进阶 · 过滤再比较 | [C19 验证回文串](../../P02_cctype/C19_验证回文串/题目.md) · [力扣 125](https://leetcode.cn/problems/valid-palindrome/) · [题解](../../P02_cctype/C19_验证回文串/题解.md) · [C++](../../P02_cctype/C19_验证回文串/C19.cpp) | 忽略标点、空格和大小写后是否为回文？ | `std::isalnum(ch)、std::tolower(ch)` |

### [string](../../P01_string/README.md)

要匹配顺序、覆盖次数，还是允许编辑？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 拼接与查找 | [C18 旋转字符串](../../P01_string/C18_旋转字符串/题目.md) · [力扣 796](https://leetcode.cn/problems/rotate-string/) · [题解](../../P01_string/C18_旋转字符串/题解.md) · [C++](../../P01_string/C18_旋转字符串/C18.cpp) | 反复把首字符移到末尾，能否得到目标串？ | `doubled.find(t)` |
| 进阶 · 找最优连续区间 | [C17 最长回文子串](../../P01_string/C17_最长回文子串/题目.md) · [力扣 5](https://leetcode.cn/problems/longest-palindromic-substring/) · [题解](../../P01_string/C17_最长回文子串/题解.md) · [C++](../../P01_string/C17_最长回文子串/C17.cpp) | 找最长回文子串，允许返回任意一个最长解。 | `s.substr(bestStart, bestLen)` |
| 进阶 · 找最优连续区间 | [C05 最小覆盖子串](../../P01_string/C05_最小覆盖子串/题目.md) · [力扣 76](https://leetcode.cn/problems/minimum-window-substring/) · [题解](../../P01_string/C05_最小覆盖子串/题解.md) · [C++](../../P01_string/C05_最小覆盖子串/C05.cpp) | 覆盖目标串要求的全部字符次数，求唯一最短子串。 | `s.substr(bestLeft, bestLen)` |
| 综合 · 保留匹配进度或编辑代价 | [C06 编辑距离](../../P01_string/C06_编辑距离/题目.md) · [力扣 72](https://leetcode.cn/problems/edit-distance/) · [题解](../../P01_string/C06_编辑距离/题解.md) · [C++](../../P01_string/C06_编辑距离/C06.cpp) | 两串允许为空，最少几次插入、删除或替换可以互相转换？ | `s[i - 1] != t[j - 1]、min({eraseCost, insertCost, alignCost})` |

## [04 映射与集合](../01_标准库/04_映射与集合.md)

### [set](../../P06_set/set/README.md)

先在 [set 接口起步](../../P06_set/set/README.md#接口起步) 观察第二次插入相同键时的返回值，再看两组数据中的重复项应如何处理。

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 进阶 · 交集去重 | [C27 两个数组的交集](../../P06_set/set/C27_两个数组的交集/题目.md) · [力扣 349](https://leetcode.cn/problems/intersection-of-two-arrays/) · [题解](../../P06_set/set/C27_两个数组的交集/题解.md) · [C++](../../P06_set/set/C27_两个数组的交集/C27.cpp) | 返回两个数组中都出现过的值，每个值只保留一次。 | `left.contains(x)、common.insert(x)` |
| 综合 · 按值连接相邻段 | [C28 最长连续序列](../../P06_set/set/C28_最长连续序列/题目.md) · [力扣 128](https://leetcode.cn/problems/longest-consecutive-sequence/) · [题解](../../P06_set/set/C28_最长连续序列/题解.md) · [C++](../../P06_set/set/C28_最长连续序列/C28.cpp) | 求无序数组中最长连续整数序列的长度，要求线性时间。 | `values.contains(x - 1)、values.contains(end + 1)` |

### [map](../../P05_map/map/README.md)

同一键重复出现，应累加、记首次，还是覆盖？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 统计与一一对应 | [C24 同构字符串](../../P05_map/map/C24_同构字符串/题目.md) · [力扣 205](https://leetcode.cn/problems/isomorphic-strings/) · [题解](../../P05_map/map/C24_同构字符串/题解.md) · [C++](../../P05_map/map/C24_同构字符串/C24.cpp) | 两个等长字符串能否建立一一对应的字符映射？ | `forwardMap.find(a)、reverseMap.find(b)` |
| 进阶 · 查补数或前缀差 | [C23 未排序数组中累加和为给定值的最长子数组长度](../../P05_map/map/C23_未排序数组中累加和为给定值的最长子数组长度/题目.md) · [牛客 537458](https://www.nowcoder.com/practice/36fb0fd3c656480c92b569258a1223d5) · [题解](../../P05_map/map/C23_未排序数组中累加和为给定值的最长子数组长度/题解.md) · [C++](../../P05_map/map/C23_未排序数组中累加和为给定值的最长子数组长度/C23.cpp) | 和等于 k 的连续子数组最长有多长？ | `first.find(sum - k)、first.emplace(sum, i)` |

### [multimap](../../P05_map/multimap/README.md)

同键的每条记录都要保留吗？读完以后还需要它吗？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 读取同键记录 | [C13 字母异位词分组](../../P05_map/multimap/C13_字母异位词分组/题目.md) · [力扣 49](https://leetcode.cn/problems/group-anagrams/) · [题解](../../P05_map/multimap/C13_字母异位词分组/题解.md) · [C++](../../P05_map/multimap/C13_字母异位词分组/C13.cpp) | 将字母种类和频次相同的词归在同一组。 | `records.emplace(key, word)、records.equal_range(it->first)` |
| 进阶 · 同分保序 | [C25 成绩排序](../../P05_map/multimap/C25_成绩排序/题目.md) · [牛客 HJ68](https://www.nowcoder.com/practice/8e400fd9905747e4acc2aeed7240978b) · [题解](../../P05_map/multimap/C25_成绩排序/题解.md) · [C++](../../P05_map/multimap/C25_成绩排序/C25.cpp) | 按指定方向排列成绩，同分时保持输入顺序。 | `board.emplace(score, name)` |
| 综合 · 按站合并事件 | [C26 拼车](../../P05_map/multimap/C26_拼车/题目.md) · [力扣 1094](https://leetcode.cn/problems/car-pooling/) · [题解](../../P05_map/multimap/C26_拼车/题解.md) · [C++](../../P05_map/multimap/C26_拼车/C26.cpp) | 同一位置可上下车，所有行程能否都不超载？ | `events.emplace(t[1], t[0])、events.upper_bound(it->first)` |

### [multiset](../../P06_set/multiset/README.md)

有重复值时，怎样找预算内最大值、查询值域或只移除一份？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 查预算内最大值 | [C29 Concert Tickets](../../P06_set/multiset/C29_Concert_Tickets/题目.md) · [CSES 1091](https://cses.fi/problemset/task/1091/) · [题解](../../P06_set/multiset/C29_Concert_Tickets/题解.md) · [C++](../../P06_set/multiset/C29_Concert_Tickets/C29.cpp) | 按预算拿走不超预算的最贵一张票。 | `tickets.upper_bound(budget)、tickets.erase(it)` |
| 进阶 · 在窗口内查值域 | [C30 存在重复元素 III](../../P06_set/multiset/C30_存在重复元素III/题目.md) · [力扣 220](https://leetcode.cn/problems/contains-duplicate-iii/) · [题解](../../P06_set/multiset/C30_存在重复元素III/题解.md) · [C++](../../P06_set/multiset/C30_存在重复元素III/C30.cpp) | 能否找到同时满足下标差和值差上限的一对元素？ | `values.lower_bound(x - valueDiff)、values.erase(values.find(nums[i - indexDiff]))` |

## [05 栈、队列与堆](../01_标准库/05_栈队列与堆.md)

### [stack](../../P09_stack/README.md)

新元素到来时，最近的哪一项还没处理完？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 消除与求值 | [C01 有效的括号](../../P09_stack/C01_有效的括号/题目.md) · [力扣 20](https://leetcode.cn/problems/valid-parentheses/) · [题解](../../P09_stack/C01_有效的括号/题解.md) · [C++](../../P09_stack/C01_有效的括号/C01.cpp) | 三类括号的配对类型与嵌套顺序是否合法？ | `pending.top()、pending.pop()` |
| 基础 · 消除与求值 | [C39 逆波兰表达式求值](../../P09_stack/C39_逆波兰表达式求值/题目.md) · [力扣 150](https://leetcode.cn/problems/evaluate-reverse-polish-notation/) · [题解](../../P09_stack/C39_逆波兰表达式求值/题解.md) · [C++](../../P09_stack/C39_逆波兰表达式求值/C39.cpp) | 计算由整数和二元运算符组成的后缀表达式。 | `values.top()、values.pop()、values.push(left - right)` |
| 进阶 · 单调栈等候边界 | [C40 柱状图中最大的矩形](../../P09_stack/C40_柱状图中最大的矩形/题目.md) · [力扣 84](https://leetcode.cn/problems/largest-rectangle-in-histogram/) · [题解](../../P09_stack/C40_柱状图中最大的矩形/题解.md) · [C++](../../P09_stack/C40_柱状图中最大的矩形/C40.cpp) | 在连续的单位宽柱子内找出面积最大的矩形。 | `pending.top()、pending.pop()、pending.emplace(start, h)` |

### [queue](../../P03_queue/queue/README.md)

先发现就能确定最少步数吗？同一位置还需分状态吗？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 轮转与连通块 | [C31 约瑟夫问题](../../P03_queue/queue/C31_约瑟夫问题/题目.md) · [洛谷 P1996](https://www.luogu.com.cn/problem/P1996) · [题解](../../P03_queue/queue/C31_约瑟夫问题/题解.md) · [C++](../../P03_queue/queue/C31_约瑟夫问题/C31.cpp) | 报到 k 离场，下一人重新报 1，要求完整离场顺序。 | `q.front()、q.pop()、q.push(id)` |
| 基础 · 轮转与连通块 | [C07 岛屿数量](../../P03_queue/queue/C07_岛屿数量/题目.md) · [力扣 200](https://leetcode.cn/problems/number-of-islands/) · [题解](../../P03_queue/queue/C07_岛屿数量/题解.md) · [C++](../../P03_queue/queue/C07_岛屿数量/C07.cpp) | 只沿上下左右走，数出彼此分开的陆地块。 | `q.emplace(x, y)、q.front()` |
| 进阶 · 按层扩散与计数 | [C32 01 矩阵](../../P03_queue/queue/C32_01矩阵/题目.md) · [力扣 542](https://leetcode.cn/problems/01-matrix/) · [题解](../../P03_queue/queue/C32_01矩阵/题解.md) · [C++](../../P03_queue/queue/C32_01矩阵/C32.cpp) | 求二进制矩阵中每个格子到最近的 0 的四向距离。 | `q.emplace(r, c)、q.front()、q.pop()` |
| 进阶 · 按层扩散与计数 | [C08 腐烂的橘子](../../P03_queue/queue/C08_腐烂的橘子/题目.md) · [力扣 994](https://leetcode.cn/problems/rotting-oranges/) · [题解](../../P03_queue/queue/C08_腐烂的橘子/题解.md) · [C++](../../P03_queue/queue/C08_腐烂的橘子/C08.cpp) | 多个源同时向四周传播，求全部变坏的最早分钟数。 | `q.size()、q.emplace(x, y)` |
| 进阶 · 按层扩散与计数 | [C33 最短路计数](../../P03_queue/queue/C33_最短路计数/题目.md) · [洛谷 P1144](https://www.luogu.com.cn/problem/P1144) · [题解](../../P03_queue/queue/C33_最短路计数/题解.md) · [C++](../../P03_queue/queue/C33_最短路计数/C33.cpp) | 无权无向图含重边，按顶点统计从 1 出发的最短路条数。 | `q.push(v)、q.front()、q.pop()` |
| 进阶 · 按层扩散与计数 | [C09 判断二分图](../../P03_queue/queue/C09_判断二分图/题目.md) · [力扣 785](https://leetcode.cn/problems/is-graph-bipartite/) · [题解](../../P03_queue/queue/C09_判断二分图/题解.md) · [C++](../../P03_queue/queue/C09_判断二分图/C09.cpp) | 将无向图分成两组，判断能否让每条边的端点分属不同组。 | `q.front()、q.push(v)` |
| 综合 · 树的直径、分层搜索与祖先查询 | [C12 Tree Diameter](../../P03_queue/queue/C12_Tree_Diameter/题目.md) · [CSES 1131](https://cses.fi/problemset/task/1131/) · [题解](../../P03_queue/queue/C12_Tree_Diameter/题解.md) · [C++](../../P03_queue/queue/C12_Tree_Diameter/C12.cpp) | 无权树上最远的两点相隔几条边。 | `q.push(start)、q.front()` |

### [deque](../../P03_queue/deque/README.md)

哪一端删除过期下标，哪一端删除可被替代的候选？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 两端操作与容量限制 | [C34 设计循环双端队列](../../P03_queue/deque/C34_设计循环双端队列/题目.md) · [力扣 641](https://leetcode.cn/problems/design-circular-deque/) · [题解](../../P03_queue/deque/C34_设计循环双端队列/题解.md) · [C++](../../P03_queue/deque/C34_设计循环双端队列/C34.cpp) | 实现有固定容量的双端队列，支持两端插删和查询。 | `d.push_front(value)、d.back()、d.pop_back()` |
| 进阶 · 按下标淘汰候选 | [C35 Maximum Subarray Sum II](../../P03_queue/deque/C35_Maximum_Subarray_Sum_II/题目.md) · [CSES 1644](https://cses.fi/problemset/task/1644/) · [题解](../../P03_queue/deque/C35_Maximum_Subarray_Sum_II/题解.md) · [C++](../../P03_queue/deque/C35_Maximum_Subarray_Sum_II/C35.cpp) | 有负数，求长度在 L 至 R 之间的连续段最大和。 | `q.pop_front()、q.pop_back()、q.front()` |

### [priority_queue](../../P03_queue/priority_queue/README.md)

每次拿走的是全局最小值，还是前 k 大里的最小值？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 堆顶选择与固定名次 | [C36 【NOIP 2004 提高组】 合并果子](../../P03_queue/priority_queue/C36_合并果子/题目.md) · [洛谷 P1090](https://www.luogu.com.cn/problem/P1090) · [题解](../../P03_queue/priority_queue/C36_合并果子/题解.md) · [C++](../../P03_queue/priority_queue/C36_合并果子/C36.cpp) | 任选两堆合并，费用等于两堆之和，求最小总费用。 | `heap.top()、heap.pop()、heap.push(a + b)` |
| 基础 · 堆顶选择与固定名次 | [C37 数据流中的第 K 大元素](../../P03_queue/priority_queue/C37_数据流中的第K大元素/题目.md) · [力扣 703](https://leetcode.cn/problems/kth-largest-element-in-a-stream/) · [题解](../../P03_queue/priority_queue/C37_数据流中的第K大元素/题解.md) · [C++](../../P03_queue/priority_queue/C37_数据流中的第K大元素/C37.cpp) | 给出初始数组，每次加入一个新值后返回当前第 k 大。 | `best.push(x)、best.pop()、best.top()` |
| 进阶 · 维护多个可选来源 | [C38 合并 K 个升序链表](../../P03_queue/priority_queue/C38_合并K个升序链表/题目.md) · [力扣 23](https://leetcode.cn/problems/merge-k-sorted-lists/) · [题解](../../P03_queue/priority_queue/C38_合并K个升序链表/题解.md) · [C++](../../P03_queue/priority_queue/C38_合并K个升序链表/C38.cpp) | 将 k 条升序链表合成一条有序链表，保留全部结点。 | `heap.top()、heap.pop()、heap.push(p->next)` |

## [06 排序、二分与数值算法](../01_标准库/06_排序与常用算法.md)

### [sort 与 copy](../../P10_algorithm/sort/README.md)

排序后还能恢复题目要求的信息吗？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 相等项与主次关键字 | [C52 明明的随机数](../../P10_algorithm/sort/C52_明明的随机数/题目.md) · [牛客 HJ3](https://www.nowcoder.com/practice/3245215fffb84b7b81285493eae92ff0) · [题解](../../P10_algorithm/sort/C52_明明的随机数/题解.md) · [C++](../../P10_algorithm/sort/C52_明明的随机数/C52.cpp) | 将随机整数去重，按升序逐行输出。 | `std::ranges::sort(a)、std::ranges::unique(a)` |
| 进阶 · 排序后从两端取值 | [C64 救生艇](../../P10_algorithm/sort/C64_救生艇/题目.md) · [力扣 881](https://leetcode.cn/problems/boats-to-save-people/) · [题解](../../P10_algorithm/sort/C64_救生艇/题解.md) · [C++](../../P10_algorithm/sort/C64_救生艇/C64.cpp) | 每条船至多坐两人且有总重量上限，求运走所有人最少需要几条船。 | `std::sort(a.begin(), a.end())` |

### [lower_bound 与 upper_bound](../../P10_algorithm/lower_upper_bound/README.md)

在有序表里，等于目标的元素应算在哪一边？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 首末位置和区间计数 | [C53 在排序数组中查找元素的第一个和最后一个位置](../../P10_algorithm/lower_upper_bound/C53_在排序数组中查找元素的第一个和最后一个位置/题目.md) · [力扣 34](https://leetcode.cn/problems/find-first-and-last-position-of-element-in-sorted-array/) · [题解](../../P10_algorithm/lower_upper_bound/C53_在排序数组中查找元素的第一个和最后一个位置/题解.md) · [C++](../../P10_algorithm/lower_upper_bound/C53_在排序数组中查找元素的第一个和最后一个位置/C53.cpp) | 在非递减数组里查找目标第一次和最后一次出现的零基下标。 | `std::ranges::equal_range(nums, target)` |
| 进阶 · 邻居与预算边界 | [C63 找到 K 个最接近的元素](../../P10_algorithm/lower_upper_bound/C63_找到K个最接近的元素/题目.md) · [力扣 658](https://leetcode.cn/problems/find-k-closest-elements/) · [题解](../../P10_algorithm/lower_upper_bound/C63_找到K个最接近的元素/题解.md) · [C++](../../P10_algorithm/lower_upper_bound/C63_找到K个最接近的元素/C63.cpp) | 从有序数组中选最接近 x 的 k 项，等距选较小值，按升序返回。 | `std::lower_bound(arr.begin(), arr.end(), x)` |

### [min 与 max](../../P10_algorithm/min_max/README.md)

最优值取决于过去最低点、上一步，还是左右两边？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 历史最低价 | [C54 买卖股票的最佳时机](../../P10_algorithm/min_max/C54_买卖股票的最佳时机/题目.md) · [力扣 121](https://leetcode.cn/problems/best-time-to-buy-and-sell-stock/) · [题解](../../P10_algorithm/min_max/C54_买卖股票的最佳时机/题解.md) · [C++](../../P10_algorithm/min_max/C54_买卖股票的最佳时机/C54.cpp) | 至多完成一次先买后卖，求最大利润。 | `std::max(best, price - low)` |
| 进阶 · 以当前位置结尾的最优和 | [C02 最大子数组和](../../P10_algorithm/min_max/C02_最大子数组和/题目.md) · [力扣 53](https://leetcode.cn/problems/maximum-subarray/) · [题解](../../P10_algorithm/min_max/C02_最大子数组和/题解.md) · [C++](../../P10_algorithm/min_max/C02_最大子数组和/C02.cpp) | 求非空连续子数组的最大和，允许全部为负。 | `max(x, ending + x)、max(best, ending)` |
| 综合 · 两侧边界 | [C04 接雨水](../../P10_algorithm/min_max/C04_接雨水/题目.md) · [力扣 42](https://leetcode.cn/problems/trapping-rain-water/) · [题解](../../P10_algorithm/min_max/C04_接雨水/题解.md) · [C++](../../P10_algorithm/min_max/C04_接雨水/C04.cpp) | 单位宽的柱子之间下雨后能留下多少水？ | `max(leftMax, h[left])、max(rightMax, h[right])` |

### [gcd、accumulate 与 iota](../../P11_numeric/README.md)

要求公约数、求和，还是填连续编号？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 折叠一列数 | [C49 卡牌分组](../../P11_numeric/C49_卡牌分组/题目.md) · [力扣 914](https://leetcode.cn/problems/x-of-a-kind-in-a-deck-of-cards/) · [题解](../../P11_numeric/C49_卡牌分组/题解.md) · [C++](../../P11_numeric/C49_卡牌分组/C49.cpp) | 把同值卡牌等量分组，判断是否存在至少为 2 的公共组大小。 | `std::gcd(g, x)` |
| 基础 · 折叠一列数 | [C48 寻找数组的中心下标](../../P11_numeric/C48_寻找数组的中心下标/题目.md) · [力扣 724](https://leetcode.cn/problems/find-pivot-index/) · [题解](../../P11_numeric/C48_寻找数组的中心下标/题解.md) · [C++](../../P11_numeric/C48_寻找数组的中心下标/C48.cpp) | 返回左右元素和相等的最左零基下标，中心值不参与求和。 | `std::accumulate(a.begin(), a.end(), 0LL)` |

## [07 排列、链表、位集合与动态规划](../01_标准库/07_位运算与进阶工具.md)

### [next_permutation](../../P10_algorithm/next_permutation/README.md)

从原顺序接着走，还是从字典序最小的顺序出发？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 只推进一步 | [C55 下一个更大元素 III](../../P10_algorithm/next_permutation/C55_下一个更大元素III/题目.md) · [力扣 556](https://leetcode.cn/problems/next-greater-element-iii/) · [题解](../../P10_algorithm/next_permutation/C55_下一个更大元素III/题解.md) · [C++](../../P10_algorithm/next_permutation/C55_下一个更大元素III/C55.cpp) | 重排十进制数字，求仍在 32 位有符号范围内的最小严格后继。 | `std::ranges::next_permutation(s).found` |
| 进阶 · 枚举全部不同次序 | [C16 套餐内商品的排列顺序](../../P10_algorithm/next_permutation/C16_套餐内商品的排列顺序/题目.md) · [力扣 LCR 157](https://leetcode.cn/problems/zi-fu-chuan-de-pai-lie-lcof/) · [题解](../../P10_algorithm/next_permutation/C16_套餐内商品的排列顺序/题解.md) · [C++](../../P10_algorithm/next_permutation/C16_套餐内商品的排列顺序/C16.cpp) | 返回字符串所有不同的排列，本地按字典序列出。 | `std::ranges::sort(s)、std::ranges::next_permutation(s).found` |
| 综合 · 评估每条候选路线 | [C56 Travel](../../P10_algorithm/next_permutation/C56_Travel/题目.md) · [AtCoder ABC183 C](https://atcoder.jp/contests/abc183/tasks/abc183_c) · [题解](../../P10_algorithm/next_permutation/C56_Travel/题解.md) · [C++](../../P10_algorithm/next_permutation/C56_Travel/C56.cpp) | 从城市 1 出发访问其余城市各一次并返回，求总耗时恰好为 K 的路线数。 | `std::next_permutation(order.begin(), order.end())` |

### [list 与 unordered_map](../../P13_list/README.md)

你能否直接定位要移动的节点？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 固定位置前插入 | [C57 Broken Keyboard (a.k.a. Beiju Text)](../../P13_list/C57_Broken_Keyboard/题目.md) · [UVa 11988](https://onlinejudge.org/external/119/11988.pdf) · [题解](../../P13_list/C57_Broken_Keyboard/题解.md) · [C++](../../P13_list/C57_Broken_Keyboard/C57.cpp) | 多行独立输入，按 Home 和 End 的键盘操作还原各行文本。 | `line.insert(cursor, c)` |
| 进阶 · 按值定位后增删 | [C58 Insert or Erase](../../P13_list/C58_Insert_or_Erase/题目.md) · [AtCoder ABC344 E](https://atcoder.jp/contests/abc344/tasks/abc344_e?lang=en) · [题解](../../P13_list/C58_Insert_or_Erase/题解.md) · [C++](../../P13_list/C58_Insert_or_Erase/C58.cpp) | 按指定值找到位置，在其后插入新值，或删除已存在的值。 | `line.insert(std::next(it->second), y)、line.erase(it->second)` |
| 综合 · 索引与淘汰联动 | [C14 LRU 缓存](../../P13_list/C14_LRU缓存/题目.md) · [力扣 146](https://leetcode.cn/problems/lru-cache/) · [题解](../../P13_list/C14_LRU缓存/题解.md) · [C++](../../P13_list/C14_LRU缓存/C14.cpp) | 实现 LRU 缓存，读写都要刷新已有键的使用顺序。 | `recent.splice(recent.begin(), recent, it->second)、recent.pop_back()` |

### [bitset](../../P14_bitset/README.md)

位号代表数组中的值、可凑出的总和，还是可到达的课程？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 多组求交集 | [C59 多个数组求交集](../../P14_bitset/C59_多个数组求交集/题目.md) · [力扣 2248](https://leetcode.cn/problems/intersection-of-multiple-arrays/) · [题解](../../P14_bitset/C59_多个数组求交集/题解.md) · [C++](../../P14_bitset/C59_多个数组求交集/C59.cpp) | 求多个数组共有的整数，并按升序列出。 | `common &= current、common.test(x)` |
| 进阶 · 平移可达和 | [C15 分割等和子集](../../P14_bitset/C15_分割等和子集/题目.md) · [力扣 416](https://leetcode.cn/problems/partition-equal-subset-sum/) · [题解](../../P14_bitset/C15_分割等和子集/题解.md) · [C++](../../P14_bitset/C15_分割等和子集/C15.cpp) | 把正整数按位置分成两组，要求总和相等。 | `can.set(0)、can \|= can << x、can.test(sum / 2)` |
| 综合 · 传递闭包 | [C60 课程表 IV](../../P14_bitset/C60_课程表IV/题目.md) · [力扣 1462](https://leetcode.cn/problems/course-schedule-iv/) · [题解](../../P14_bitset/C60_课程表IV/题解.md) · [C++](../../P14_bitset/C60_课程表IV/C60.cpp) | 给定无环先修关系，判断一门课是否为另一门的直接或间接先修课。 | `reach[i] \|= reach[k]` |

### [vector 与动态规划](../../P07_vector/动态规划/README.md)

同一个下标在覆盖前后分别代表哪一轮？

| 题型 | 题面、平台原题、题解与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 由前驱填写状态 | [C45 爬楼梯](../../P07_vector/动态规划/C45_爬楼梯/题目.md) · [力扣 70](https://leetcode.cn/problems/climbing-stairs/) · [题解](../../P07_vector/动态规划/C45_爬楼梯/题解.md) · [C++](../../P07_vector/动态规划/C45_爬楼梯/C45.cpp) | 每次上 1 级或 2 级，求恰好到顶的走法数。 | `std::vector<int> ways(n + 1, 0)` |
| 基础 · 由前驱填写状态 | [C46 最小路径和](../../P07_vector/动态规划/C46_最小路径和/题目.md) · [力扣 64](https://leetcode.cn/problems/minimum-path-sum/) · [题解](../../P07_vector/动态规划/C46_最小路径和/题解.md) · [C++](../../P07_vector/动态规划/C46_最小路径和/C46.cpp) | 非负网格中只向右或向下走，求包含起终点的最小路径和。 | `std::min(dp[j], dp[j - 1])` |
| 基础 · 由前驱填写状态 | [C47 三角形最小路径和](../../P07_vector/动态规划/C47_三角形最小路径和/题目.md) · [力扣 120](https://leetcode.cn/problems/triangle/) · [题解](../../P07_vector/动态规划/C47_三角形最小路径和/题解.md) · [C++](../../P07_vector/动态规划/C47_三角形最小路径和/C47.cpp) | 从三角形顶端走到底部，每次二选一，求最小路径和。 | `std::min(dp[j], dp[j + 1])` |
