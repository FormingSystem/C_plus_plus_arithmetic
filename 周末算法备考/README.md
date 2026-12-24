# C++20 算法机考 · 周末备考

**[仓库首页](../README.md)** · **[搭建 VS Code 练习环境](00_环境/README.md)**　·　[离线编译一题](00_环境/02_编译与样例.md)　·　[用 GoogleTest 查错](00_环境/03_GoogleTest.md)

**[标准库七章目录](01_标准库/README.md)**　·　[64 道经典](04_经典/README.md)　·　[图论与树](图论.md)　·　[全部 112 题](题库.md)

**[按题型选数据结构和 STL 接口](02_专项/README.md)**　·　[换一个条件怎么做](选型与反例.md)　·　[直接开卷，先不看提示](03_模拟/README.md)　·　[交卷前检查](考前检查.md)

适合已经能写循环、条件、函数的读者。题目采用 C++20、标准输入输出，允许 STL。全套含 23 节接口课、7 章标准库、64 道经典、36 道专项、两套 90 分钟卷和一套 120 分钟挑战卷。112 道题均有平台原题。题名链接打开本地中文题意，平台编号直达原题。试卷分组、时长和分值供自测，未绑定某一厂商考纲。

[动态规划专题](../Dynamic_Programming/大纲.md)另收录正则表达式匹配的第 1 章，使用平台函数接口。准备标准输入输出机考时，先练 [9 道动态规划题](../P07_vector/动态规划/README.md)。

## 同一组数，什么时候需要保留前缀和的次数？

用同一组数据 `3 -2 2 3` 练 [A05 Static Range Sum Queries](../P07_vector/vector/A05_Static_Range_Sum_Queries/题目.md) 和 [A07 和为 K 的子数组](../P05_map/map/A07_和为K的子数组/题目.md)。前者给定左右端点，查询第 2 到第 4 项的和，计算 `6−3=3` 即可。后者只给目标和 3，需要找出所有符合条件的非空连续段。你会把哪些信息存下来？

| 题目改动 | 应保存的状态 | 先看哪道题 |
|---|---|---|
| 多次查询同一数组，区间端点已知 | `vector<long long>` 存前缀和，两次读表相减 | [A05 Static Range Sum Queries](../P07_vector/vector/A05_Static_Range_Sum_Queries/题目.md) |
| 求和恰为 K 的连续段数 | `map` 记录每个前缀和的出现次数，`find` 查需要的旧值 | [A07 和为 K 的子数组](../P05_map/map/A07_和为K的子数组/题目.md) |
| 单点加与区间求和交替进行 | 在 `vector` 上实现树状数组，按最低置位更新 | [A23 【模板】树状数组 1](../P07_vector/vector/A23_树状数组1/题目.md) |
| 整段加与区间求和交替进行 | 线段树维护区间和，整段增加时把增量乘以区间长度，记录待下推的增量 | [A24 【模板】线段树 1](../P07_vector/vector/A24_线段树1/题目.md) |

按第 1 项起算，和为 3 的四段分别为 [1,1]、[1,3]、[2,4]、[4,4]。如果你只存“见过哪些前缀和”，最后一笔就会漏掉一种选择。更多这样的对照放在 [专项总表](02_专项/README.md) 和 [模拟题复盘表，含提示](03_模拟/复盘对照.md)。

## 只有一个周末，怎么练

- **只剩 2 小时**　先做 [卷一](03_模拟/README.md)，严格计时 90 分钟。把剩下 30 分钟花在第一道没做对的题上，写下最小反例，关掉题解再写一遍。
- **还有两个晚上**　第一晚 90 分钟练 [A04](../P05_map/map/A04_两数之和/题目.md)、[A07](../P05_map/map/A07_和为K的子数组/题目.md)、[A10](../P11_numeric/A10_在D天内送达包裹的能力/题目.md)、[A12](../P03_queue/deque/A12_滑动窗口最大值/题目.md)。第二晚练 [A14](../P03_queue/queue/A14_二进制矩阵中的最短路径/题目.md)、[A16](../P03_queue/priority_queue/A16_单源最短路径（标准版）/题目.md)、[A17](../P07_vector/动态规划/A17_Knapsack_1/题目.md)、[A19](../P10_algorithm/lower_upper_bound/A19_最长递增子序列/题目.md)。每题先给自己 15 分钟写出能跑的版本，最后半小时复盘。
- **基础题已经能独立写完**　用 [专业挑战卷](03_模拟/README.md) 连做 120 分钟。复盘后从 [A21](../P03_queue/priority_queue/A21_Restricted_Permutation/题目.md)、[A23](../P07_vector/vector/A23_树状数组1/题目.md)、[A26](../P01_string/A26_kmp算法/题目.md)、[A29](../P07_vector/动态规划/A29_Slimes/题目.md)、[A30](../P07_vector/动态规划/A30_Hamiltonian_Flights/题目.md)、[A35](../P07_vector/动态规划/A35_没有上司的舞会/题目.md) 里挑两道薄弱题重写。另一套 90 分钟卷留到考前完整计时。

