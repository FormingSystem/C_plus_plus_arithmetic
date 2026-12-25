# 36 道专项 · 从题目查到数据结构和 STL 接口

[总目录](../README.md) · [更多题型与反例](../选型与反例.md) · [限时模拟](../03_模拟/README.md) · [模拟题接口对照，含提示](../03_模拟/复盘对照.md) · [接口课](../01_标准库/README.md) · [64 道经典](../04_经典/README.md) · [112 幅样例推演图](../样例推演.md)

**点题名看中文题意与本地输入输出，点平台编号核对原题。** 第二列链接到接口课，最后一列的“解”和“码”分别打开题解与完整 C++20 程序。平台要求提交函数或类时，按题面保留相应接口，省略本地 `main`。

可搜索 `deque`、`lower_bound`、`前缀` 或 `最短` 等关键词。接口列省略 `std::`，树状数组、线段树、并查集、KMP 和 Trie 等由程序自行实现。时间列按整题计算，单次操作另标。

## 一　读一行、做统计，还是匹配字符串

遇到“匹配”，先问匹配单位是完整键、某个前缀，还是任意起点的子串。对 `app apple app`，恰等于 app 的记录有 2 条，以 app 开头的有 3 条。

| 题目与原题 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A01 最常见的单词](../../P02_cctype/A01_最常见的单词/题目.md) · [力扣 819](https://leetcode.cn/problems/most-common-word/) | [`isalpha · tolower · unordered_map`](../../P02_cctype/README.md) | 统计非禁用词时忽略大小写。先转成 unsigned char 再判字母，行尾也要结算末词 | 总字符 L，平均 O(L)，最坏 O(L²) · [解](../../P02_cctype/A01_最常见的单词/题解.md) [码](../../P02_cctype/A01_最常见的单词/A01.cpp) |
| [A03 合并表记录](../../P05_map/map/A03_合并表记录/题目.md) · [牛客 HJ8](https://www.nowcoder.com/practice/de044e89123f4a7482bd2b214a685201) | [`map · operator[]`](../../P05_map/map/README.md) | 相同索引的数值要相加，按索引升序输出。只统计出现次数会漏掉每条记录的值 | d 种索引，O(n log(d+1)) · [解](../../P05_map/map/A03_合并表记录/题解.md) [码](../../P05_map/map/A03_合并表记录/A03.cpp) |
| [A04 两数之和](../../P05_map/map/A04_两数之和/题目.md) · [力扣 1](https://leetcode.cn/problems/two-sum/) | [`map · find · try_emplace`](../../P05_map/map/README.md) | 返回和为目标值的两个零基下标。先查补数再登记当前值，避免同一个元素用两次 | O(n log(n+1)) · [解](../../P05_map/map/A04_两数之和/题解.md) [码](../../P05_map/map/A04_两数之和/A04.cpp) |
| [A31 表达式求值](../../P09_stack/A31_表达式求值/题目.md) · [牛客 HJ54](https://www.nowcoder.com/practice/9566499a2e1546c0a257e885dfdbf30d) | [`stack · top · pop`](../../P09_stack/README.md) | 求带圆括号的四则算式值。运算符与整数分栈，先弹右操作数，防止减除颠倒 | O(串长) · [解](../../P09_stack/A31_表达式求值/题解.md) [码](../../P09_stack/A31_表达式求值/A31.cpp) |
| [A26 kmp算法](../../P01_string/A26_kmp算法/题目.md) · [牛客 NC149](https://www.nowcoder.com/practice/bb1615c381cc4237919d1aa448083bcc) | [`string · vector<int> · 下标访问`](../../P01_string/README.md) | 在文本中统计模板串出现次数。KMP 匹配成功后沿失配表回退，保留可能重叠的后缀 | O(模板长+文本长) · [解](../../P01_string/A26_kmp算法/题解.md) [码](../../P01_string/A26_kmp算法/A26.cpp) |
| [A27 【模板】字典树 / Trie](../../P08_array/A27_字典树_Trie/题目.md) · [洛谷 P8306](https://www.luogu.com.cn/problem/P8306) | [`array · vector · emplace_back`](../../P08_array/README.md) | 查以指定串开头的记录数。Trie 每经过一个节点就累加，区分大小写，重复串也计入，每组重新建树 | 总字符 L、组数 T，O(62L+256T) · [解](../../P08_array/A27_字典树_Trie/题解.md) [码](../../P08_array/A27_字典树_Trie/A27.cpp) |

## 二　排序、二分、双指针和贪心

“找最小”有两条常用路线。已知有序数组，可以直接找第一个合法位置。答案本身没有列出来时，先证明容量从小到大的可行性是“否、否、是、是”，再自己写二分。

| 题目与原题 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A02 Guidebook](../../P10_algorithm/sort/A02_Guidebook/题目.md) · [AtCoder ABC128 B](https://atcoder.jp/contests/abc128/tasks/abc128_b) | [`ranges::sort · 比较器`](../../P10_algorithm/sort/README.md) | 餐厅按城市名字典序升序、同城按评分降序，输出从 1 开始的原编号。城市名最长 10 个字符 | O(n log(n+1)) · [解](../../P10_algorithm/sort/A02_Guidebook/题解.md) [码](../../P10_algorithm/sort/A02_Guidebook/A02.cpp) |
| [A09 【模板】整数域二分](../../P10_algorithm/lower_upper_bound/A09_整数域二分/题目.md) · [牛客 22353/1001](https://ac.nowcoder.com/acm/contest/22353/1001) | [`ranges::sort · ranges::lower_bound · ranges::upper_bound`](../../P10_algorithm/lower_upper_bound/README.md) | 统计落在闭区间内的元素数，重复值都算。先排序，用首个大于右端的位置减首个不小于左端的位置 | q 次查询共 O((n+q) log(n+1)) · [解](../../P10_algorithm/lower_upper_bound/A09_整数域二分/题解.md) [码](../../P10_algorithm/lower_upper_bound/A09_整数域二分/A09.cpp) |
| [A10 在 D 天内送达包裹的能力](../../P11_numeric/A10_在D天内送达包裹的能力/题目.md) · [力扣 1011](https://leetcode.cn/problems/capacity-to-ship-packages-within-d-days/) | [`ranges::max · accumulate · midpoint`](../../P11_numeric/README.md) | 原序运完全部包裹，求规定天数内的最小运力。从最重单件到总重 S 二分，试装时不重排 | O(n log(S+1)) · [解](../../P11_numeric/A10_在D天内送达包裹的能力/题解.md) [码](../../P11_numeric/A10_在D天内送达包裹的能力/A10.cpp) |
| [A32 三数之和](../../P10_algorithm/sort/A32_三数之和/题目.md) · [力扣 15](https://leetcode.cn/problems/3sum/) | [`sort · vector 下标`](../../P10_algorithm/sort/README.md) | 列出互异的零和三元组。排序后固定首项，用双指针找其余两项。跳过重复答案时要允许用两个同值元素 | O(n²) · [解](../../P10_algorithm/sort/A32_三数之和/题解.md) [码](../../P10_algorithm/sort/A32_三数之和/A32.cpp) |
| [A33 逆序对](../../P10_algorithm/sort/A33_逆序对/题目.md) · [洛谷 P1908](https://www.luogu.com.cn/problem/P1908) | [`vector · copy`](../../P10_algorithm/sort/README.md) | 统计原序中左大右小的下标对。归并时右值严格更小才加左段剩余长度，计数用 64 位 | O(n log(n+1)) · [解](../../P10_algorithm/sort/A33_逆序对/题解.md) [码](../../P10_algorithm/sort/A33_逆序对/A33.cpp) |
| [A13 Movie Festival](../../P04_pair/A13_Movie_Festival/题目.md) · [CSES 1629](https://cses.fi/problemset/task/1629/) | [`pair · sort`](../../P04_pair/README.md) | 求最多能看完几部电影。把结束时刻放在 pair 前面，优先选最早结束的电影，首尾相接也能看 | O(n log(n+1)) · [解](../../P04_pair/A13_Movie_Festival/题解.md) [码](../../P04_pair/A13_Movie_Festival/A13.cpp) |

## 三　区间统计与更新

先在纸上写操作的时间顺序。例如 `查询 → 修改 → 查询` 里的第二次查询依赖新值。把修改全放到最后统一处理会改变第一条或第二条答案。

| 题目与原题 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A05 Static Range Sum Queries](../../P07_vector/vector/A05_Static_Range_Sum_Queries/题目.md) · [CSES 1646](https://cses.fi/problemset/task/1646/) | [`vector<long long> · 下标访问`](../../P07_vector/vector/README.md) | 多次求固定数组的闭区间和。下标 0 存空前缀，含左端 l 就减去前 l−1 项 | q 次查询共 O(n+q) · [解](../../P07_vector/vector/A05_Static_Range_Sum_Queries/题解.md) [码](../../P07_vector/vector/A05_Static_Range_Sum_Queries/A05.cpp) |
| [A06 航班预订统计](../../P07_vector/vector/A06_航班预订统计/题目.md) · [力扣 1109](https://leetcode.cn/problems/corporate-flight-bookings/) | [`vector<int> · 差分`](../../P07_vector/vector/README.md) | 求每班航班的总预订座位数。闭区间在 l 加、r+1 撤销，预留最后一班之后的位置 | m 条记录，O(n+m) · [解](../../P07_vector/vector/A06_航班预订统计/题解.md) [码](../../P07_vector/vector/A06_航班预订统计/A06.cpp) |
| [A07 和为 K 的子数组](../../P05_map/map/A07_和为K的子数组/题目.md) · [力扣 560](https://leetcode.cn/problems/subarray-sum-equals-k/) | [`map · find · ++freq[sum]`](../../P05_map/map/README.md) | 统计和为 k 的连续子数组。先查此前有几个前缀和为 sum−k，再登记当前和，空前缀初始出现一次 | O(n log(n+1)) · [解](../../P05_map/map/A07_和为K的子数组/题解.md) [码](../../P05_map/map/A07_和为K的子数组/A07.cpp) |
| [A23 【模板】树状数组 1](../../P07_vector/vector/A23_树状数组1/题目.md) · [洛谷 P3374](https://www.luogu.com.cn/problem/P3374) | [`vector · 树状数组`](../../P07_vector/vector/README.md) | 单点加和区间求和交替执行。用 `i & -i` 走树状数组，更新从 1 起算，下标 0 无法前进 | 含建树和 m 次操作 O((n+m) log(n+1)) · [解](../../P07_vector/vector/A23_树状数组1/题解.md) [码](../../P07_vector/vector/A23_树状数组1/A23.cpp) |
| [A24 【模板】线段树 1](../../P07_vector/vector/A24_线段树1/题目.md) · [洛谷 P3372](https://www.luogu.com.cn/problem/P3372) | [`vector<long long> · 懒标记线段树`](../../P07_vector/vector/README.md) | 区间加后还要查区间和。整段加 d，节点和增加 d 乘区间长度。部分访问前先下推标记 | 建树 O(n)，每次 O(log(n+1)) · [解](../../P07_vector/vector/A24_线段树1/题解.md) [码](../../P07_vector/vector/A24_线段树1/A24.cpp) |
| [A28 A % B Problem](../../P07_vector/vector/A28_A％BProblem/题目.md) · [洛谷 P1865](https://www.luogu.com.cn/problem/P1865) | [`vector<char> · 质数前缀和`](../../P07_vector/vector/README.md) | 统计闭区间中的质数。先检查两个端点都在 `[1,m]`，越界直接输出 `Crossing the line` | n 次查询共 O(m log log m+n) · [解](../../P07_vector/vector/A28_A％BProblem/题解.md) [码](../../P07_vector/vector/A28_A％BProblem/A28.cpp) |

## 四　连续段、单调结构和枚举

把“连续”圈出来。连续段可用两个端点描述。若能任意删掉中间项，两个端点就不足以确定答案，转看后面的子序列与动态规划。

| 题目与原题 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A08 无重复字符的最长子串](../../P08_array/A08_无重复字符的最长子串/题目.md) · [力扣 3](https://leetcode.cn/problems/longest-substring-without-repeating-characters/) | [`array · fill · max`](../../P08_array/README.md) | 找无重复字符的最长连续段。按最近位置更新左界，不能往回退。用 `abba` 检查结果是否为 2 | O(n) · [解](../../P08_array/A08_无重复字符的最长子串/题解.md) [码](../../P08_array/A08_无重复字符的最长子串/A08.cpp) |
| [A11 每日温度](../../P09_stack/A11_每日温度/题目.md) · [力扣 739](https://leetcode.cn/problems/daily-temperatures/) | [`stack · top · pop`](../../P09_stack/README.md) | 求首次等到更高温度的天数。栈中存等待答案的日期下标，等温不弹出，始终未等到填 0 | O(n) · [解](../../P09_stack/A11_每日温度/题解.md) [码](../../P09_stack/A11_每日温度/A11.cpp) |
| [A12 滑动窗口最大值](../../P03_queue/deque/A12_滑动窗口最大值/题目.md) · [力扣 239](https://leetcode.cn/problems/sliding-window-maximum/) | [`deque · pop_front · pop_back`](../../P03_queue/deque/README.md) | 逐窗求最大值。队首删过期下标，队尾删小于或等于新值的旧候选，窗口满后再记录最大值 | O(n) · [解](../../P03_queue/deque/A12_滑动窗口最大值/题解.md) [码](../../P03_queue/deque/A12_滑动窗口最大值/A12.cpp) |
| [A20 组合](../../P07_vector/vector/A20_组合/题目.md) · [力扣 77](https://leetcode.cn/problems/combinations/) | [`vector · push_back · pop_back`](../../P07_vector/vector/README.md) | 列出 1 到 n 中任选 k 个数的所有组合。依次选更大的数，余量不足就停，递归返回后撤销选择 | 含输出 O(k·C(n,k)) · [解](../../P07_vector/vector/A20_组合/题解.md) [码](../../P07_vector/vector/A20_组合/A20.cpp) |

## 五　网格、图与树

先写出走一步的代价。A14 每步等长，用队列按步数搜索。A36 进入空格和障碍的代价分别是 0 和 1，用双端队列优先处理零代价转移。A16 允许一般非负权，用小根堆取当前距离最小的点。遇到负边先看 [图的选型与反例](../选型与反例.md)。若要求连通全图且总权值最小，转到 A22。图中 n 表示点数，m 表示边数。

| 题目与原题 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A14 二进制矩阵中的最短路径](../../P03_queue/queue/A14_二进制矩阵中的最短路径/题目.md) · [力扣 1091](https://leetcode.cn/problems/shortest-path-in-binary-matrix/) | [`queue · front · emplace`](../../P03_queue/queue/README.md) | 在方阵中八向找最短通路，答案是经过的空格数。起点也算 1，起点或终点被堵返回 −1 | O(n²) · [解](../../P03_queue/queue/A14_二进制矩阵中的最短路径/题解.md) [码](../../P03_queue/queue/A14_二进制矩阵中的最短路径/A14.cpp) |
| [A36 到达角落需要移除障碍物的最小数目](../../P03_queue/deque/A36_到达角落需要移除障碍物的最小数目/题目.md) · [力扣 2290](https://leetcode.cn/problems/minimum-obstacle-removal-to-reach-corner/) | [`deque · emplace_front · emplace_back`](../../P03_queue/deque/README.md) | 四向走到右下角，求最少移除障碍数。进入空格代价 0 放队首，进入障碍代价 1 放队尾 | O(行数×列数) · [解](../../P03_queue/deque/A36_到达角落需要移除障碍物的最小数目/题解.md) [码](../../P03_queue/deque/A36_到达角落需要移除障碍物的最小数目/A36.cpp) |
| [A16 【模板】单源最短路径（标准版）](../../P03_queue/priority_queue/A16_单源最短路径（标准版）/题目.md) · [洛谷 P4779](https://www.luogu.com.cn/problem/P4779) | [`priority_queue · greater · emplace`](../../P03_queue/priority_queue/README.md) | 求源点到所有顶点的最短距离。非负权有向图用 Dijkstra，小根堆弹出旧距离时跳过 | O(n+m log(m+2)) · [解](../../P03_queue/priority_queue/A16_单源最短路径（标准版）/题解.md) [码](../../P03_queue/priority_queue/A16_单源最短路径（标准版）/A16.cpp) |
| [A21 Restricted Permutation](../../P03_queue/priority_queue/A21_Restricted_Permutation/题目.md) · [AtCoder ABC223 D](https://atcoder.jp/contests/abc223/tasks/abc223_d?lang=en) | [`priority_queue · top · push`](../../P03_queue/priority_queue/README.md) | 找符合先后限制的字典序最小排列。每次取最小零入度编号，输出不足 n 项说明有环，应输出 −1 | O(m+n log(n+1)) · [解](../../P03_queue/priority_queue/A21_Restricted_Permutation/题解.md) [码](../../P03_queue/priority_queue/A21_Restricted_Permutation/A21.cpp) |
| [A15 【模板】并查集](../../P11_numeric/A15_并查集/题目.md) · [洛谷 P3367](https://www.luogu.com.cn/problem/P3367) | [`iota · vector · swap`](../../P11_numeric/README.md) | 合并集合、查询两点是否同属一组。只合并两个根，按大小合并并压缩路径，查询输出 `Y` 或 `N` | 初始化 O(n)，每次摊还 O(α(n)) · [解](../../P11_numeric/A15_并查集/题解.md) [码](../../P11_numeric/A15_并查集/A15.cpp) |
| [A22 【模板】最小生成树](../../P12_tuple/A22_最小生成树/题目.md) · [洛谷 P3366](https://www.luogu.com.cn/problem/P3366) | [`tuple · sort · 并查集`](../../P12_tuple/README.md) | 求无向图的最小生成树权值。按权升序取跨分量的边，选不够 n−1 条输出 `orz` | O(n+m log(m+1)) · [解](../../P12_tuple/A22_最小生成树/题解.md) [码](../../P12_tuple/A22_最小生成树/A22.cpp) |
| [A25 【模板】最近公共祖先（LCA）](../../P03_queue/queue/A25_最近公共祖先（LCA）/题目.md) · [洛谷 P3379](https://www.luogu.com.cn/problem/P3379) | [`queue · vector · 位移`](../../P03_queue/queue/README.md) | 多次查指定根的树上两点最近公共祖先。BFS 定深度，倍增先拉齐再同步上跳，一个点可能就是答案 | 建表 O(n log(n+1))，每次 O(log(n+1)) · [解](../../P03_queue/queue/A25_最近公共祖先（LCA）/题解.md) [码](../../P03_queue/queue/A25_最近公共祖先（LCA）/A25.cpp) |
| [A35 没有上司的舞会](../../P07_vector/动态规划/A35_没有上司的舞会/题目.md) · [洛谷 P1352](https://www.luogu.com.cn/problem/P1352) | [`vector · rbegin · max`](../../P07_vector/动态规划/README.md) | 最大化舞会快乐指数，直接上下级不能同选。逆序处理子树，选上级时只能累加各直接下属不参加的结果 | O(n) · [解](../../P07_vector/动态规划/A35_没有上司的舞会/题解.md) [码](../../P07_vector/动态规划/A35_没有上司的舞会/A35.cpp) |

## 六　动态规划的状态、转移方向与内存

先用一句话定义一个表格元素，再列出计算它时读到哪些格子、这些格子应当保留上一轮还是当前轮的值。下面 W 为背包容量，x 为目标金额。

| 题目与原题 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A17 Knapsack 1](../../P07_vector/动态规划/A17_Knapsack_1/题目.md) · [AtCoder DP D](https://atcoder.jp/contests/dp/tasks/dp_d?lang=en) | [`vector<long long> · max`](../../P07_vector/动态规划/README.md) | 每件物品最多用一次，求容量内最大价值。容量倒序读上一轮，价值累加用 64 位 | O(nW) · [解](../../P07_vector/动态规划/A17_Knapsack_1/题解.md) [码](../../P07_vector/动态规划/A17_Knapsack_1/A17.cpp) |
| [A18 零钱兑换](../../P07_vector/动态规划/A18_零钱兑换/题目.md) · [力扣 322](https://leetcode.cn/problems/coin-change/) | [`vector<int> · min`](../../P07_vector/动态规划/README.md) | 求恰好凑出目标金额的最少硬币数。币种可重复使用，金额正序递推，初始只有 0 可达，无解返回 −1 | O(n(x+1)) · [解](../../P07_vector/动态规划/A18_零钱兑换/题解.md) [码](../../P07_vector/动态规划/A18_零钱兑换/A18.cpp) |
| [A19 最长递增子序列](../../P10_algorithm/lower_upper_bound/A19_最长递增子序列/题目.md) · [力扣 300](https://leetcode.cn/problems/longest-increasing-subsequence/) | [`lower_bound · push_back`](../../P10_algorithm/lower_upper_bound/README.md) | 求最长严格递增子序列长度。维护各长度的最小末值，遇到相等的值就替换，表中元素未必来自同一条子序列 | O(n log(n+1)) · [解](../../P10_algorithm/lower_upper_bound/A19_最长递增子序列/题解.md) [码](../../P10_algorithm/lower_upper_bound/A19_最长递增子序列/A19.cpp) |
| [A34 最长公共子序列](../../P07_vector/动态规划/A34_最长公共子序列/题目.md) · [力扣 1143](https://leetcode.cn/problems/longest-common-subsequence/) | [`string · vector · swap · max`](../../P07_vector/动态规划/README.md) | 求两串最长公共子序列长度。允许跳过字符，滚动数组更新前保留旧左上角，不匹配取上方与左方的较大值 | O(nm) · [解](../../P07_vector/动态规划/A34_最长公共子序列/题解.md) [码](../../P07_vector/动态规划/A34_最长公共子序列/A34.cpp) |
| [A29 Slimes](../../P07_vector/动态规划/A29_Slimes/题目.md) · [AtCoder DP N](https://atcoder.jp/contests/dp/tasks/dp_n?lang=en) | [`二维 vector · min`](../../P07_vector/动态规划/README.md) | 只能合并相邻的史莱姆，求最小总费用。先算短区间，枚举最后一次合并的分界，用前缀和取合并费用 | O(n³) · [解](../../P07_vector/动态规划/A29_Slimes/题解.md) [码](../../P07_vector/动态规划/A29_Slimes/A29.cpp) |
| [A30 Hamiltonian Flights](../../P07_vector/动态规划/A30_Hamiltonian_Flights/题目.md) · [CSES 1690](https://cses.fi/problemset/task/1690/) | [`vector · countr_zero · 位掩码`](../../P07_vector/动态规划/README.md) | 从 1 到 n 恰好访问每城一次。按访问集合和终点累计方案，平行航线分别计数，结果对 10⁹+7 取模 | m 条航线，O(m+n²·2ⁿ) · [解](../../P07_vector/动态规划/A30_Hamiltonian_Flights/题解.md) [码](../../P07_vector/动态规划/A30_Hamiltonian_Flights/A30.cpp) |

## 从一道题迁移到另一道

- [A09](../../P10_algorithm/lower_upper_bound/A09_整数域二分/题解.md) 样例 1 中，排序后 `2` 的左右边界偏移为 1 和 4，闭区间 `[2,2]` 的个数为 4−1=3。[A19](../../P10_algorithm/lower_upper_bound/A19_最长递增子序列/题解.md) 也用 `lower_bound` 找第一个不小于当前值的位置，但遇到相等值只替换，不增加长度。
- [A11](../../P09_stack/A11_每日温度/题解.md) 的候选只等一个更高值，[A12](../../P03_queue/deque/A12_滑动窗口最大值/题解.md) 的候选还会从左侧过期。只允许从一端取出的栈无法直接处理第二个要求。
- [A15](../../P11_numeric/A15_并查集/题解.md) 只关心能否互达，[A22](../../P12_tuple/A22_最小生成树/题解.md) 最小化选中边的总费，[A16](../../P03_queue/priority_queue/A16_单源最短路径（标准版）/题解.md) 最小化从一个源点到每个终点的路程。

[回到总目录](../README.md) · [开始限时模拟](../03_模拟/README.md)
