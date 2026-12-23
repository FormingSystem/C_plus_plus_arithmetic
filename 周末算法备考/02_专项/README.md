# 36 道专项 · 从题目查到数据结构和 STL 接口

[总目录](../README.md) · [更多题型与反例](../选型与反例.md) · [限时模拟](../03_模拟/README.md) · [模拟题接口对照，含提示](../03_模拟/复盘对照.md) · [接口课](../01_标准库/README.md) · [64 道经典](../04_经典/README.md)

**先做题点第一列，查用法点第二列，核对思路和完整程序点最后一列。** 每题都给出独立的 C++20 源文件。接口列省略 `std::`，链接指向配有题目的接口页。树状数组、线段树、并查集、KMP、Trie 等需要自行实现，点对应的“解”看构造，点“码”看调用位置。

选题时可以先用搜索定位 `deque`、`lower_bound`、`前缀`、`最短` 等关键词。时间列以大规模输入为准，默认指一次完整求解，按次列出时另有说明。

## 一　读一行、做统计，还是匹配字符串

遇到“匹配”，先问匹配单位是完整键、某个前缀，还是任意起点的子串。对 `app apple app`，恰等于 app 的记录有 2 条，以 app 开头的有 3 条。

| 题目与要求 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A01 整理检索词](../../P02_cctype/A01_字符清洗与分词/题目.md) | [`getline · isalnum · tolower`](../../P02_cctype/README.md) | 整行扫描，遇到下个词才写空格。试空行和连续符号 | O(n) · [解](../../P02_cctype/A01_字符清洗与分词/题解.md) [码](../../P02_cctype/A01_字符清洗与分词/A01.cpp) |
| [A03 条码有序盘点](../../P05_map/map/A03_有序频数统计/题目.md) | [`map · ++cnt[x]`](../../P05_map/map/README.md) | 要按键升序报告。只查时用 `find`，下标访问可能插入 | O(n log n) · [解](../../P05_map/map/A03_有序频数统计/题解.md) [码](../../P05_map/map/A03_有序频数统计/A03.cpp) |
| [A04 最早的两数之和](../../P05_map/map/A04_两数之和/题目.md) | [`map · find · try_emplace`](../../P05_map/map/README.md) | 先查补数再登记，保留最早下标。换哈希表平均 O(n)，最坏 O(n²) | O(n log(n+1)) · [解](../../P05_map/map/A04_两数之和/题解.md) [码](../../P05_map/map/A04_两数之和/A04.cpp) |
| [A31 含括号算式](../../P09_stack/A31_四则表达式求值/题目.md) | [`stack · top · pop`](../../P09_stack/README.md) | 数字栈配运算符栈。先弹右操作数，同级左结合要先算旧运算 | O(n) · [解](../../P09_stack/A31_四则表达式求值/题解.md) [码](../../P09_stack/A31_四则表达式求值/A31.cpp) |
| [A26 重叠信号](../../P01_string/A26_KMP重叠匹配/题目.md) | [`string · vector<int>`](../../P01_string/README.md) | 单模式在长文本中多次匹配。自己构造 KMP 失配表，命中后仍可复用后缀 | O(n+m) · [解](../../P01_string/A26_KMP重叠匹配/题解.md) [码](../../P01_string/A26_KMP重叠匹配/A26.cpp) |
| [A27 前缀词频](../../P08_array/A27_Trie前缀计数/题目.md) | [`vector · array · emplace_back`](../../P08_array/README.md) | 重复单词也要累计。自己建 Trie，扩容前保留下标，查询按路径取计数 | O(总字符数) · [解](../../P08_array/A27_Trie前缀计数/题解.md) [码](../../P08_array/A27_Trie前缀计数/A27.cpp) |

## 二　排序、二分、双指针和贪心

“找最小”有两条常用路线。已知有序数组，可以直接找第一个合法位置。答案本身没有列出来时，先证明容量从小到大的可行性是“否、否、是、是”，再自己写二分。

