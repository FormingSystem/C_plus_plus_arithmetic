# 64 道经典题 · 从接口到解法

[仓库首页](../../README.md) · [备考总览](../README.md) · [按题意选方法](../选型与反例.md) · [七章目录](../01_标准库/README.md) · [按题名找](../题库.md) · [图论与树](../图论.md) · [模拟卷](../03_模拟/README.md)

本页只列经典题，难度沿用各接口课的标注。点章名看本章导读，点接口名看“接口起步”。若首题已是进阶，或从基础直接跳到综合，先回接口课补中间的例题。也可按题型练[专项](../02_专项/README.md)，再做[限时模拟](../03_模拟/README.md)。

## [01 输入与数值](../01_标准库/01_输入输出与数值.md)

### [cin 与 getline](../../P15_iostream/README.md)

一组数据靠字段数、换行还是文件结尾划分？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 连续读数 | [C61 读到文件结束的两数之和](../../P15_iostream/C61_读到文件结束的两数之和/题目.md)　[题解](../../P15_iostream/C61_读到文件结束的两数之和/题解.md) · [C++](../../P15_iostream/C61_读到文件结束的两数之和/C61.cpp) | 按出现次序把整数两两分组，逐组求和，忽略最后落单的整数。 | `while (std::cin >> a >> b)` |
| 进阶 · 按行分组 | [C62 逐行求和](../../P15_iostream/C62_逐行求和/题目.md)　[题解](../../P15_iostream/C62_逐行求和/题解.md) · [C++](../../P15_iostream/C62_逐行求和/C62.cpp) | 每行是一组整数，分别求和，空行也要输出 0。 | `std::getline(std::cin, line)` |

## [02 序列与记录](../01_标准库/02_数组与序列.md)

### [vector](../../P07_vector/vector/README.md)

C44 练的是存图。做完后，先用 [A14 迷宫最短路](../../P03_queue/queue/A14_迷宫最短路/题目.md) 练每步等价的搜索，再用 [A16 从仓库出发](../../P03_queue/priority_queue/A16_Dijkstra单源最短路/题目.md) 练非负边权的单源最短路。回到 C10、C11 时，先看起点是否固定、边权能否为负。

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 连续存储与按下标查表 | [C43 原地删除指定值](../../P07_vector/vector/C43_原地删除指定值/题目.md)　[题解](../../P07_vector/vector/C43_原地删除指定值/题解.md) · [C++](../../P07_vector/vector/C43_原地删除指定值/C43.cpp) | 删除所有等于 x 的项，原地保留其余项的先后顺序。 | `a.erase(stop, a.end())` |
| 基础 · 连续存储与按下标查表 | [C44 按输入顺序构建邻接表](../../P07_vector/vector/C44_按输入顺序构建邻接表/题目.md)　[题解](../../P07_vector/vector/C44_按输入顺序构建邻接表/题解.md) · [C++](../../P07_vector/vector/C44_按输入顺序构建邻接表/C44.cpp) | 有向边按起点分组，每组保留原始顺序、重边和自环。 | `graph[u].push_back(v)` |
| 综合 · 多点对最短路 | [C10 Floyd多点对最短路](../../P07_vector/vector/C10_Floyd多点对最短路/题目.md)　[题解](../../P07_vector/vector/C10_Floyd多点对最短路/题解.md) · [C++](../../P07_vector/vector/C10_Floyd多点对最短路/C10.cpp) · [图解](../../P07_vector/vector/assets/C10.svg) | 小规模有向图边权非负，反复询问任意两点最短费用。 | `std::vector<long long>(n + 1, inf)、dist[i][k] + dist[k][j]` |
| 综合 · 负权单源最短路与负环 | [C11 Bellman-Ford与负环](../../P07_vector/vector/C11_Bellman-Ford与负环/题目.md)　[题解](../../P07_vector/vector/C11_Bellman-Ford与负环/题解.md) · [C++](../../P07_vector/vector/C11_Bellman-Ford与负环/C11.cpp) · [图解](../../P07_vector/vector/assets/C11.svg) | 单源有负权，区分有限费用、不可达及可无限降低。 | `graph[e.from].push_back(e.to)、dist.swap(next)` |

