# 第1章 正则表达式匹配：从困难题建立 DP 总视角（Regular Expression Matching）

[专题大纲](大纲.md)　·　[动态规划接口课与机考练习](../P07_vector/动态规划/README.md)　·　[仓库首页](../README.md)

## 1.0 章节内容说明（Chapter Overview）

本章以 LeetCode 10「正则表达式匹配（Regular Expression Matching）」作为动态规划（Dynamic Programming, DP）的入口。

通常动态规划入门会从「爬楼梯（Climbing Stairs）」开始。但本书第一章故意先放正则表达式匹配，原因是：这道题虽然不适合初学者第一次独立推导，却非常适合作为 DP 的总览题。

它会一次性暴露下面这些核心概念：

| 中文术语   | English Term                   | 在本题中的体现                                    |
| ---------- | ------------------------------ | ------------------------------------------------- |
| 子问题     | Subproblem                     | `s` 的前 `i` 个字符与 `p` 的前 `j` 个字符是否匹配 |
| 状态       | State                          | `dp[i][j]`                                        |
| 状态定义   | State Definition               | 明确 `dp[i][j]` 表示什么                          |
| 状态转移   | State Transition               | 根据普通字符、`.`、`*` 分类转移                   |
| 转移方程   | Recurrence Relation            | 用公式表达状态之间的依赖关系                      |
| 边界条件   | Base Case / Boundary Condition | 空字符串、空模式、`a*` 匹配空串                   |
| 重叠子问题 | Overlapping Subproblems        | 不同匹配路径反复遇到相同前缀问题                  |
| 前缀状态   | Prefix State                   | 用 `s[0..i-1]` 和 `p[0..j-1]` 建模                |
| 记忆化搜索 | Memoization / Memoized Search  | 递归搜索时缓存子问题结果                          |
| 表格递推   | Tabulation                     | 直接构造 DP 表                                    |
| 自顶向下   | Top-down                       | 从原问题递归拆解                                  |
| 自底向上   | Bottom-up                      | 从边界状态向最终状态递推                          |

本章的目标不是让你直接背代码，而是建立一个核心认知：

> 动态规划不是先写循环，而是先把原问题拆成一组有限、可复用、可递推的子问题。

------

## 1.1 问题定义：正则表达式匹配到底在问什么（Problem Definition）

### 1.1.1 题意与约定