## 忘了接口，按操作回查

七章反复使用同一批分数 `8 3 8 1 6`。第 2 章要找回原编号，第 4 章要删掉一个 8，第 5 章要随时报告第 k 名。试着解释这三题为什么保留的信息不同。

| 我现在需要做什么 | 标准库与常用接口 | 连起来练 |
|---|---|---|
| 整行、空行、多组、直到 EOF，处理大数 | [01 输入与数值](01_标准库/01_输入输出与数值.md) · `cin`、`ignore`、`getline`、`istringstream` | [A05](../P07_vector/vector/A05_Static_Range_Sum_Queries/题目.md) |
| 建表、初始化、保留下标、存图 | [02 序列与记录](01_标准库/02_数组与序列.md) · `vector`、`span`、`erase`、`pair`、`tuple` | [A08](../P08_array/A08_无重复字符的最长子串/题目.md) · [A25](../P03_queue/queue/A25_最近公共祖先（LCA）/题目.md) |
| 清洗文本、截取字段、判断字符 | [03 字符与字符串](01_标准库/03_字符串与字符.md) · `starts_with`、`ends_with`、`find`、`substr` | [A01](../P02_cctype/A01_最常见的单词/题目.md) · [A26](../P01_string/A26_kmp算法/题目.md) |
| 计数、去重、查前驱、单删重复项 | [04 映射与集合](01_标准库/04_映射与集合.md) · `map`、`set`、`contains`、`find` | [A03](../P05_map/map/A03_合并表记录/题目.md) · [A04](../P05_map/map/A04_两数之和/题目.md) |
| 保留待处理项、按层或按代价取出 | [05 栈、队列与堆](01_标准库/05_栈队列与堆.md) · `stack`、`queue`、`deque`、`priority_queue` | [A11](../P09_stack/A11_每日温度/题目.md) · [A36](../P03_queue/deque/A36_到达角落需要移除障碍物的最小数目/题目.md) |
| 排序、二分、离散化、累加与过滤 | [06 排序、二分与数值算法](01_标准库/06_排序与常用算法.md) · `ranges::sort`、`ranges::unique`、`ranges::lower_bound`、`midpoint` | [A09](../P10_algorithm/lower_upper_bound/A09_整数域二分/题目.md) · [A33](../P10_algorithm/sort/A33_逆序对/题目.md) |
| 集合状态、部分排序、枚举、周期、LRU | [07 排列、链表、位集合与动态规划](01_标准库/07_位运算与进阶工具.md) · `popcount`、`countr_zero`、`bitset`、`list::splice` | [A20](../P07_vector/vector/A20_组合/题目.md) · [A30](../P07_vector/动态规划/A30_Hamiltonian_Flights/题目.md) |

## 四组原题对照

先读两个题面，分别写出所需状态，再看接口课如何调用。每组都可从题名进入本地题解，也可以点编号在平台作答。