| 题目与要求 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A02 多关键字排名](../../P10_algorithm/sort/A02_多关键字排名/题目.md) | [`vector · ranges::sort · 比较器`](../../P10_algorithm/sort/README.md) | 第一个不同字段决定先后。若同分保留输入次序，考虑 `stable_sort` | O(n log n) · [解](../../P10_algorithm/sort/A02_多关键字排名/题解.md) [码](../../P10_algorithm/sort/A02_多关键字排名/A02.cpp) |
| [A09 分数段人数](../../P10_algorithm/lower_upper_bound/A09_有序区间计数/题目.md) | [`ranges::lower_bound · ranges::upper_bound`](../../P10_algorithm/lower_upper_bound/README.md) | 有序 vector 的闭区间计数用右边界减左边界。上界取最大整数也不用加一 | 每次 O(log n) · [解](../../P10_algorithm/lower_upper_bound/A09_有序区间计数/题解.md) [码](../../P10_algorithm/lower_upper_bound/A09_有序区间计数/A09.cpp) |
| [A10 最小运输容量](../../P11_numeric/A10_二分答案求最低运力/题目.md) | [`ranges::max · accumulate · midpoint`](../../P11_numeric/README.md) | 最大单件到总重 S 间二分。不能重排，装得下就接着装，累加初值 `0LL` | O(n log(S+1)) · [解](../../P11_numeric/A10_二分答案求最低运力/题解.md) [码](../../P11_numeric/A10_二分答案求最低运力/A10.cpp) |
| [A32 去重三数之和](../../P10_algorithm/sort/A32_三数之和/题目.md) | [`sort · vector 下标`](../../P10_algorithm/sort/README.md) | 固定最小值，左右指针相向移动。去掉重复答案时要保留可用的重复元素 | O(n²) · [解](../../P10_algorithm/sort/A32_三数之和/题解.md) [码](../../P10_algorithm/sort/A32_三数之和/A32.cpp) |
| [A33 逆序对](../../P10_algorithm/sort/A33_归并统计逆序对/题目.md) | [`vector · copy`](../../P10_algorithm/sort/README.md) | 按原位置分治，归并时右值严格更小才累加剩余左段长度。答案用 64 位 | O(n log n) · [解](../../P10_algorithm/sort/A33_归并统计逆序对/题解.md) [码](../../P10_algorithm/sort/A33_归并统计逆序对/A33.cpp) |
| [A13 最多场会议](../../P04_pair/A13_活动选择/题目.md) | [`sort · pair`](../../P04_pair/README.md) | 按结束时间贪心。半开区间端点相等可衔接。若改成收益最大要重做决策 | O(n log n) · [解](../../P04_pair/A13_活动选择/题解.md) [码](../../P04_pair/A13_活动选择/A13.cpp) |

## 三　同一张账本，修改和查询的先后决定结构

先在纸上写操作的时间顺序。例如 `查询 → 修改 → 查询` 里的第二次查询依赖新值。把修改全放到最后统一处理会改变第一条或第二条答案。