### [array](../../P08_array/README.md)

字母作下标，格中存频次、最近位置还是子节点编号？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 整串频次 | [C21 有效异位词](../../P08_array/C21_有效异位词/题目.md)　[题解](../../P08_array/C21_有效异位词/题解.md) · [C++](../../P08_array/C21_有效异位词/C21.cpp) | 仅有小写字母，重排后能否相同？ | `++delta[ch - 'a']` |
| 进阶 · 滑窗更新 | [C22 找出全部异位词起点](../../P08_array/C22_找出全部异位词起点/题目.md)　[题解](../../P08_array/C22_找出全部异位词起点/题解.md) · [C++](../../P08_array/C22_找出全部异位词起点/C22.cpp) | 在小写字母串中找所有等长重排窗口，允许重叠。 | `window == need` |

### [pair](../../P04_pair/README.md)

区间题是求并集、命中所有区间，还是选最多场次？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 两个字段的次序 | [C41 坐标排序去重](../../P04_pair/C41_坐标排序去重/题目.md)　[题解](../../P04_pair/C41_坐标排序去重/题解.md) · [C++](../../P04_pair/C41_坐标排序去重/C41.cpp) | 按横纵坐标依次升序，重复位置只留一次。 | `std::sort(points.begin(), points.end())` |
| 进阶 · 按左端合并 | [C03 合并区间](../../P04_pair/C03_合并区间/题目.md)　[题解](../../P04_pair/C03_合并区间/题解.md) · [C++](../../P04_pair/C03_合并区间/C03.cpp) · [图解](../../P04_pair/assets/C03.svg) | 合并所有相交的闭区间，共用端点也要合并。 | `merged.emplace_back(l, r)、merged.back().second` |
| 综合 · 按右端贪心 | [C42 区间最少放点](../../P04_pair/C42_区间最少放点/题目.md)　[题解](../../P04_pair/C42_区间最少放点/题解.md) · [C++](../../P04_pair/C42_区间最少放点/C42.cpp) | 每个闭区间都要命中，求最少的整数标记数。 | `segments.emplace_back(r, l)` |

### [tuple](../../P12_tuple/README.md)

三个字段中，哪一个最先决定处理顺序？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 按多字段排序 | [C50 多字段成绩排序](../../P12_tuple/C50_多字段成绩排序/题目.md)　[题解](../../P12_tuple/C50_多字段成绩排序/题解.md) · [C++](../../P12_tuple/C50_多字段成绩排序/C50.cpp) | 总分降序、第一项降序，仍同分时编号升序。 | `rank.emplace_back(-total, -a, id)` |
| 进阶 · 安排同刻事件 | [C51 最少会议室与编号分配](../../P12_tuple/C51_最少会议室与编号分配/题目.md)　[题解](../../P12_tuple/C51_最少会议室与编号分配/题解.md) · [C++](../../P12_tuple/C51_最少会议室与编号分配/C51.cpp) | 半开会议区间，同刻先退再入，逐场分配最小空闲房号。 | `events.emplace_back(end, 0, i)` |

## [03 字符与字符串](../01_标准库/03_字符串与字符.md)

### [cctype](../../P02_cctype/README.md)

符号出现时是拒绝、跳过，还是结束一个词？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 判断字符类别 | [C20 合法标识符](../../P02_cctype/C20_合法标识符/题目.md)　[题解](../../P02_cctype/C20_合法标识符/题解.md) · [C++](../../P02_cctype/C20_合法标识符/C20.cpp) | 首字符限字母或下划线，后续允许数字，整行都要检查。 | `std::isalpha(first)、std::isalnum(ch)` |
| 进阶 · 过滤再比较 | [C19 忽略标点的回文](../../P02_cctype/C19_忽略标点的回文/题目.md)　[题解](../../P02_cctype/C19_忽略标点的回文/题解.md) · [C++](../../P02_cctype/C19_忽略标点的回文/C19.cpp) | 整行文本只比较字母和数字，字母忽略大小写。 | `std::isalnum(ch)、std::tolower(ch)` |

