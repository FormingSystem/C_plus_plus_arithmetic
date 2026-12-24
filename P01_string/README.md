# string · 用法与题型

[仓库首页](../README.md) › [七章目录](../周末算法备考/01_标准库/README.md) › [03 字符与字符串](../周末算法备考/01_标准库/03_字符串与字符.md) · [字符串专题大纲](string大纲.md)

**本节路线**　拼接与查找 → 找最优连续区间 → 保留匹配进度或编辑代价。先看接口的返回值，再用题目条件决定保存什么。

## 接口起步

下面的 C++20 程序可以单独运行。数据已写在程序里，先预测输出，再与下方结果核对。

```cpp
#include <iostream>
#include <string>
#include <string_view>

int main() {
    std::string s = "abc";
    std::string doubled = s + s;
    std::string_view target = "bca";
    std::cout << doubled.starts_with(target) << ' '
              << doubled.ends_with(target) << ' ';
    auto pos = doubled.find(target);
    if (pos != std::string::npos) std::cout << pos;
}
```

**程序输出**　`0 0 1`

`abcabc` 的前三个和后三个字符都是 `abc`。C++20 的 `starts_with` 和 `ends_with` 只判断指定的一端，结果都为假。不过 `bca` 从下标 1 开始确实出现了，所以 [C18 旋转字符串](C18_旋转字符串/题目.md) 需要在等长的前提下用 `find` 搜整段。

把目标换成 `"abc"`，输出变为 `1 1 0`。下标 0 也算命中，判断存在要写 `pos != std::string::npos`。这里 `std::string_view` 只借用字面量的字符。若写成 `std::string_view view = s + s;`，临时串在这条语句结束时销毁，后续访问视图就不安全了。

## substr 的第二个参数是长度还是结束下标？

头文件　`<string>`。下面的片段放在 `main` 内，先预测最后一行执行后的值。

```cpp
std::string s = "CAxBBAAZ";
auto part = s.substr(4, 3);
auto hit = s.find("BAA");
bool found = hit != std::string::npos;
```

part 为 BAA，hit 为 4，found 为真。下标从 0 开始。窗口最短时先记位置，最后再复制。

find 返回匹配起点或 npos。下标 0 表示开头命中。substr 会复制结果，起点大于 size() 会抛异常，长度过长则截到结尾。

**从一个接口换到另一个。** 在 `aaaaa` 里找 `aaa`，第一次 `find` 得 0。下一次从 1 开始找还能命中，从 3 开始就会漏掉两个重叠位置。A26 统计允许重叠的匹配次数。该题样例 1 的起点是 0、2、4，只输出次数 3。

## 调用后发生了什么

| 调用或表达式 | 操作与边界 | 对照原题 |
|---|---|---|
| `doubled.find(t)` | 先确认等长，再查拼接后的字符串。两端都不相等时，中间仍有可能命中。 | [C18 旋转字符串](C18_旋转字符串/题目.md) · [源码](C18_旋转字符串/C18.cpp) |
| `s.substr(bestStart, bestLen)` | 分别从字符和相邻字符的间隙扩展。本地同长时选最左，平台接受其他最长解。 | [C17 最长回文子串](C17_最长回文子串/题目.md) · [源码](C17_最长回文子串/C17.cpp) |
| `s.substr(bestLeft, bestLen)` | 尚缺的字符数为零才能收缩。无解返回空串，避免从无效位置截取。 | [C05 最小覆盖子串](C05_最小覆盖子串/题目.md) · [源码](C05_最小覆盖子串/C05.cpp) |
| `p.size()` | 先读模板再读文本。成功匹配后退到模板的最长相等真前后缀，保留下一次匹配的进度。 | [A26 kmp算法](A26_kmp算法/题目.md) · [源码](A26_kmp算法/A26.cpp) |
| `s[i - 1] != t[j - 1]` | 第 0 行和第 0 列代表空前缀。当前格需要左、上和左上三格，滚动数组从左向右更新。 | [C06 编辑距离](C06_编辑距离/题目.md) · [源码](C06_编辑距离/C06.cpp) |

## 题型归纳

| 顺序 | 题目要求 | 关键调用 | 题面与答案 |
|---|---|---|---|
| 基础 | 反复把首字符移到末尾，能否得到目标串？ | `doubled.find(t)` | [C18 旋转字符串](C18_旋转字符串/题目.md) · [题解](C18_旋转字符串/题解.md) |
| 进阶 | 找最长回文子串，允许返回任意一个最长解。 | `s.substr(bestStart, bestLen)` | [C17 最长回文子串](C17_最长回文子串/题目.md) · [题解](C17_最长回文子串/题解.md) |
| 进阶 | 覆盖目标串要求的全部字符次数，求唯一最短子串。 | `s.substr(bestLeft, bestLen)` | [C05 最小覆盖子串](C05_最小覆盖子串/题目.md) · [题解](C05_最小覆盖子串/题解.md) |
| 综合 | 统计模板串在文本中的出现次数，允许重叠。 | `p.size()、p[i] == p[j]` | [A26 kmp算法](A26_kmp算法/题目.md) · [题解](A26_kmp算法/题解.md) |
| 综合 | 两串允许为空，最少几次插入、删除或替换可以互相转换？ | `s[i - 1] != t[j - 1]、min({eraseCost, insertCost, alignCost})` | [C06 编辑距离](C06_编辑距离/题目.md) · [题解](C06_编辑距离/题解.md) |