| 题目与要求 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A05 静态区间和](../../P07_vector/vector/A05_静态区间和/题目.md) | [`vector<long long>`](../../P07_vector/vector/README.md) | 下标 0 留给空前缀。第 l 项也要算，减去的是前 l−1 项 | O(n+q) · [解](../../P07_vector/vector/A05_静态区间和/题解.md) [码](../../P07_vector/vector/A05_静态区间和/A05.cpp) |
| [A06 批量调价](../../P07_vector/vector/A06_差分数组/题目.md) | [`vector · 下标读写`](../../P07_vector/vector/README.md) | 所有区间加完才看结果，用差分记录起点和右端后一格 | O(n+m) · [解](../../P07_vector/vector/A06_差分数组/题解.md) [码](../../P07_vector/vector/A06_差分数组/A06.cpp) |
| [A07 和为 K 的段数](../../P05_map/map/A07_和为K的子数组/题目.md) | [`map · find · ++freq[s]`](../../P05_map/map/README.md) | 允许负数。查过去的 s−K 有多少个，先查再写，别忘空前缀 | O(n log n) · [解](../../P05_map/map/A07_和为K的子数组/题解.md) [码](../../P05_map/map/A07_和为K的子数组/A07.cpp) |
| [A23 单点加与区间和](../../P07_vector/vector/A23_树状数组/题目.md) | [`vector · 树状数组`](../../P07_vector/vector/README.md) | 边改边查，自写 `i & -i` 逐层走。更新从待修改下标 i（i ≥ 1）开始，0 不会前进 | 每次 O(log n) · [解](../../P07_vector/vector/A23_树状数组/题解.md) [码](../../P07_vector/vector/A23_树状数组/A23.cpp) |
| [A24 区间加与最大值](../../P07_vector/vector/A24_懒标记线段树/题目.md) | [`vector · max · 懒标记`](../../P07_vector/vector/README.md) | 用线段树。整段增加立即改最大值，部分访问先下推。全负区间不可用 0 兜底 | 每次 O(log n) · [解](../../P07_vector/vector/A24_懒标记线段树/题解.md) [码](../../P07_vector/vector/A24_懒标记线段树/A24.cpp) |
| [A28 区间素数计数](../../P07_vector/vector/A28_埃氏筛与区间计数/题目.md) | [`vector<char> · 前缀和`](../../P07_vector/vector/README.md) | 先筛到上界 N，0 和 1 都排除。从 p² 标记时先检查乘积范围 | O(N log log N + q) · [解](../../P07_vector/vector/A28_埃氏筛与区间计数/题解.md) [码](../../P07_vector/vector/A28_埃氏筛与区间计数/A28.cpp) |

## 四　连续段、单调结构和枚举

把“连续”圈出来。连续段可用两个端点描述。若能任意删掉中间项，两个端点就不足以确定答案，转看后面的子序列与动态规划。

| 题目与要求 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A08 最长无重复片段](../../P08_array/A08_无重复字符的最长子串/题目.md) | [`array · fill · max`](../../P08_array/README.md) | 用最近位置跳过重复项。左界只能前进，用 abba 测回退 | O(n) · [解](../../P08_array/A08_无重复字符的最长子串/题解.md) [码](../../P08_array/A08_无重复字符的最长子串/A08.cpp) |
| [A11 下一个严格更大值](../../P09_stack/A11_每日温度/题目.md) | [`stack · top · pop`](../../P09_stack/README.md) | 栈里放等待答案的下标。相等不能触发“更高” | O(n) · [解](../../P09_stack/A11_每日温度/题解.md) [码](../../P09_stack/A11_每日温度/A11.cpp) |
| [A12 固定窗口最大值](../../P03_queue/deque/A12_滑动窗口最大值/题目.md) | [`deque · front · back`](../../P03_queue/deque/README.md) | 头删过期下标，尾删被新值压过的候选。若要最早位置需保留旧同值 | O(n) · [解](../../P03_queue/deque/A12_滑动窗口最大值/题解.md) [码](../../P03_queue/deque/A12_滑动窗口最大值/A12.cpp) |
| [A20 字典序选 k 人](../../P07_vector/vector/A20_组合回溯/题目.md) | [`vector · push_back · pop_back`](../../P07_vector/vector/README.md) | DFS 递归只选更大编号，余量不足就停。回到父层要撤销 | O(k·C(n,k)) · [解](../../P07_vector/vector/A20_组合回溯/题解.md) [码](../../P07_vector/vector/A20_组合回溯/A20.cpp) |

## 五　从走迷宫到图与树

在草稿上写一个点代表的状态，以及过一条边付出的代价。求最少步数或边权相同且非负时看 A14，只有 0/1 两种边权时看 A36，一般非负权看 A16。等权也要检查正负。例如 1→2、2→3、1→3 的边权均为 −1，直达只走一步，费用却比经 2 中转的 −2 高。遇到负边先看 [图的选型与反例](../选型与反例.md)。若求全网接通且总建造费最小，转到 A22。下表 n 是点数、m 是边数，网格尺寸除外。