### [string](../../P01_string/README.md)

要匹配顺序、覆盖次数，还是允许编辑？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 拼接与查找 | [C18 字符串旋转判定](../../P01_string/C18_字符串旋转判定/题目.md)　[题解](../../P01_string/C18_字符串旋转判定/题解.md) · [C++](../../P01_string/C18_字符串旋转判定/C18.cpp) | 两个非空字符串能否通过循环左移变成相同的串？ | `doubled.find(t)` |
| 进阶 · 找最优连续区间 | [C17 最长回文子串](../../P01_string/C17_最长回文子串/题目.md)　[题解](../../P01_string/C17_最长回文子串/题解.md) · [C++](../../P01_string/C17_最长回文子串/C17.cpp) | 连续回文取最长，同长取最左，长度至多 5000。 | `s.substr(bestStart, bestLen)` |
| 进阶 · 找最优连续区间 | [C05 最小覆盖子串](../../P01_string/C05_最小覆盖子串/题目.md)　[题解](../../P01_string/C05_最小覆盖子串/题解.md) · [C++](../../P01_string/C05_最小覆盖子串/C05.cpp) · [图解](../../P01_string/assets/C05.svg) | 找覆盖所需字符及其重复次数的最短子串，并列取最左。 | `s.substr(bestLeft, bestLen)` |
| 综合 · 保留匹配进度或编辑代价 | [C06 编辑距离](../../P01_string/C06_编辑距离/题目.md)　[题解](../../P01_string/C06_编辑距离/题解.md) · [C++](../../P01_string/C06_编辑距离/C06.cpp) · [图解](../../P01_string/assets/C06.svg) | 插入、删除、替换单个字符各花一步，求最少步数。 | `s[i - 1] != t[j - 1]、min({eraseCost, insertCost, alignCost})` |

## [04 映射与集合](../01_标准库/04_映射与集合.md)

### [set](../../P06_set/set/README.md)