**练习方法**　先点原题确认平台的参数约定。用下方输入手算，写完后再打开题解。要做本地对拍，可在仓库根目录执行 `python 周末算法备考/自测.py C18`，替换题号即可换题。

## 基础例题 · 拼接与查找

### C18　旋转字符串

反复把首字符移到末尾，能否得到目标串？

[C18 旋转字符串](C18_旋转字符串/题目.md) · [力扣 796](https://leetcode.cn/problems/rotate-string/) · [题解](C18_旋转字符串/题解.md) · [C++](C18_旋转字符串/C18.cpp)

**调用**　`doubled.find(t)`。先确认等长，再查拼接后的字符串。两端都不相等时，中间仍有可能命中。

本地样例输入

```text
aabc
bcaa
```

对应输出

```text
YES
```

## 进阶例题 · 找最优连续区间

### C17　最长回文子串

找最长回文子串，允许返回任意一个最长解。

[C17 最长回文子串](C17_最长回文子串/题目.md) · [力扣 5](https://leetcode.cn/problems/longest-palindromic-substring/) · [题解](C17_最长回文子串/题解.md) · [C++](C17_最长回文子串/C17.cpp)

**调用**　`s.substr(bestStart, bestLen)`。分别从字符和相邻字符的间隙扩展。本地同长时选最左，平台接受其他最长解。

本地样例输入

```text
babad
```

对应输出

```text
bab
```

### C05　最小覆盖子串

覆盖目标串要求的全部字符次数，求唯一最短子串。

[C05 最小覆盖子串](C05_最小覆盖子串/题目.md) · [力扣 76](https://leetcode.cn/problems/minimum-window-substring/) · [题解](C05_最小覆盖子串/题解.md) · [C++](C05_最小覆盖子串/C05.cpp) · [图解](assets/C05.svg)

**调用**　`s.substr(bestLeft, bestLen)`。尚缺的字符数为零才能收缩。无解返回空串，避免从无效位置截取。

本地样例输入

```text
CAxBBAAZ
AAB
```

对应输出

```text
BAA
```

## 综合例题 · 保留匹配进度或编辑代价

### A26　kmp算法

统计模板串在文本中的出现次数，允许重叠。

[A26 kmp算法](A26_kmp算法/题目.md) · [牛客 NC149](https://www.nowcoder.com/practice/bb1615c381cc4237919d1aa448083bcc) · [题解](A26_kmp算法/题解.md) · [C++](A26_kmp算法/A26.cpp) · [图解](assets/A26.svg)

**调用**　`p.size()、p[i] == p[j]`。先读模板再读文本。成功匹配后退到模板的最长相等真前后缀，保留下一次匹配的进度。

本地样例输入

```text
ababa
ababababa
```

对应输出

```text
3
```

### C06　编辑距离

两串允许为空，最少几次插入、删除或替换可以互相转换？

[C06 编辑距离](C06_编辑距离/题目.md) · [力扣 72](https://leetcode.cn/problems/edit-distance/) · [题解](C06_编辑距离/题解.md) · [C++](C06_编辑距离/C06.cpp) · [图解](assets/C06.svg)

**调用**　`s[i - 1] != t[j - 1]、min({eraseCost, insertCost, alignCost})`。第 0 行和第 0 列代表空前缀。当前格需要左、上和左上三格，滚动数组从左向右更新。

本地样例输入

```text
abc
yabd
```

对应输出

```text
2
```

## 相邻题型与其他接口

- [C19 验证回文串](../P02_cctype/C19_验证回文串/题目.md)　忽略标点、空格和大小写后是否为回文？ 这是对整行做过滤，数字必须保留。清洗后为空也符合回文条件。
- [C13 字母异位词分组](../P05_map/multimap/C13_字母异位词分组/题目.md)　将字母种类和频次相同的词归在同一组。 排序后的副本作键，原词作值。相同单词重复出现也必须保留每一份。

[03 字符与字符串](../周末算法备考/01_标准库/03_字符串与字符.md) · [七章目录](../周末算法备考/01_标准库/README.md) · [按题名找](../周末算法备考/题库.md) · [图论与树](../周末算法备考/图论.md) · [模拟卷](../周末算法备考/03_模拟/README.md) · [仓库首页](../README.md)