| 题目与要求 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A14 等步长迷宫](../../P03_queue/queue/A14_迷宫最短路/题目.md) | [`queue · front · pop`](../../P03_queue/queue/README.md) | BFS 首次入队就写距离。墙、单格、不可达分别测 | O(行×列) · [解](../../P03_queue/queue/A14_迷宫最短路/题解.md) [码](../../P03_queue/queue/A14_迷宫最短路/A14.cpp) |
| [A36 最少反向道路](../../P03_queue/deque/A36_反向道路与0-1最短路/题目.md) | [`deque · emplace_front · emplace_back`](../../P03_queue/deque/README.md) | 原方向成本 0 放队头，逆向成本 1 放队尾。距离可改进 | O(n+m) · [解](../../P03_queue/deque/A36_反向道路与0-1最短路/题解.md) [码](../../P03_queue/deque/A36_反向道路与0-1最短路/A36.cpp) |
| [A16 有向图最短耗时](../../P03_queue/priority_queue/A16_Dijkstra单源最短路/题目.md) | [`priority_queue · greater`](../../P03_queue/priority_queue/README.md) | Dijkstra 用小根堆弹最小距离，跳过旧记录。负边不能照用 | O(n+m log(m+2)) · [解](../../P03_queue/priority_queue/A16_Dijkstra单源最短路/题解.md) [码](../../P03_queue/priority_queue/A16_Dijkstra单源最短路/A16.cpp) |
| [A21 带依赖的任务](../../P03_queue/priority_queue/A21_拓扑排序/题目.md) | [`priority_queue · top`](../../P03_queue/priority_queue/README.md) | 入度为零才入堆，取最小编号。输出不足 n 项说明有环 | O(m+n log n) · [解](../../P03_queue/priority_queue/A21_拓扑排序/题解.md) [码](../../P03_queue/priority_queue/A21_拓扑排序/A21.cpp) |
| [A15 只增边的连通性](../../P11_numeric/A15_并查集动态连通/题目.md) | [`iota · vector · swap`](../../P11_numeric/README.md) | 并查集按集合大小或秩合并根，查找时配合路径压缩 | 初始化 O(n)，每次摊还 O(α(n)) · [解](../../P11_numeric/A15_并查集动态连通/题解.md) [码](../../P11_numeric/A15_并查集动态连通/A15.cpp) |
| [A22 最低总施工费](../../P12_tuple/A22_Kruskal最小生成树/题目.md) | [`tuple · sort · 并查集`](../../P12_tuple/README.md) | Kruskal 按权从小到大尝试，只接受跨分量的边。最后须选够 n−1 条 | O(n+m log(m+1)) · [解](../../P12_tuple/A22_Kruskal最小生成树/题解.md) [码](../../P12_tuple/A22_Kruskal最小生成树/A22.cpp) |
| [A25 最近公共祖先](../../P03_queue/queue/A25_最近公共祖先/题目.md) | [`queue · vector · 位移`](../../P03_queue/queue/README.md) | BFS 定深度，倍增表先拉齐深度再同步跳。根的上级指回自己 | 建表 O(n log n)，查询 O(log n) · [解](../../P03_queue/queue/A25_最近公共祖先/题解.md) [码](../../P03_queue/queue/A25_最近公共祖先/A25.cpp) |
| [A35 上下级不能同选](../../P07_vector/动态规划/A35_树上最大独立集/题目.md) | [`vector · rbegin · rend`](../../P07_vector/动态规划/README.md) | 树形 DP 先处理子节点。分别算选与不选，全负且允许空集时取 0 | O(n) · [解](../../P07_vector/动态规划/A35_树上最大独立集/题解.md) [码](../../P07_vector/动态规划/A35_树上最大独立集/A35.cpp) |

## 六　动态规划的状态、转移方向与内存

先用一句话定义一个表格元素。然后写出“它会读取谁、那些格子要保留上一轮还是当前轮”。下面 W 为背包容量，x 为目标金额。