先在 [set 接口起步](../../P06_set/set/README.md#接口起步) 里试着插入两个相同的值。第二次插入时，返回值的 `second` 和集合大小各是什么？再想 C27 中两组数据都出现多次的值应输出几次。

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 进阶 · 交集去重 | [C27 集合交集去重](../../P06_set/set/C27_集合交集去重/题目.md)　[题解](../../P06_set/set/C27_集合交集去重/题解.md) · [C++](../../P06_set/set/C27_集合交集去重/C27.cpp) | 两批整数可重复，公共值按升序各输出一次。 | `left.find(x)、common.insert(x)` |
| 综合 · 按值连接相邻段 | [C28 最长连续整数序列](../../P06_set/set/C28_最长连续整数序列/题目.md)　[题解](../../P06_set/set/C28_最长连续整数序列/题解.md) · [C++](../../P06_set/set/C28_最长连续整数序列/C28.cpp) | 顺序不限，忽略重复，找连续整数值最多能有几个。 | `values.insert(x)、values.begin()` |

### [map](../../P05_map/map/README.md)

同一键重复出现，应累加、记首次，还是覆盖？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 统计与一一对应 | [C24 同构字符串](../../P05_map/map/C24_同构字符串/题目.md)　[题解](../../P05_map/map/C24_同构字符串/题解.md) · [C++](../../P05_map/map/C24_同构字符串/C24.cpp) | 对应位置的字符需一一映射，区分大小写。 | `forwardMap.find(a)、reverseMap.find(b)` |
| 进阶 · 查补数或前缀差 | [C23 和为K的最长子数组](../../P05_map/map/C23_和为K的最长子数组/题目.md)　[题解](../../P05_map/map/C23_和为K的最长子数组/题解.md) · [C++](../../P05_map/map/C23_和为K的最长子数组/C23.cpp) | 数组含负数，要最长的和恰好为 K 的非空连续段。 | `first.find(sum - k)、first.emplace(sum, i)` |

### [multimap](../../P05_map/multimap/README.md)

同键的每条记录都要保留吗？读完以后还需要它吗？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 读取同键记录 | [C13 一键多条报名记录](../../P05_map/multimap/C13_一键多条报名记录/题目.md)　[题解](../../P05_map/multimap/C13_一键多条报名记录/题解.md) · [C++](../../P05_map/multimap/C13_一键多条报名记录/C13.cpp) · [图解](../../P05_map/multimap/assets/C13.svg) | 按课程号找出所有报名记录，保留同键输入顺序和重复项。 | `records.emplace(course, student)、records.equal_range(course)` |
| 进阶 · 保序区间检索 | [C25 稳定分数榜区间查询](../../P05_map/multimap/C25_稳定分数榜区间查询/题目.md)　[题解](../../P05_map/multimap/C25_稳定分数榜区间查询/题解.md) · [C++](../../P05_map/multimap/C25_稳定分数榜区间查询/C25.cpp) | 按分数从高到低报告闭区间内的编号，同分保持输入顺序。 | `board.lower_bound(hi)、board.upper_bound(lo)` |
| 综合 · 查询后批量删除 | [C26 任务按时刻批量执行](../../P05_map/multimap/C26_任务按时刻批量执行/题目.md)　[题解](../../P05_map/multimap/C26_任务按时刻批量执行/题解.md) · [C++](../../P05_map/multimap/C26_任务按时刻批量执行/C26.cpp) | 交错加入任务和执行所有已到期任务，同刻按加入顺序。 | `pending.upper_bound(t)、pending.erase(pending.begin(), stop)` |

### [multiset](../../P06_set/multiset/README.md)

每次取走一份，下一次还要利用有序性吗？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 查预算内最大值 | [C29 音乐会售票](../../P06_set/multiset/C29_音乐会售票/题目.md)　[题解](../../P06_set/multiset/C29_音乐会售票/题解.md) · [C++](../../P06_set/multiset/C29_音乐会售票/C29.cpp) | 顾客依次买走一张不超过预算的最贵余票，同价可有多张。 | `tickets.upper_bound(budget)、tickets.erase(it)` |
| 进阶 · 两侧找最近值 | [C30 动态最近邻](../../P06_set/multiset/C30_动态最近邻/题目.md)　[题解](../../P06_set/multiset/C30_动态最近邻/题解.md) · [C++](../../P06_set/multiset/C30_动态最近邻/C30.cpp) | 多重集合支持增删一份，查询最接近目标的值，等距取小。 | `values.lower_bound(x)、values.erase(it)` |

## [05 栈、队列与堆](../01_标准库/05_栈队列与堆.md)

### [stack](../../P09_stack/README.md)

新元素到来时，最近的哪一项还没处理完？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 消除与求值 | [C01 有效括号](../../P09_stack/C01_有效括号/题目.md)　[题解](../../P09_stack/C01_有效括号/题解.md) · [C++](../../P09_stack/C01_有效括号/C01.cpp) · [图解](../../P09_stack/assets/C01.svg) | 三类括号能否正确配对并嵌套，空行也要判断。 | `pending.top()、pending.pop()` |
| 基础 · 消除与求值 | [C39 逆波兰表达式](../../P09_stack/C39_逆波兰表达式/题目.md)　[题解](../../P09_stack/C39_逆波兰表达式/题解.md) · [C++](../../P09_stack/C39_逆波兰表达式/C39.cpp) | 整数与二元运算符组成后缀表达式，除法向零截断。 | `values.top()、values.pop()、values.push(left - right)` |
| 进阶 · 单调栈等候边界 | [C40 柱状图最大矩形](../../P09_stack/C40_柱状图最大矩形/题目.md)　[题解](../../P09_stack/C40_柱状图最大矩形/题解.md) · [C++](../../P09_stack/C40_柱状图最大矩形/C40.cpp) | 连续单位宽柱子内求矩形最大面积，高度由最矮柱限制。 | `pending.top()、pending.pop()、pending.emplace(start, h)` |

### [queue](../../P03_queue/queue/README.md)

先发现就能确定最少步数吗？同一位置还需分状态吗？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 轮转与连通块 | [C31 约瑟夫环报数出列](../../P03_queue/queue/C31_约瑟夫环报数出列/题目.md)　[题解](../../P03_queue/queue/C31_约瑟夫环报数出列/题解.md) · [C++](../../P03_queue/queue/C31_约瑟夫环报数出列/C31.cpp) | 报到 k 离场，下一人重新报 1，要求完整离场顺序。 | `q.front()、q.pop()、q.push(id)` |
| 基础 · 轮转与连通块 | [C07 岛屿数量](../../P03_queue/queue/C07_岛屿数量/题目.md)　[题解](../../P03_queue/queue/C07_岛屿数量/题解.md) · [C++](../../P03_queue/queue/C07_岛屿数量/C07.cpp) · [图解](../../P03_queue/queue/assets/C07.svg) | 只沿上下左右走，数出彼此分开的陆地块。 | `q.emplace(x, y)、q.front()` |
| 进阶 · 按层扩散与计数 | [C32 多源最近距离矩阵](../../P03_queue/queue/C32_多源最近距离矩阵/题目.md)　[题解](../../P03_queue/queue/C32_多源最近距离矩阵/题解.md) · [C++](../../P03_queue/queue/C32_多源最近距离矩阵/C32.cpp) | 多个起点同时可用，求每格到最近起点的四向步数。 | `q.emplace(r, c)、q.front()、q.pop()` |
| 进阶 · 按层扩散与计数 | [C08 腐烂的橘子](../../P03_queue/queue/C08_腐烂的橘子/题目.md)　[题解](../../P03_queue/queue/C08_腐烂的橘子/题解.md) · [C++](../../P03_queue/queue/C08_腐烂的橘子/C08.cpp) · [图解](../../P03_queue/queue/assets/C08.svg) | 多个源同时向四周传播，求全部变坏的最早分钟数。 | `q.size()、q.emplace(x, y)` |
| 进阶 · 按层扩散与计数 | [C33 无权图最短路径计数](../../P03_queue/queue/C33_无权图最短路径计数/题目.md)　[题解](../../P03_queue/queue/C33_无权图最短路径计数/题解.md) · [C++](../../P03_queue/queue/C33_无权图最短路径计数/C33.cpp) | 无权图上求从同一起点到各点的最短路线条数。 | `q.push(v)、q.front()、q.pop()` |
| 进阶 · 按层扩散与计数 | [C09 二分图判定](../../P03_queue/queue/C09_二分图判定/题目.md)　[题解](../../P03_queue/queue/C09_二分图判定/题解.md) · [C++](../../P03_queue/queue/C09_二分图判定/C09.cpp) · [图解](../../P03_queue/queue/assets/C09.svg) | 每条无向边要求两端分属不同组，判断能否满足。 | `q.front()、q.push(v)` |
| 综合 · 树上两遍 BFS | [C12 树的直径](../../P03_queue/queue/C12_树的直径/题目.md)　[题解](../../P03_queue/queue/C12_树的直径/题解.md) · [C++](../../P03_queue/queue/C12_树的直径/C12.cpp) · [图解](../../P03_queue/queue/assets/C12.svg) | 无权树上最远的两点相隔几条边。 | `q.push(start)、q.front()` |

### [deque](../../P03_queue/deque/README.md)

哪一端表示过期，哪一端表示不可能再赢？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 双端操作与翻转 | [C34 双端排队模拟](../../P03_queue/deque/C34_双端排队模拟/题目.md)　[题解](../../P03_queue/deque/C34_双端排队模拟/题解.md) · [C++](../../P03_queue/deque/C34_双端排队模拟/C34.cpp) | 两端随时进出，中途还要多次翻转整列。 | `d.push_front(x)、d.back()、d.pop_back()` |
| 进阶 · 按下标淘汰候选 | [C35 限长最大子段和](../../P03_queue/deque/C35_限长最大子段和/题目.md)　[题解](../../P03_queue/deque/C35_限长最大子段和/题解.md) · [C++](../../P03_queue/deque/C35_限长最大子段和/C35.cpp) | 有负数，求长度在 L 至 R 之间的连续段最大和。 | `q.pop_front()、q.pop_back()、q.front()` |

### [priority_queue](../../P03_queue/priority_queue/README.md)

每次拿走的是全局最小值，还是前 k 大里的最小值？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 堆顶选择与固定名次 | [C36 合并果子](../../P03_queue/priority_queue/C36_合并果子/题目.md)　[题解](../../P03_queue/priority_queue/C36_合并果子/题解.md) · [C++](../../P03_queue/priority_queue/C36_合并果子/C36.cpp) | 任选两堆合并，费用等于两堆之和，求最小总费用。 | `heap.top()、heap.pop()、heap.push(a + b)` |
| 基础 · 堆顶选择与固定名次 | [C37 数据流第K大](../../P03_queue/priority_queue/C37_数据流第K大/题目.md)　[题解](../../P03_queue/priority_queue/C37_数据流第K大/题解.md) · [C++](../../P03_queue/priority_queue/C37_数据流第K大/C37.cpp) | 记录只增不减，随时查询固定第 k 大，重复值各占一名。 | `best.push(x)、best.pop()、best.top()` |
| 进阶 · 维护多个可选来源 | [C38 多路归并](../../P03_queue/priority_queue/C38_多路归并/题目.md)　[题解](../../P03_queue/priority_queue/C38_多路归并/题解.md) · [C++](../../P03_queue/priority_queue/C38_多路归并/C38.cpp) | 合并多份非降序表，保留重复项，允许空表。 | `heap.top()、heap.pop()、heap.emplace(rows[row][col], row, col)` |

## [06 排序、二分与数值算法](../01_标准库/06_排序与常用算法.md)

### [sort 与 copy](../../P10_algorithm/sort/README.md)

排序后还能恢复题目要求的信息吗？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 相等项与主次关键字 | [C52 排序去重](../../P10_algorithm/sort/C52_排序去重/题目.md)　[题解](../../P10_algorithm/sort/C52_排序去重/题解.md) · [C++](../../P10_algorithm/sort/C52_排序去重/C52.cpp) | 把无序整数去重，按升序输出每个不同值。 | `std::unique(a.begin(), a.end())` |
| 进阶 · 排序后从两端取值 | [C64 救生艇最少数量](../../P10_algorithm/sort/C64_救生艇最少数量/题目.md)　[题解](../../P10_algorithm/sort/C64_救生艇最少数量/题解.md) · [C++](../../P10_algorithm/sort/C64_救生艇最少数量/C64.cpp) | 每条船至多坐两人且有总重量上限，求运走所有人最少需要几条船。 | `std::sort(a.begin(), a.end())` |

### [lower_bound 与 upper_bound](../../P10_algorithm/lower_upper_bound/README.md)

在有序表里，等于目标的元素应算在哪一边？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 首末位置和区间计数 | [C53 有序数组的首末位置](../../P10_algorithm/lower_upper_bound/C53_有序数组的首末位置/题目.md)　[题解](../../P10_algorithm/lower_upper_bound/C53_有序数组的首末位置/题解.md) · [C++](../../P10_algorithm/lower_upper_bound/C53_有序数组的首末位置/C53.cpp) | 在非递减数组里查找一个数的首次和末次出现位置。 | `std::equal_range(a.begin(), a.end(), x)` |
| 进阶 · 邻居与预算边界 | [C63 最近的有序数](../../P10_algorithm/lower_upper_bound/C63_最近的有序数/题目.md)　[题解](../../P10_algorithm/lower_upper_bound/C63_最近的有序数/题解.md) · [C++](../../P10_algorithm/lower_upper_bound/C63_最近的有序数/C63.cpp) | 对每次查询，在固定的升序表中找到距离最近的数。 | `std::lower_bound(a.begin(), a.end(), x)` |

### [min 与 max](../../P10_algorithm/min_max/README.md)

最优值取决于过去最低点、上一步，还是左右两边？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 历史最低价 | [C54 一次买卖的最大利润](../../P10_algorithm/min_max/C54_一次买卖的最大利润/题目.md)　[题解](../../P10_algorithm/min_max/C54_一次买卖的最大利润/题解.md) · [C++](../../P10_algorithm/min_max/C54_一次买卖的最大利润/C54.cpp) | 给出按天排列的价格，至多先买一次再在更晚的一天卖一次，求最大利润。 | `std::max(best, price - low)` |
| 进阶 · 以当前位置结尾的最优和 | [C02 最大子数组和](../../P10_algorithm/min_max/C02_最大子数组和/题目.md)　[题解](../../P10_algorithm/min_max/C02_最大子数组和/题解.md) · [C++](../../P10_algorithm/min_max/C02_最大子数组和/C02.cpp) · [图解](../../P10_algorithm/min_max/assets/C02.svg) | 求一段非空连续区间的最大和，允许全部为负。 | `max(x, ending + x)、max(best, ending)` |
| 综合 · 两侧边界 | [C04 接雨水](../../P10_algorithm/min_max/C04_接雨水/题目.md)　[题解](../../P10_algorithm/min_max/C04_接雨水/题解.md) · [C++](../../P10_algorithm/min_max/C04_接雨水/C04.cpp) · [图解](../../P10_algorithm/min_max/assets/C04.svg) | 单位宽的柱间下雨后能留下多少水。 | `max(leftMax, h[left])、max(rightMax, h[right])` |

### [gcd、accumulate 与 iota](../../P11_numeric/README.md)

求和、求最大公约数，还是填入连续编号？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 折叠一列数 | [C49 多个整数的最大公约数](../../P11_numeric/C49_多个整数的最大公约数/题目.md)　[题解](../../P11_numeric/C49_多个整数的最大公约数/题解.md) · [C++](../../P11_numeric/C49_多个整数的最大公约数/C49.cpp) | 一组可含零和负数的整数，求非负最大公约数。 | `std::gcd(g, x)` |
| 基础 · 折叠一列数 | [C48 寻找平衡下标](../../P11_numeric/C48_寻找平衡下标/题目.md)　[题解](../../P11_numeric/C48_寻找平衡下标/题解.md) · [C++](../../P11_numeric/C48_寻找平衡下标/C48.cpp) | 找到第一个左右元素和相等、中心值不参与求和的位置。 | `std::accumulate(a.begin(), a.end(), 0LL)` |

## [07 排列、链表、位集合与动态规划](../01_标准库/07_位运算与进阶工具.md)

### [next_permutation](../../P10_algorithm/next_permutation/README.md)

从原顺序接着走，还是从字典序最小的顺序出发？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 只推进一步 | [C55 下一个更大的数](../../P10_algorithm/next_permutation/C55_下一个更大的数/题目.md)　[题解](../../P10_algorithm/next_permutation/C55_下一个更大的数/题解.md) · [C++](../../P10_algorithm/next_permutation/C55_下一个更大的数/C55.cpp) | 重排一个正整数的全部数字，求严格更大的最小结果。 | `std::next_permutation(s.begin(), s.end())` |
| 进阶 · 枚举全部不同次序 | [C16 含重复字符的全排列](../../P10_algorithm/next_permutation/C16_含重复字符的全排列/题目.md)　[题解](../../P10_algorithm/next_permutation/C16_含重复字符的全排列/题解.md) · [C++](../../P10_algorithm/next_permutation/C16_含重复字符的全排列/C16.cpp) · [图解](../../P10_algorithm/next_permutation/assets/C16.svg) | 按字典序输出所有不同的排列。 | `std::sort(s.begin(), s.end())、std::next_permutation(s.begin(), s.end())` |
| 综合 · 评估每条候选路线 | [C56 最短巡回路线](../../P10_algorithm/next_permutation/C56_最短巡回路线/题目.md)　[题解](../../P10_algorithm/next_permutation/C56_最短巡回路线/题解.md) · [C++](../../P10_algorithm/next_permutation/C56_最短巡回路线/C56.cpp) | 从 1 号城市出发，每个其他城市恰好访问一次再返回 1，求最小总费用。 | `std::next_permutation(order.begin(), order.end())` |

### [list 与 unordered_map](../../P13_list/README.md)

你能否直接定位要移动的节点？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 固定位置前插入 | [C57 破损键盘](../../P13_list/C57_破损键盘/题目.md)　[题解](../../P13_list/C57_破损键盘/题解.md) · [C++](../../P13_list/C57_破损键盘/C57.cpp) | 依次输入字符，`[` 让光标移到行首，`]` 让光标移到行尾，求最终文本。 | `line.insert(cursor, c)` |
| 进阶 · 移动已有节点 | [C58 队列调位](../../P13_list/C58_队列调位/题目.md)　[题解](../../P13_list/C58_队列调位/题解.md) · [C++](../../P13_list/C58_队列调位/C58.cpp) | 把指定人员整体移到另一人之前，执行多次后输出最终次序。 | `line.splice(pos[y], line, pos[x])` |
| 综合 · 索引与淘汰联动 | [C14 LRU缓存](../../P13_list/C14_LRU缓存/题目.md)　[题解](../../P13_list/C14_LRU缓存/题解.md) · [C++](../../P13_list/C14_LRU缓存/C14.cpp) · [图解](../../P13_list/assets/C14.svg) | 容量有限，满时淘汰最久未访问的项，求命中次数。 | `recent.splice(recent.begin(), recent, it->second)、recent.pop_back()` |

### [bitset](../../P14_bitset/README.md)

位号代表编号、总和，还是可到达的终点？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 交集与计数 | [C59 共同关注人数](../../P14_bitset/C59_共同关注人数/题目.md)　[题解](../../P14_bitset/C59_共同关注人数/题解.md) · [C++](../../P14_bitset/C59_共同关注人数/C59.cpp) | 给出两份可以重复登记的关注名单，求同时出现在两份名单中的不同人数。 | `(a & b).count()` |
| 进阶 · 平移可达和 | [C15 分割等和子集](../../P14_bitset/C15_分割等和子集/题目.md)　[题解](../../P14_bitset/C15_分割等和子集/题解.md) · [C++](../../P14_bitset/C15_分割等和子集/C15.cpp) · [图解](../../P14_bitset/assets/C15.svg) | 把正整数按位置分成两组，要求总和相等。 | `can.set(0)、can \|= can << x、can.test(sum / 2)` |
| 综合 · 传递闭包 | [C60 有向图可达性](../../P14_bitset/C60_有向图可达性/题目.md)　[题解](../../P14_bitset/C60_有向图可达性/题解.md) · [C++](../../P14_bitset/C60_有向图可达性/C60.cpp) | 给定静态有向图，回答多次从 u 能否到达 v 的询问。 | `reach[i] \|= reach[k]` |

### [vector 与动态规划](../../P07_vector/动态规划/README.md)

同一个下标在覆盖前后分别代表哪一轮？

| 题型 | 题面、解答与程序 | 题目要求 | 关键接口 |
|---|---|---|---|
| 基础 · 由前驱填写状态 | [C45 爬楼梯](../../P07_vector/动态规划/C45_爬楼梯/题目.md)　[题解](../../P07_vector/动态规划/C45_爬楼梯/题解.md) · [C++](../../P07_vector/动态规划/C45_爬楼梯/C45.cpp) | 每步走 1 级或 2 级，数恰好到顶的不同步长序列。 | `std::vector<int> ways(n + 1, 0)` |
| 基础 · 由前驱填写状态 | [C46 网格最小路径和](../../P07_vector/动态规划/C46_网格最小路径和/题目.md)　[题解](../../P07_vector/动态规划/C46_网格最小路径和/题解.md) · [C++](../../P07_vector/动态规划/C46_网格最小路径和/C46.cpp) | 只可向右或向下移动，求含两端的最小路径和，格子可负。 | `std::min(dp[j], dp[j - 1])` |
| 基础 · 由前驱填写状态 | [C47 数字三角形](../../P07_vector/动态规划/C47_数字三角形/题目.md)　[题解](../../P07_vector/动态规划/C47_数字三角形/题解.md) · [C++](../../P07_vector/动态规划/C47_数字三角形/C47.cpp) | 从顶端逐行下行，每次二选一，求走到底的最大和。 | `std::max(dp[j], dp[j + 1])` |