原题见 [LeetCode 10 · 正则表达式匹配](https://leetcode.cn/problems/regular-expression-matching/)。

给定文本 `s` 和模式 `p`，能否按模式从头到尾读完整段文本，并同时用完模式？结果用 `true` 或 `false` 表示。

- 模式中的小写字母只接受相同字母，点号 `.` 可以接受任意一个字母。
- 如果字母或点号后面紧跟 `*`，这一组可以跳过，也可以重复使用。例如 `b*` 可以读入空串、`b` 或 `bbb`。
- 原题中两串长度均为 1 到 20。`s` 只含小写英文字母，`p` 还允许 `.` 和 `*`。模式合法，每个星号都紧跟一个字母或点号。后文用到的空串来自长度为零的前缀。

试一试，把模式 `b*c` 用在 `c`、`bbc` 和 `bbca` 上。前两次分别跳过 `b*` 和让它读入两个 `b`，最后用 `c` 收尾。第三次还剩一个 `a`，所以失败。

本章第 1.9 节提供 `Solution::isMatch`，由平台调用并读取返回值。若要练习有 `main` 函数、从标准输入读题并打印答案的程序，请转到[动态规划机考题](../P07_vector/动态规划/README.md)。

---

### 1.1.2 题型解读

LeetCode 10 的输入是两个字符串：

```text
s：input string，待匹配字符串
p：pattern，匹配模式
```

题目要求判断：

```text
整个 s 是否能被整个 p 完整匹配。
```

英文中通常称为：

```text
full match
```

或者：

```text
entire string matching
```

也就是说，本题不是问 `p` 是否能匹配 `s` 中的某一段，而是要求：

```text
s must be fully matched.
p must be fully consumed.
```

对应中文含义是：

```text
s 必须全部被匹配。
p 也必须全部参与匹配。
```

------

### 1.1.3 输入对象（Input Objects）

本题有两个核心输入对象。

| 对象 | 中文含义     | English Term |
| ---- | ------------ | ------------ |
| `s`  | 待匹配字符串 | input string |
| `p`  | 匹配模式     | pattern      |

例如：

```text
s = "aab"
p = "c*a*b"
```

这里 `s` 是被检查对象，`p` 是匹配规则。

------

### 1.1.4 特殊符号规则（Special Pattern Symbols）

本题中的 `p` 只有两个特殊符号。

| 符号 | 中文含义                 | English Term       | 说明                     |
| ---- | ------------------------ | ------------------ | ------------------------ |
| `.`  | 匹配任意单个字符         | dot / wildcard dot | 只能匹配一个字符         |
| `*`  | 匹配前一个元素零次或多次 | star / Kleene star | 作用对象是前一个模式字符 |

注意：本题中的 `*` 不是单独匹配任意字符串。

它必须和前一个模式字符绑定在一起：

```text
a*
.*
c*
```

这些才是有效语义单元。

英文题解中经常会这样描述 `*`：

```text
the preceding element repeated zero or more times
```

对应中文含义是：

```text
前一个元素重复零次或多次。
```

------

### 1.1.5 完整匹配语义（Full Match Semantics）

本题最容易被误解的地方是“完整匹配”。

例如：

| `s`             | `p`            | 结果    | 说明                              |
| --------------- | -------------- | ------- | --------------------------------- |
| `"aa"`          | `"a"`          | `false` | `p` 只能匹配一个 `a`              |
| `"aa"`          | `"a*"`         | `true`  | `a*` 可以匹配两个 `a`             |
| `"ab"`          | `".*"`         | `true`  | `.*` 可以匹配任意长度字符串       |
| `"aab"`         | `"c*a*b"`      | `true`  | `c*` 匹配 0 次，`a*` 匹配两个 `a` |
| `"mississippi"` | `"mis*is*p*."` | `false` | 局部可匹配不代表整体可匹配        |

这里的关键是：

```text
full match
```

只要 `s` 或 `p` 有任意一方没有被完整消耗，最终结果就不是完整匹配。

------

## 1.2 为什么需要动态规划（Why Dynamic Programming Is Needed）

最自然的解法是过程模拟（Simulation）：

```text
从左到右扫描 s 和 p。
普通字符就直接比较。
遇到 . 就匹配任意一个字符。
遇到 * 就尽量匹配。
```

这个思路一开始看起来合理，但会在 `*` 上失控。

------

### 1.2.1 直接模拟的问题（Problem With Direct Simulation）

考虑：

```text
s = "aaa"
p = "a*a"
```

如果采用贪心策略（Greedy Strategy），让 `a*` 一次性匹配所有三个 `a`，那么模式最后的 `a` 就没有字符可以匹配，最终失败。

但是正确匹配方式是：

```text
a* 匹配前两个 a。
最后一个 a 匹配模式末尾的 a。
```

所以本题不能只用单一路径模拟。

------

### 1.2.2 `*` 带来的多路径选择（Branching Choices）

`*` 可以匹配：

```text
0 次
1 次
2 次
...
多次
```

英文对应为：

```text
zero occurrence
one occurrence
multiple occurrences
```

因此它会产生多个匹配分支（Branching Choices）。

如果暴力尝试所有分支，就会出现大量重复计算。

------

### 1.2.3 重叠子问题（Overlapping Subproblems）

例如：

```text
s = "aaaaaaaa"
p = "a*a*a*a*"
```

不同的 `a*` 可以用不同方式分配这些 `a`，暴力递归会反复计算类似问题：

```text
s 的前若干字符是否能被 p 的前若干字符匹配？
```

这些重复出现的问题叫：

```text
overlapping subproblems
```

对应中文是：

```text
重叠子问题
```

动态规划适合处理这种问题：

> 原问题可以拆成子问题，并且不同路径会反复遇到相同子问题。

------

## 1.3 从搜索到 DP：三种算法层次（From Search to DP）

这道题可以从三个层次理解。

------

### 1.3.1 递归搜索（Recursive Search）

可以定义：

```text
match(i, j)
```

表示：

```text
s 从 i 开始的后缀，是否能被 p 从 j 开始的后缀匹配。
```

英文表达是：

```text
whether suffix s[i...] matches suffix p[j...]
```

这是自顶向下（Top-down）的思路。

它从完整问题开始，不断递归拆成更小的问题。

------

### 1.3.2 记忆化搜索（Memoized Search / Memoization）

如果给 `match(i, j)` 加缓存：

```text
memo[i][j]
```

那么同一个子问题只计算一次。

这叫：

```text
memoization
```

中文叫：

```text
记忆化
```

它本质上已经是动态规划的一种形态。

------

### 1.3.3 表格递推（Tabulation / Bottom-up DP）

也可以不用递归，而是直接构造二维表：

```text
dp[i][j]
```

表示：

```text
s 的前 i 个字符，是否能被 p 的前 j 个字符完整匹配。
```

英文表达是：

```text
whether the first i characters of s match the first j characters of p
```

这种方法叫：

```text
bottom-up dynamic programming
```

或者：

```text
tabulation
```

中文可以称为：

```text
自底向上动态规划
表格递推
```

本章主要采用这种方式讲解。

------

## 1.4 知识地图：本题暴露出的 DP 骨架（DP Knowledge Map）

下面这张图不是代码流程图，而是本章的知识结构图。

```mermaid
flowchart TD
    A["LeetCode 10: Regular Expression Matching"] --> B["Full Match"]
    A --> C["Subproblem"]
    A --> D["State Definition"]
    A --> E["Base Case"]
    A --> F["State Transition"]
    A --> G["Table Filling Order"]
    A --> H["Pattern Migration"]

    B --> B1["s must be fully matched"]
    B --> B2["p must be fully consumed"]

    C --> C1["Prefix Subproblem"]
    C1 --> C2["first i characters of s"]
    C1 --> C3["first j characters of p"]

    D --> D1["dp[i][j]"]
    D1 --> D2["Boolean State"]

    E --> E1["dp[0][0]"]
    E --> E2["dp[i][0]"]
    E --> E3["dp[0][j]"]

    F --> F1["Normal Character"]
    F --> F2["Dot"]
    F --> F3["Star"]

    F3 --> F31["Zero Occurrence"]
    F3 --> F32["One or More Occurrences"]

    G --> G1["Upper-left Dependency"]
    G --> G2["Left Dependency"]
    G --> G3["Upper Dependency"]

    H --> H1["Wildcard Matching"]
    H --> H2["Edit Distance"]
    H --> H3["Longest Common Subsequence"]
```

这张图表达的是：

正则表达式匹配并不是单纯考 `.` 和 `*`，而是把 DP 的基本结构全部集中在一道题中。

后续学习其他 DP 题时，你会反复遇到这些英文术语：

```text
state
transition
base case
subproblem
recurrence
memoization
tabulation
prefix
```

这些词需要在第一章就建立识别能力。

------

## 1.5 状态定义：`dp[i][j]` 存的是什么（State Definition）

动态规划的第一步不是写循环，而是定义状态。

本题使用二维布尔状态：

```text
dp[i][j]
```

它的中文含义是：

```text
s 的前 i 个字符，是否能被 p 的前 j 个字符完整匹配。
```

英文含义是：

```text
whether the first i characters of s match the first j characters of p
```

这是一个布尔状态：

```text
Boolean state
```

取值只有：

```text
true
false
```

------

### 1.5.1 状态不是当前字符关系（State Is Not Character Pair Matching）

错误理解是：

```text
dp[i][j] 表示 s[i] 和 p[j] 是否匹配。
```

英文可以描述为：

```text
whether character s[i] matches character p[j]
```

这个定义是错误方向。

原因是：本题判断的是完整前缀之间的匹配关系，而不是单个字符之间的匹配关系。

例如：

```text
s = "aab"
p = "c*a*b"
```

最后一个 `b` 和 `b` 虽然相等，但这并不能单独说明整个字符串匹配成功。

你还需要知道：

```text
"aa" 是否已经被 "c*a*" 正确匹配。
```

所以状态必须表达整体前缀关系。

------

### 1.5.2 正确状态是前缀关系（Prefix State）

正确状态定义是：

```text
dp[i][j] 表示 s[0..i-1] 与 p[0..j-1] 是否完整匹配。
```

英文是：

```text
dp[i][j] represents whether prefix s[0..i-1] matches prefix p[0..j-1].
```

这里的关键词是：

```text
prefix
```

即：

```text
前缀
```

字符串 DP 中经常使用前缀状态（Prefix State）建模。

------

### 1.5.3 下标和长度的关系（Index and Length Relationship）

`dp[i][j]` 中的 `i` 和 `j` 表示前缀长度，不是直接表示字符下标。

| 状态       | 对应含义                    |
| ---------- | --------------------------- |
| `dp[0][0]` | 空字符串 `""` 和空模式 `""` |
| `dp[1][1]` | `s[0]` 和 `p[0]`            |
| `dp[2][3]` | `s[0..1]` 和 `p[0..2]`      |
| `dp[m][n]` | 整个 `s` 和整个 `p`         |

因此访问当前前缀最后一个字符时，要使用：

```text
s[i - 1]
p[j - 1]
```

英文表述是：

```text
The last character of the first i characters is s[i - 1].
```

------

### 1.5.4 DP 表结构（DP Table Structure）

假设：

```text
s = "aa"
p = "a*"
```

那么 DP 表尺寸是：

```text
(s.length + 1) * (p.length + 1)
```

也就是：

```text
3 * 3
```

表格如下：

| `dp[i][j]` | `""`    | `"a"`   | `"a*"` |
| ---------- | ------- | ------- | ------ |
| `""`       | `true`  | `false` | `true` |
| `"a"`      | `false` | `true`  | `true` |
| `"aa"`     | `false` | `false` | `true` |

第一行和第一列不是多余的。

它们表示：

```text
empty prefix
```

即：

```text
空前缀
```

------

## 1.6 边界条件：递推从哪里开始（Base Case / Boundary Condition）

DP 必须有递推起点。

这个起点叫：

```text
base case
```

也叫：

```text
boundary condition
```

------

### 1.6.1 `dp[0][0]`：空字符串匹配空模式

```text
dp[0][0] = true
```

中文含义：

```text
空字符串可以被空模式匹配。
```

英文含义：

```text
An empty string matches an empty pattern.
```

这是整个 DP 表的起点。

------

### 1.6.2 `dp[i][0]`：非空字符串不能匹配空模式

当 `i > 0` 时：

```text
dp[i][0] = false
```

中文含义：

```text
非空字符串不能被空模式匹配。
```

英文含义：

```text
A non-empty string cannot match an empty pattern.
```

例如：

```text
s = "a"
p = ""
```

结果一定是：

```text
false
```

------

### 1.6.3 `dp[0][j]`：空字符串能否匹配非空模式

`dp[0][j]` 表示：

```text
空字符串是否能被 p 的前 j 个字符匹配。
```

英文：

```text
whether an empty string matches the first j characters of pattern p
```

这部分不能简单全部设为 `false`。

因为下面这些模式都可以匹配空字符串：

```text
a*
c*
a*b*c*
```

例如：

```text
s = ""
p = "a*b*c*"
```

结果是：

```text
true
```

原因是每个 `x*` 都可以匹配 0 次。

英文描述：

```text
Each x* can match zero occurrences.
```

------

## 1.7 状态转移：当前状态从哪里来（State Transition）

状态转移要回答：

```text
dp[i][j] 可以由哪些旧状态推出？
```

英文表达是：

```text
Which previous states can lead to dp[i][j]?
```

本题只需要观察模式前缀的最后一个字符：

```text
p[j - 1]
```

然后根据它是否为 `*` 分类。

------

### 1.7.1 字符匹配条件（Character Matching Predicate）

以下字符判断只在两个前缀都非空时使用。若 `i = 0`，没有字符可以消耗，只能尝试跳过整组 `x*`。

```text
char_match(s[i - 1], p[j - 1])
```

成立条件是：

```text
p[j - 1] == s[i - 1]
或者
p[j - 1] == '.'
```

英文表达：

```text
p[j - 1] equals s[i - 1], or p[j - 1] is dot.
```

这类判断在英文题解中可以称为：

```text
character matching predicate
```

------

### 1.7.2 情况一：`p[j - 1]` 不是 `*`（Non-star Case）

如果：

```text
p[j - 1] != '*'
```

那么 `p[j - 1]` 只能匹配一个字符。

它可能是：

```text
普通字符
.
```

英文：

```text
normal character
dot
```

如果当前最后一个字符可以匹配，那么：

```text
dp[i][j] = dp[i - 1][j - 1]
```

完整语义是：

```text
如果 s 的最后一个字符和 p 的最后一个字符可以匹配，
那么当前两个前缀是否匹配，
取决于去掉最后一个字符后的两个前缀是否匹配。
```

英文表达：

```text
If the last characters match, dp[i][j] depends on dp[i - 1][j - 1].
```

这个依赖方向叫：

```text
upper-left dependency
```

也就是：

```text
左上方状态依赖
```

------

### 1.7.3 情况二：`p[j - 1]` 是 `*`（Star Case）

如果：

```text
p[j - 1] == '*'
```

那么 `*` 必须和前一个字符组成整体：

```text
p[j - 2]*
```

通常可以抽象成：

```text
x*
```

英文题解常写为：

```text
the preceding element followed by star
```

它有两个核心分支：

```text
匹配 0 次
匹配 1 次或多次
```

英文：

```text
zero occurrence
one or more occurrences
```

------

### 1.7.4 `*` 匹配 0 次（Zero Occurrence）

如果 `x*` 匹配 0 次，那么它可以从模式中删除。

例如：

```text
s = "b"
p = "a*b"
```

这里：

```text
a*
```

匹配 0 个 `a`。

状态转移为：

```text
dp[i][j] = dp[i][j - 2]
```

中文含义：

```text
删除模式末尾的 x*，看剩余模式是否能匹配当前字符串前缀。
```

英文含义：

```text
Remove x* from the pattern and check dp[i][j - 2].
```

这个依赖方向叫：

```text
left dependency
```

也就是：

```text
左侧状态依赖
```

------

### 1.7.5 `*` 匹配 1 次或多次（One or More Occurrences）

如果 `x*` 匹配 1 次或多次，则 `i > 0`，并且当前字符 `s[i - 1]` 必须能被 `x` 匹配。

也就是：

```text
char_match(s[i - 1], p[j - 2])
```

成立。

此时状态转移为：

```text
dp[i][j] = dp[i - 1][j]
```

中文含义：

```text
s 消耗一个字符，但模式 p 仍然保留 x*，因为它还可能继续匹配更多字符。
```

英文含义：

```text
Consume one character from s, but keep x* in the pattern.
```

这里最关键的是为什么不是：

```text
dp[i - 1][j - 2]
```

原因是：

```text
如果 x* 要匹配多个字符，模式 x* 不能被删除。
```

英文：

```text
If x* matches multiple characters, the pattern x* must remain active.
```

这个依赖方向叫：

```text
upper dependency
```

也就是：

```text
上方状态依赖
```

------

### 1.7.6 完整转移方程（Complete Recurrence Relation）

先把整张表设为 `false`，再把 `dp[0][0]` 设为 `true`。按行从上到下填表，行号 `i` 从 0 到 `s.length()`。每行从左到右计算第 1 列至第 `p.length()` 列。左边隔一列、上一行和左上角的状态都已计算完毕。

```text
if p[j - 1] != '*':
    if i > 0 && char_match(s[i - 1], p[j - 1]):
        dp[i][j] = dp[i - 1][j - 1]
else:
    # 合法模式中，星号前必有一个元素，因此 j >= 2。
    dp[i][j] = dp[i][j - 2]
    if i > 0 && char_match(s[i - 1], p[j - 2]):
        dp[i][j] = dp[i][j] || dp[i - 1][j]
```

这里 `&&` 从左到右短路求值。第一行的 `i > 0` 不成立，不能读 `s[-1]` 或上一行，但仍可跳过 `x*`。例如空前缀遇到 `c*a*`，会从 `dp[0][0]` 依次得到 `dp[0][2]` 和 `dp[0][4]`，两格都为真。

这叫：

```text
recurrence relation
```

中文是：

```text
转移方程
递推关系
```

------

## 1.8 状态转移图示（State Transition Diagrams）

### 1.8.1 普通字符或 `.` 的转移图

```mermaid
flowchart TD
    A["dp[i - 1][j - 1]"] --> B["dp[i][j]"]
    C["char_match(s[i - 1], p[j - 1])"] --> B
    D["p[j - 1] is not star"] --> B
```

含义：

```text
当前最后一个字符能匹配，
并且前面的两个前缀已经匹配，
当前状态才成立。
```

英文：

```text
The last characters match, and the previous prefixes match.
```

------

### 1.8.2 `*` 匹配 0 次的转移图

```mermaid
flowchart LR
    A["dp[i][j - 2]"] --> B["dp[i][j]"]
    C["x* matches zero occurrences"] --> B
```

含义：

```text
x* 不消耗 s 中的字符，直接从模式中移除。
```

英文：

```text
x* consumes no character and is removed from the pattern.
```

------

### 1.8.3 `*` 匹配 1 次或多次的转移图

```mermaid
flowchart TD
    A["dp[i - 1][j]"] --> B["dp[i][j]"]
    C["char_match(s[i - 1], p[j - 2])"] --> B
    D["x* remains active"] --> B
```

含义：

```text
x* 消耗一个字符，但模式仍然保留。
```

英文：

```text
x* consumes one character, but remains active.
```

------

### 1.8.4 总转移图

先看 `i = 0` 时哪条路径仍能返回真，再看普通字符匹配失败时落在哪一格。图中的 `x` 指星号前面的字母或点号。

```mermaid
flowchart TD
    A["计算 dp[i][j]，j 至少为 1"] --> B{"p[j - 1] 是星号吗？"}
    B -->|"否"| C{"i 大于 0 且末字符匹配吗？"}
    C -->|"是"| D["取左上角 dp[i - 1][j - 1]"]
    C -->|"否"| N["取 false"]
    B -->|"是"| E["跳过 x*，先取 dp[i][j - 2]"]
    E --> G{"i 大于 0 且 x 能匹配末字符吗？"}
    G -->|"是"| I["与 dp[i - 1][j] 做逻辑或"]
    G -->|"否"| F["保留跳过 x* 的结果"]
    D --> J["写入 dp[i][j]"]
    N --> J
    F --> J
    I --> J
```

当 `i = 0` 时，普通字符分支只能写入 `false`。星号分支仍能沿同一行向左回看两列，因此第一行不一定全为 `false`。

------

## 1.9 示例代码：自底向上 DP 实现（Bottom-up DP Implementation）

代码把判空放进了 `char_match`，传入的是两个前缀的长度。检查普通字符时传 `j`，检查星号前的元素时传 `j - 1`，这样函数内最后访问的模式字符分别为 `p[j - 1]` 和 `p[j - 2]`。

```cpp
#include <string>
#include <vector>

using namespace std;

class Solution {
private:
	static constexpr int STAR_PATTERN_WIDTH = 2;

	static bool char_match(const string &s, const string &p,
			       int s_prefix_len, int p_prefix_len)
	{
		if (s_prefix_len == 0)
			return false;

		if (p[p_prefix_len - 1] == '.')
			return true;

		return s[s_prefix_len - 1] == p[p_prefix_len - 1];
	}

public:
	bool isMatch(string s, string p)
	{
		int s_len = s.size();
		int p_len = p.size();
		vector<vector<bool>> dp(s_len + 1,
					vector<bool>(p_len + 1, false));

		dp[0][0] = true;

		for (int i = 0; i <= s_len; ++i) {
			for (int j = 1; j <= p_len; ++j) {
				if (p[j - 1] != '*') {
					if (char_match(s, p, i, j))
						dp[i][j] = dp[i - 1][j - 1];

					continue;
				}

				if (j < STAR_PATTERN_WIDTH)
					continue;

				/*
				 * 情况一：
				 * p[j - 2]* 匹配 0 次。
				 * 等价于从模式中删除这一组 x*。
				 */
				dp[i][j] = dp[i][j - STAR_PATTERN_WIDTH];

				/*
				 * 情况二：
				 * p[j - 2]* 匹配 1 次或多次。
				 * s 消耗一个字符，模式 x* 保持有效。
				 */
				if (char_match(s, p, i, j - 1))
					dp[i][j] = dp[i][j] || dp[i - 1][j];
			}
		}

		return dp[s_len][p_len];
	}
};
```

设文本长 `m`，模式长 `n`。表中共有 `(m + 1)(n + 1)` 格，每格只做常数次比较和查表。按原题两串非空的约定，时间与辅助空间复杂度均为 `O(mn)`。

------

## 1.10 代码与算法术语对应关系（Code and Algorithm Term Mapping）

| 代码元素                  | 中文算法含义   | English Term                 |
| ------------------------- | -------------- | ---------------------------- |
| `dp`                      | DP 表          | DP table                     |
| `dp[i][j]`                | 状态           | state                        |
| `dp[0][0] = true`         | 边界条件       | base case                    |
| `char_match()`            | 字符匹配判断   | character matching predicate |
| `dp[i - 1][j - 1]`        | 左上状态依赖   | upper-left dependency        |
| `dp[i][j - 2]`            | 左侧状态依赖   | left dependency              |
| `dp[i - 1][j]`            | 上方状态依赖   | upper dependency             |
| 双层循环                  | 表格递推顺序   | tabulation order             |
| `return dp[s_len][p_len]` | 返回原问题答案 | final answer                 |

------

## 1.11 调试与验证：用样例观察 DP 表（Debugging and Verification）

### 1.11.1 示例一：`s = "aa"`，`p = "a*"`

目标：

```text
"aa" 是否能被 "a*" 完整匹配。
```

英文：

```text
whether "aa" fully matches "a*"
```

DP 表：

| `dp[i][j]` | `""`    | `"a"`   | `"a*"` |
| ---------- | ------- | ------- | ------ |
| `""`       | `true`  | `false` | `true` |
| `"a"`      | `false` | `true`  | `true` |
| `"aa"`     | `false` | `false` | `true` |

关键状态：

```text
dp[0][2] = true
```

含义：

```text
空字符串可以被 "a*" 匹配。
```

英文：

```text
An empty string matches "a*" because a* can match zero occurrences.
```

------

### 1.11.2 示例二：`s = "aab"`，`p = "c*a*b"`

目标：

```text
"aab" 是否能被 "c*a*b" 完整匹配。
```

英文：

```text
whether "aab" fully matches "c*a*b"
```

模式拆解：

| 模式片段 | 中文行为         | English Behavior                |
| -------- | ---------------- | ------------------------------- |
| `c*`     | 匹配 0 个 `c`    | matches zero occurrences of `c` |
| `a*`     | 匹配两个 `a`     | matches two occurrences of `a`  |
| `b`      | 匹配最后一个 `b` | matches the last `b`            |

最终结果：

```text
true
```

试着解释从空前缀到整串匹配的每一步。

| 状态 | 已匹配的前缀 | 为什么为真 |
|---|---|---|
| `dp[0][0]` | 空串与空模式 | 初始条件 |
| `dp[0][2]` | 空串与 `c*` | 跳过 `c*` |
| `dp[0][4]` | 空串与 `c*a*` | 再跳过 `a*` |
| `dp[1][4]` | `a` 与 `c*a*` | 由上一行读入一个 `a`，保留 `a*` |
| `dp[2][4]` | `aa` 与 `c*a*` | 再读入一个 `a` |
| `dp[3][5]` | `aab` 与 `c*a*b` | 两边最后一个字符都是 `b`，取左上角 |

如果把文本改成 `aac`，最后一格的普通字符检查失败。即使 `dp[2][4]` 为真，也无法匹配整个文本。

------

## 1.12 本题暴露出的 DP 通用结构（General DP Structure）

### 1.12.1 原问题（Original Problem）

原问题是：

```text
整个 s 是否能被整个 p 匹配？
```

英文：

```text
Does the entire string s match the entire pattern p?
```

对应最终答案：

```text
dp[s_len][p_len]
```

------

### 1.12.2 子问题（Subproblem）

子问题是：

```text
s 的前 i 个字符是否能被 p 的前 j 个字符匹配？
```

英文：

```text
Do the first i characters of s match the first j characters of p?
```

------

### 1.12.3 状态（State）

状态是：

```text
dp[i][j]
```

英文描述：

```text
A boolean state representing whether two prefixes match.
```

------

### 1.12.4 边界条件（Base Cases）

边界条件包括：

```text
dp[0][0] = true
当 i > 0 时，dp[i][0] = false
当 j > 0 时，dp[0][j] 仅在模式前缀可拆成若干个 x* 时为真
```

英文描述：

```text
dp[0][0] is true.
dp[i][0] is false for i > 0.
dp[0][j] depends on whether the pattern prefix can match an empty string.
```

------

### 1.12.5 状态转移（State Transition）

普通字符和点号都要先确认 `i > 0` 且当前字符能匹配，再取左上角的结果。若条件不成立，该格为假。

遇到星号时，先尝试跳过 `x*`，取 `dp[i][j - 2]`。若 `i > 0` 且 `x` 能匹配末字符，还可以取 `dp[i - 1][j]`。两条路径中任意一条成功即可。

------

## 1.13 与后续题型的关系（Relationship to Later DP Patterns）

正则表达式匹配虽然是困难题，但它可以牵引出很多后续 DP 模块。

| 后续题型       | English Term                    | 与本题的关系                    |
| -------------- | ------------------------------- | ------------------------------- |
| 通配符匹配     | Wildcard Matching               | 仍然是模式匹配，但 `*` 语义不同 |
| 最长公共子序列 | Longest Common Subsequence, LCS | 两个字符串前缀之间的关系        |
| 编辑距离       | Edit Distance                   | 两个字符串前缀之间的最小操作数  |
| 交错字符串     | Interleaving String             | 多个前缀之间的组成关系          |
| 不同路径       | Unique Paths                    | 二维表格状态转移                |
| 背包问题       | Knapsack Problem                | 从真假状态扩展到最优值状态      |

后续学习 DP 时，不要把每一道题都看成全新的孤立问题。

你要持续追问：

```text
状态是什么？State
子问题是什么？Subproblem
边界是什么？Base Case
转移从哪里来？State Transition
答案在哪里？Final Answer
```

------

## 1.14 小结（Summary）

本章通过 LeetCode 10「正则表达式匹配（Regular Expression Matching）」建立了 DP 的总视角。

你需要掌握以下结论。

------

### 1.14.1 DP 的第一步是状态定义（State Definition）

中文：

```text
dp[i][j] 表示 s 的前 i 个字符是否能被 p 的前 j 个字符匹配。
```

英文：

```text
dp[i][j] represents whether the first i characters of s match the first j characters of p.
```

这叫：

```text
state definition
```

------

### 1.14.2 DP 的核心是状态转移（State Transition）

中文：

```text
当前状态由已经计算过的旧状态推出。
```

英文：

```text
The current state is derived from previously computed states.
```

这叫：

```text
state transition
```

也可以称为：

```text
recurrence relation
```

------

### 1.14.3 空状态是递推起点（Base Case）

中文：

```text
空字符串和空模式不是细节，而是边界条件。
```

英文：

```text
The empty string and the empty pattern are not details; they are base cases.
```

这叫：

```text
base case
```

或者：

```text
boundary condition
```

------

### 1.14.4 `*` 的本质是多分支转移（Branching Transition）

中文：

```text
* 可以匹配 0 次，也可以匹配 1 次或多次。
```

英文：

```text
Star can match zero occurrences or one or more occurrences.
```

对应状态：

```text
zero occurrence  -> dp[i][j - 2]
one or more      -> dp[i - 1][j]
```

------

### 1.14.5 本题真正训练的是前缀建模（Prefix Modeling）

中文：

```text
字符串 DP 经常不是看当前字符，而是看两个前缀之间的关系。
```

英文：

```text
String DP often models relationships between prefixes, not just current characters.
```

关键词是：

```text
prefix state
```

也就是：

```text
前缀状态
```

------

**下一步**　试做[最长公共子序列](../P07_vector/动态规划/A34_最长公共子序列/题目.md)。仍然用两个前缀长度定位一个格子，这次每格应该保存布尔值还是长度？

[返回专题大纲](大纲.md)　·　[动态规划接口课](../P07_vector/动态规划/README.md)　·　[仓库首页](../README.md)