| 题目与要求 | 数据结构与接口 | 判断依据和易错点 | 时间与实现 |
|---|---|---|---|
| [A17 每件只能拿一次](../../P07_vector/动态规划/A17_0-1背包/题目.md) | [`vector<long long> · max`](../../P07_vector/动态规划/README.md) | 0/1 背包，容量倒序，读取上一轮。允许不装满才可全表初始化为零 | O(nW) · [解](../../P07_vector/动态规划/A17_0-1背包/题解.md) [码](../../P07_vector/动态规划/A17_0-1背包/A17.cpp) |
| [A18 无限硬币恰好付款](../../P07_vector/动态规划/A18_完全背包与零钱兑换/题目.md) | [`vector<int> · min`](../../P07_vector/动态规划/README.md) | 完全背包，允许复用，正序转移。只有金额 0 初始可达 | O(n(x+1)) · [解](../../P07_vector/动态规划/A18_完全背包与零钱兑换/题解.md) [码](../../P07_vector/动态规划/A18_完全背包与零钱兑换/A18.cpp) |
| [A19 严格递增子序列](../../P10_algorithm/lower_upper_bound/A19_最长递增子序列/题目.md) | [`lower_bound · push_back`](../../P10_algorithm/lower_upper_bound/README.md) | 维护每种长度的最小末值。等值替换，最终表未必是实际子序列 | O(n log n) · [解](../../P10_algorithm/lower_upper_bound/A19_最长递增子序列/题解.md) [码](../../P10_algorithm/lower_upper_bound/A19_最长递增子序列/A19.cpp) |
| [A34 两串公共子序列](../../P07_vector/动态规划/A34_最长公共子序列/题目.md) | [`string · vector · swap`](../../P07_vector/动态规划/README.md) | 滚动数组需保留旧左上角。允许跳过，两串不匹配时取上或左的最大值 | O(nm) · [解](../../P07_vector/动态规划/A34_最长公共子序列/题解.md) [码](../../P07_vector/动态规划/A34_最长公共子序列/A34.cpp) |
| [A29 相邻石堆合并](../../P07_vector/动态规划/A29_区间DP合并石堆/题目.md) | [`二维 vector · min`](../../P07_vector/动态规划/README.md) | 区间 DP 枚举最后一次合并的分界。短区间先算，费用用前缀和取 | O(n³) · [解](../../P07_vector/动态规划/A29_区间DP合并石堆/题解.md) [码](../../P07_vector/动态规划/A29_区间DP合并石堆/A29.cpp) |
| [A30 每站恰好一次](../../P07_vector/动态规划/A30_状压DP与哈密顿路径/题目.md) | [`位掩码 · countr_zero · min`](../../P07_vector/动态规划/README.md) | 状态压缩保存访问集合和终点。只从可达状态转移，先算 2ⁿ×n 的内存 | O(2ⁿ·n²) · [解](../../P07_vector/动态规划/A30_状压DP与哈密顿路径/题解.md) [码](../../P07_vector/动态规划/A30_状压DP与哈密顿路径/A30.cpp) |

## 从一道题迁移到另一道

- [A09](../../P10_algorithm/lower_upper_bound/A09_有序区间计数/题解.md) 用 `ranges::lower_bound` 找到第一个不小于阈值的位置，减去 `a.begin()` 才得到小于阈值的人数。[A19](../../P10_algorithm/lower_upper_bound/A19_最长递增子序列/题解.md) 用相同的返回位置决定这次能改进哪种长度的末值。
- [A11](../../P09_stack/A11_每日温度/题解.md) 的候选只等一个更高值，[A12](../../P03_queue/deque/A12_滑动窗口最大值/题解.md) 的候选还会从左侧过期。只允许从一端取出的栈无法直接处理第二个要求。
- [A15](../../P11_numeric/A15_并查集动态连通/题解.md) 只关心能否互达，[A22](../../P12_tuple/A22_Kruskal最小生成树/题解.md) 最小化选中边的总费，[A16](../../P03_queue/priority_queue/A16_Dijkstra单源最短路/题解.md) 最小化从一个源点到每个终点的路程。

[回到总目录](../README.md) · [开始限时模拟](../03_模拟/README.md)