| 第一题 | 第二题 | 读题时要分清什么 |
|---|---|---|
| [C61 A+B(1)](../P15_iostream/C61_A+B（1）/题目.md) · [牛客 5657/A](https://ac.nowcoder.com/acm/contest/5657/A) | [C62 A+B(7)](../P15_iostream/C62_A+B（7）/题目.md) · [牛客 5657/G](https://ac.nowcoder.com/acm/contest/5657/G) | 一组恰好两个数，还是一整行？ |
| [A04 两数之和](../P05_map/map/A04_两数之和/题目.md) · [力扣 1](https://leetcode.cn/problems/two-sum/) | [A07 和为 K 的子数组](../P05_map/map/A07_和为K的子数组/题目.md) · [力扣 560](https://leetcode.cn/problems/subarray-sum-equals-k/) | 要返回两个下标，还是连续段的数量？哈希表的值该存什么？ |
| [M02 将区间分为最少组数](../P05_map/map/M02_将区间分为最少组数/题目.md) · [力扣 2406](https://leetcode.cn/problems/divide-intervals-into-minimum-number-of-groups/) | [M08 规划兼职工作](../P10_algorithm/lower_upper_bound/M08_规划兼职工作/题目.md) · [力扣 1235](https://leetcode.cn/problems/maximum-profit-in-job-scheduling/) | 端点相等的两个区间能否放在一起？前者共享端点会冲突，后者可以在同一时刻交接。 |
| [A14 二进制矩阵中的最短路径](../P03_queue/queue/A14_二进制矩阵中的最短路径/题目.md) · [力扣 1091](https://leetcode.cn/problems/shortest-path-in-binary-matrix/) | [M04 网格中的最短路径](../P03_queue/queue/M04_网格中的最短路径/题目.md) · [力扣 1293](https://leetcode.cn/problems/shortest-path-in-a-grid-with-obstacles-elimination/) | 前者允许斜走且计入起点，后者只走四个方向。消除障碍的剩余次数如何进入状态？ |

## 用自己的程序自测

题目放在仓库根目录的各个接口文件夹内。例如 `P05_map/map/A04_两数之和/` 里有 `题目.md`、`题解.md` 和 `A04.cpp`。请保留所有 P 开头的接口目录与本手册的相对位置。平台函数题会列出原始接口以及本地样例的读写约定。每份参考程序都带 `main`，可独立编译。按平台要求提交类或函数时省略本地入口。把自己的解法另存为一个单文件，保留参考版本。没有 Python 时也可以直接在自己的 IDE 里编译 C++20，把题面的输入粘贴到标准输入。

在仓库根目录打开 PowerShell，先进入手册目录，再按需选择一条测试命令。如果已经在手册目录，跳过第一行。脚本需要 Python 3.9 或更高版本和 PATH 中的 g++，仅执行自己信任的本地程序。

```powershell
Set-Location -LiteralPath '.\周末算法备考'

# 指定自己的文件。若文件在别处，替换第二个参数为完整路径。
python .\自测.py A07 .\我的解法.cpp

# 省略文件，验证该题的参考程序
python .\自测.py A07

# 检查教材结构、链接与起步程序
python .\自测.py CHECK

# 依次为 64 道经典、36 道专项、12 道模拟，最后一条检查教材并运行全部 112 题
python .\自测.py C
python .\自测.py A
python .\自测.py M
python .\自测.py ALL
```

[自测脚本](自测.py) 从题面读取每一组样例，再跑针对常见误解的补充输入。`ALL` 会先执行 [教材检查](内容检查.py)。缺少来源、原题链接重复、缺少题解、题号错配、首组样例不同或起步程序输出错误都会使检查失败。修改教材前请看[内容规范与验收方法](内容规范.md)。单题和 `C`、`A`、`M` 分组模式可以独立运行。

脚本以 `-std=c++20 -O2` 从标准输入编译单文件，编译器报错中的 `<stdin>` 指你的源码。请把解法写在同一个文件里，避免依赖本地头文件。每题在独立临时目录中运行，编译限 60 秒，每个用例限 3 秒，编译和每次运行的标准输出与标准错误分别按合计 1 MiB 封顶。

先看报错的题号和用例。若提示“内容一致，空白格式不同”，逐行检查末尾空格和换行。脚本只统一 CRLF 与 LF，并容许末尾省去一个换行。输入和输出过长时只显示开头，可按题号在 `自测.py` 的 `EXTRA` 中还原补充数据。脚本不限制内存，也不隔离程序权限。通过本地测试后，仍要按考场限制核对复杂度、最大数据量和输出格式。

[先做卷一](03_模拟/README.md) · [专项对照表](02_专项/README.md) · [考前检查](考前检查.md)
