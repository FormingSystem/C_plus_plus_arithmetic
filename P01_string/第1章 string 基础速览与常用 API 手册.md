# 第1章 `std::string` 基础速览与常用 API 手册

[字符串专题大纲](string大纲.md)　·　[第 2 章 · 题型识别](第2章%20算法考试里字符串题的题型识别.md)

> **[string · 接口用法与配套题](README.md)**　substr 的第二个参数是长度还是结束下标？
>
> 找覆盖所需字符及其重复次数的最短子串，并列取最左。收缩时维护还缺的字符总数，只记录最优起点和长度，最后才调用substr。
>
> [C05 最小覆盖子串](C05_最小覆盖子串/题目.md)　[题解](C05_最小覆盖子串/题解.md) · [C++](C05_最小覆盖子串/C05.cpp) · [图解](assets/C05.svg)
>
> 继续练　[KMP重叠匹配](A26_KMP重叠匹配/题目.md) · [编辑距离](C06_编辑距离/题目.md)

**本章目录**

- 1.1 `std::string` 的本质
- 1.2 构造与初始化
- 1.3 访问类 API
- 1.4 大小与状态类 API
- 1.5 修改类 API
- 1.6 截取与搜索类 API
- 1.7 迭代器与遍历方式
- 1.8 与 `<algorithm>` 联动的高频操作
- 1.9 字符处理函数与字符串题的关系
- 1.10 本章速记表

这一章的目标不是立刻做难题，而是先把 `string` 这个容器本身讲扎实。因为算法考试里，很多字符串题并不是不会算法，而是：

- API 用错
- 下标边界写错
- `find` / `substr` / `erase` 语义记混
- 把字符串当 C 风格字符数组处理，结果写出很多不必要错误

------

## 1.1 `std::string` 的本质

### 1.1.1 它是什么

`std::string` 本质上是 **C++ 标准库提供的动态字符串类**。
它负责管理一段字符序列，并且自动处理：

- 内存分配
- 扩容
- 拷贝
- 拼接
- 子串截取
- 查找
- 比较

也就是说，在算法考试中，`string` 不是“语法糖”，而是一个真正的**容器类**。

它和 `vector<char>` 很像，但它额外提供了很多专门面向字符串问题的接口，例如：

- `substr`
- `find`
- `compare`
- `c_str`

所以考试场景里，**凡是题目明确是字符串问题，默认优先考虑 `std::string`，而不是手写 `char[]`**。

------

### 1.1.2 连续存储特性

从 C++11 起，`std::string` 保证字符在内存中连续存储。
这意味着：

- 可以通过下标随机访问：`s[i]`
- 可以把它视为“类似数组”的结构
- 可以配合双指针、滑动窗口、前后扫描等算法

例如：

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "hello";

	cout << s[0] << '\n';	// h
	cout << s[1] << '\n';	// e
	cout << s[4] << '\n';	// o

	return 0;
}
```

这正是为什么很多字符串题可以直接套：

- 双指针
- 滑动窗口
- 前缀思想
- 区间扫描

因为它本质上就是一个“可随机访问的字符序列”。

------

### 1.1.3 长度与容量的区别

这里必须严格区分两个概念：

#### 1. 长度 `size()` / `length()`

表示当前字符串里有多少个有效字符。

#### 2. 容量 `capacity()`

表示当前底层已经分配好的存储空间最多能容纳多少字符而不扩容。

考试里最重要的是长度，不是容量。

例如：

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "abc";

	cout << s.size() << '\n';
	cout << s.length() << '\n';
	cout << s.capacity() << '\n';

	return 0;
}
```

你需要记住的是：

- `size()` 和 `length()` 对 `string` 等价
- 算法题几乎都只关心 `size()`
- `capacity()` 几乎不作为考试重点

------

### 1.1.4 `std::string` 与 C 风格字符串的关系

C 风格字符串是：

```cpp
char str[] = "hello";
```

它依赖 `'\0'` 作为结束标记。

而 `std::string` 是类对象，它自己记录长度，不靠你手动找 `'\0'` 才知道多长。

例如：

```cpp
string s = "hello";
cout << s.size() << '\n';	// 5
```

这比 `strlen` 更稳，因为：

- 不需要手动遍历找结束符
- 不容易越界
- 支持直接拼接、截取、比较

#### 考试中的结论

除非题目明确要求你操作字符数组，或者要和某些 C 接口交互，否则：

**字符串题优先使用 `std::string`。**

------

### 1.1.5 为什么算法考试里优先用 `string`

因为它天然支持以下高频动作：

- 随机访问字符
- 截取子串
- 查找字符 / 子串
- 字典序比较
- 反转 / 排序
- 动态拼接

这意味着很多题目你不需要自己造轮子。

例如一道非常常见的题：

> 判断两个字符串是否互为前缀关系

你可以直接用：

- `substr`
- `find`
- 比较操作

而不是手写大量字符循环。

------

## 1.2 构造与初始化

这一节先把最常见构造方式过一遍。考试中最有用的是“会读代码”和“会快速写出初始化”。

------

### 1.2.1 默认构造

```cpp
string s;
```

这会构造一个空字符串。

#### 作用

得到一个初始为空的字符串对象。

#### 场景

- 用于逐步拼接答案
- 作为临时变量
- 回溯 / DFS 中维护路径
- 滑动窗口中构造结果串

#### 示例

```cpp
string ans;
ans += 'a';
ans += 'b';
cout << ans << '\n';	// ab
```

#### 易错点

空字符串没有第一个正文字符。C++20 中，`s[s.size()]` 可以读取，值是终止字符 `'\0'`。不要把它当成正文，也不能向该位置写入非零字符。当下标大于 `size()` 时，`operator[]` 的行为未定义。

```cpp
string s;
bool empty_end = (s[0] == '\0');  // true，读取的是终止字符
if (!s.empty()) {
    cout << s.front();          // 非空时才有首字符
}
```

同样的空串上，`s.at(0)` 会抛出 `std::out_of_range`。直接调用 `s.front()` 或 `s.back()` 的行为未定义。

------

### 1.2.2 用字面量构造

```cpp
string s = "hello";
string t("world");
```

#### 作用

最常见初始化方式。

#### 场景

- 输入样例测试
- 固定模式串
- 题目里给的常量串

#### 示例

```cpp
string pattern = "abc";
string text = "abcabc";
```

------

### 1.2.3 重复字符构造

```cpp
string s(5, 'a');
```

得到：

```cpp
"aaaaa"
```

#### 作用

构造长度固定、字符相同的字符串。

#### 场景

- 初始化结果数组
- 构造掩码字符串
- 填充默认字符
- 贪心 / 模拟题中先占位

#### 示例

```cpp
string stars(10, '*');
cout << stars << '\n';	// **********
```

#### 算法题典型用途

##### 例：初始化答案串

某些题目要求构造一个长度为 `n` 的字符串，再逐位填充：

```cpp
int n = 6;
string ans(n, '0');

ans[0] = '1';
ans[3] = '7';

cout << ans << '\n';	// 100700
```

##### 易错点

第一个参数是“个数”，第二个参数是“字符”，不要写反。

错误写法：

```cpp
string s('a', 5);  // 可以编译，但参数写反了
```

在 ASCII 环境中，`'a'` 转为个数 97，`5` 转为编码为 5 的控制字符。因此 `s.size()` 是 97。要得到 `"aaaaa"`，应写 `string s(5, 'a');`。

------

### 1.2.4 子串构造

```cpp
string s = "abcdef";
string sub(s, 2, 3);	// 从下标2开始取3个字符 -> "cde"
```

#### 参数含义

- 第1个参数：原字符串
- 第2个参数：起始下标
- 第3个参数：长度（如果子串的长度大于母串长度，则超过部分作废）

#### 场景

- 从已有字符串中提取某段
- 直接构造局部结果
- 字符串分段处理

#### 示例

```cpp
string s = "algorithm";
string part(s, 1, 4);
cout << part << '\n';	// lgor
```

#### 易错点

这里第三个参数是“长度”，不是结束位置。

很多人会误以为：

```cpp
string sub(s, 2, 5);
```

是 `[2, 5]`，其实不是。
它表示从 `2` 开始取 `5` 个字符。

------

### 1.2.5 从字符数组构造

```cpp
char str[] = "hello";
string s = str;
```

#### 场景

- C 接口读入后转 `string`
- 老代码迁移
- 混合题环境

#### 示例

```cpp
char str[] = "abcde";
string s(str);
cout << s << '\n';
```

------

## 1.3 访问类 API

这一节是算法题最常用的一节。
因为绝大部分字符串题，本质都在不断访问字符。

------

### 1.3.1 `operator[]`

```cpp
s[i]
```

#### 作用

通过下标直接访问第 `i` 个字符。

#### 时间复杂度

```
O(1)
```

#### 使用场景

- 双指针
- 滑动窗口
- 普通遍历
- 比较两个字符串对应位置字符

#### 示例

```cpp
string s = "hello";
cout << s[0] << '\n';	// h
cout << s[4] << '\n';	// o
```

#### 可读可写

```cpp
string s = "hello";
s[0] = 'H';
cout << s << '\n';	// Hello
```

#### 题目：元音统计与连续区间分析

给定一个字符串 `s`，请你完成下面 4 个任务：

1. 统计字符串中元音字母总数
    元音定义为：`a e i o u`，大小写不敏感。
2. 分别统计每种元音出现的次数
    即输出 `a e i o u` 各自出现多少次。
3. 求出**最长连续元音子串**的长度。
4. 若存在最长连续元音子串，输出它的**起始下标**（按原字符串下标，从 `0` 开始）。
    若有多个最长区间，输出最早出现的那个。

注意：

- 大小写不敏感。
- 非字母字符不算元音，但仍然参与下标计算。
- 空字符串需要正确处理。

------

##### 输入示例

```
Ae!ioUxxaEeiouZ
```

##### 输出示例

```
total_vowels=11
a=2 e=3 i=2 o=2 u=2
longest_vowel_run=6
longest_vowel_run_start=8
```

按从 0 开始的下标，三段连续元音依次是 `Ae`、`ioU`、`aEeiou`。最后一段从下标 8 到 13，长度为 `13 - 8 + 1 = 6`。

------

**算法思路**

整个过程只扫描一遍字符串，时间复杂度为 `O(n)`，空间复杂度为 `O(1)`。

遍历每个字符时做三件事：

1. 判断是不是元音
2. 如果是元音：
   - 总数加一
   - 对应元音计数加一
   - 当前连续元音段长度加一。只有严格超过历史最长值时才更新长度和起点，这样并列时会保留更早的一段。
3. 如果不是元音，当前连续段长度清零。

两个实现都在读到元音时立即更新答案，所以即使最长段一直延续到末尾，也不需要再结算一次。若没有元音，长度为 0，起点为 −1。

##### 实现 1　用 `array` 保存五种计数

```cpp
#include <array>
#include <cctype>
#include <iostream>
#include <string>
#include <string_view>

class Solution {
public:
	struct Result {
		int total_vowels = 0;
		std::array<int, 5> vowel_counts {0, 0, 0, 0, 0};
		int longest_vowel_run = 0;
		int longest_vowel_run_start = -1;
	};

	Result analyze_vowels(std::string_view s)
	{
		Result result;
		int current_run_length = 0;
		int current_run_start = 0;

		for (int i = 0; i < static_cast<int>(s.size()); ++i) {
			const int vowel_index = get_vowel_index(s[i]);

			if (vowel_index != -1) {
				++result.total_vowels;
				++result.vowel_counts[vowel_index];

				if (current_run_length == 0) {
					current_run_start = i;
				}

				++current_run_length;

				if (current_run_length > result.longest_vowel_run) {
					result.longest_vowel_run = current_run_length;
					result.longest_vowel_run_start = current_run_start;
				}
			} else {
				current_run_length = 0;
			}
		}

		return result;
	}

private:
	int get_vowel_index(char ch)
	{
		ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));

		static constexpr std::string_view vowels = "aeiou";
		const std::size_t pos = vowels.find(ch);

		if (pos == std::string_view::npos) {
			return -1;
		}

		return static_cast<int>(pos);
	}
};

void print_result(const Solution::Result& result)
{
	std::cout << "total_vowels=" << result.total_vowels << '\n';
	std::cout << "a=" << result.vowel_counts[0]
			  << " e=" << result.vowel_counts[1]
			  << " i=" << result.vowel_counts[2]
			  << " o=" << result.vowel_counts[3]
			  << " u=" << result.vowel_counts[4] << '\n';
	std::cout << "longest_vowel_run=" << result.longest_vowel_run << '\n';
	std::cout << "longest_vowel_run_start="
			  << result.longest_vowel_run_start << '\n';
}

int main()
{
	std::string s;
	std::getline(std::cin, s);

	Solution solution;
	const Solution::Result result = solution.analyze_vowels(s);

	print_result(result);
	return 0;
}
```



##### 实现 2　用 `unordered_map` 按元音字符计数

```cpp
#include <cctype>
#include <iostream>
#include <string>
#include <unordered_map>

struct Result {
	int total_vowels = 0;
	std::unordered_map<char, int> vowel_counts;
	int longest_vowel_run = 0;
	int longest_vowel_run_start = -1;
};

class Solution {
public:
	Result analyze_vowels(const std::string& s)
	{
		Result result;
		result.vowel_counts['a'] = 0;
		result.vowel_counts['e'] = 0;
		result.vowel_counts['i'] = 0;
		result.vowel_counts['o'] = 0;
		result.vowel_counts['u'] = 0;

		int current_run_length = 0;
		int current_run_start = 0;

		for (int i = 0; i < static_cast<int>(s.size()); ++i) {
			char ch = to_lower_char(s[i]);

			if (is_vowel(ch)) {
				++result.total_vowels;
				++result.vowel_counts[ch];

				if (current_run_length == 0) {
					current_run_start = i;
				}

				++current_run_length;

				if (current_run_length > result.longest_vowel_run) {
					result.longest_vowel_run = current_run_length;
					result.longest_vowel_run_start = current_run_start;
				}
			} else {
				current_run_length = 0;
			}
		}

		return result;
	}

private:
	char to_lower_char(char ch)
	{
		return static_cast<char>(
			std::tolower(static_cast<unsigned char>(ch)));
	}

	bool is_vowel(char ch)
	{
		return ch == 'a' || ch == 'e' || ch == 'i' ||
			   ch == 'o' || ch == 'u';
	}
};

void print_result(const Result& result)
{
	std::cout << "total_vowels=" << result.total_vowels << '\n';
	std::cout << "a=" << result.vowel_counts.at('a')
			  << " e=" << result.vowel_counts.at('e')
			  << " i=" << result.vowel_counts.at('i')
			  << " o=" << result.vowel_counts.at('o')
			  << " u=" << result.vowel_counts.at('u') << '\n';
	std::cout << "longest_vowel_run=" << result.longest_vowel_run << '\n';
	std::cout << "longest_vowel_run_start="
			  << result.longest_vowel_run_start << '\n';
}

int main()
{
	std::string s;
	std::getline(std::cin, s);

	Solution solution{};
	const Result result = solution.analyze_vowels(s);

	print_result(result);
	return 0;
}
```



------

### 1.3.2 `at()`

```cpp
s.at(i)
```

#### 作用

返回指定位置 `i` 处的字符的引用。执行边界检查，如果访问无效，则抛出类型为 [std::out_of_range](https://cppreference.cn/w/cpp/error/out_of_range) 的异常。

#### 场景

- 调试阶段
- 你特别担心越界时
- 非竞赛环境更常见

#### 示例

```cpp
string s = "abc";
cout << s.at(1) << '\n';	// b
```

#### 与 `[]` 的区别

- `[]`：快，常用于考试
- `at()`：安全，但略重

#### 考试建议

算法考试里默认还是用 `[]`，因为：

- 简洁
- 更常见
- 绝大多数题中你本就要自己控制边界

------

### 1.3.3 `front()`

```cpp
s.front()
```

#### 作用

返回字符串中第一个字符的引用。如果 [empty()](https://cppreference.cn/w/cpp/string/basic_string/empty) 为 true，则行为未定义。

#### 示例

```cpp
string s = "hello";
cout << s.front() << '\n';	// h
```

#### 场景

- 判断首字符
- 双端处理
- 贪心构造

#### 易错点

空字符串不能调用 `front()`。

------

### 1.3.4 `back()`

```cpp
s.back()
```

#### 作用

返回字符串中最后一个字符的引用。如果 [empty()](https://cppreference.cn/w/cpp/string/basic_string/empty) 为 true，则行为未定义。

#### 示例

```cpp
string s = "hello";
cout << s.back() << '\n';	// o
```

#### 场景

- 判断尾字符
- 模拟栈式字符串处理
- 判断末尾是否匹配某条件

#### 易错点

空字符串不能调用 `back()`。

------

### 1.3.5 `c_str()`

```cpp
s.c_str()
```

#### 作用

返回一个 `const char *`，供 C 风格接口使用。

#### 场景

- 调用 C 库函数
- 和 `printf` / `strcmp` 等旧接口配合
- 某些平台题目环境需要字符指针

#### 示例

```cpp
string s = "hello";
const char *p = s.c_str();
cout << p << '\n';
```

#### 考试定位

算法考试里不是高频核心，但你必须认识。

------

### 1.3.6 `data()`

和 `c_str()` 类似，返回底层字符数据指针。

在考试场景里，通常不用它来解题。
只需要知道：它和底层连续存储有关。

------

## 1.4 大小与状态类 API

------

### 1.4.1 `size()`

```cpp
s.size()
```

#### 作用

返回当前字符串长度。

#### 时间复杂度

```
O(1)
```

#### 示例

```cpp
string s = "abcdef";
cout << s.size() << '\n';	// 6
```

#### 使用场景

- 遍历边界
- 双指针终止条件
- 判断空串
- 子串合法性判断

#### 算法题高频写法

```cpp
for (int i = 0; i < (int)s.size(); ++i) {
	// ...
}
```

#### 易错点 1：`size()` 返回无符号类型

`size()` 返回的是 `size_t`，不是 `int`。

这会导致一些比较出现问题。例如：

```cpp
if (s.size() - 1 >= 0) {
	// 看似合理，实际有风险
}
```

因为无符号数减法可能下溢。

#### 考试建议

在需要整数下标时，常写成：

```cpp
int n = (int)s.size();
```

这样更稳。

------

### 1.4.2 `length()`

对于 `string` 而言：

```cpp
s.length() == s.size()
```

#### 考试建议

统一用 `size()`，因为它和其他容器风格一致。

------

### 1.4.3 `empty()`

```cpp
s.empty()
```

#### 作用

判断字符串是否为空。

#### 示例

```cpp
string s;
if (s.empty())
	cout << "empty\n";
```

#### 为什么比 `s.size() == 0` 更推荐

因为语义更直接。

#### 算法题场景

- 栈式消除题中，先判断是否为空再看 `back()`
- 回溯路径判断
- 构造结果前判断

------

### 1.4.4 `clear()`

```cpp
s.clear()
```

#### 作用

清空字符串内容。

#### 示例

```cpp
string s = "hello";
s.clear();
cout << s.size() << '\n';	// 0
```

#### 场景

- 多组测试数据重置
- 回溯清理
- 临时结果重置

------

## 1.5 修改类 API

这一节进入真正高频区。
字符串题很多都不是“只读”，而是：

- 拼接
- 删除
- 插入
- 替换
- 调整长度

先看追加、插入和删除操作，再看替换、交换和调整长度。

------

### 1.5.1 `push_back()`

```cpp
s.push_back(ch);
```

#### 作用

在字符串尾部追加一个字符。

#### 时间复杂度

均摊 `O(1)`

#### 示例

```cpp
string s = "abc";
s.push_back('d');
cout << s << '\n';	// abcd
```

#### 适用场景

- 动态构造答案串
- DFS / 回溯维护路径
- 模拟读入
- 栈式逻辑中的“压入字符”

#### 算法题示例：只保留英文字母

扫描原串，只把 `'A'` 到 `'Z'`、`'a'` 到 `'z'` 的字符追加到答案。用 `a1!b2c3` 测试，若只排除数字，标点 `!` 也会被保留。

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "a1!b2c3";
	string ans;

	for (char ch : s) {
		if (('A' <= ch && ch <= 'Z') || ('a' <= ch && ch <= 'z'))
			ans.push_back(ch);
	}

	cout << ans << '\n';	// abc
	return 0;
}
```

#### 易错点

`push_back()` 追加的是**单个字符**，不是字符串。

错误写法：

```cpp
s.push_back("abc");	// 错误
```

------

### 1.5.2 `pop_back()`

```cpp
s.pop_back();
```

#### 作用

移除字符串的最后一个字符。

等价于 erase(end() - 1)。如果字符串为空，则行为未定义。

#### 示例

```cpp
string s = "abcd";
s.pop_back();
cout << s << '\n';	// abc
```

#### 场景

- 回溯撤销操作
- 栈式字符串消除
- 去掉多余尾字符

#### 算法题示例：模拟路径撤销

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string path = "abc";
	path.pop_back();
	cout << path << '\n';	// ab
	return 0;
}
```

#### 易错点

空串不能调用 `pop_back()`。

所以像下面这种写法必须先判断：

```cpp
if (!s.empty())
	s.pop_back();
```

------

### 1.5.3 `append()`

```cpp
s.append(t);
```

#### 作用

在尾部追加字符串。

#### 示例

```cpp
string s = "hello";
s.append(" world");
cout << s << '\n';	// hello world
```

#### 适用场景

- 拼接单词
- 构造最终答案
- 大段字符串追加

#### 和 `+=` 的关系

功能上很多时候相似，但：

- 追加单个字符：常用 `+=` 或 `push_back`
- 追加字符串：`+=` 和 `append` 都常见

------

### 1.5.4 `+=`

#### 作用

追加字符或字符串。

#### 示例 1：追加字符

```cpp
string s = "ab";
s += 'c';
cout << s << '\n';	// abc
```

#### 示例 2：追加字符串

```cpp
string s = "ab";
s += "def";
cout << s << '\n';	// abdef
```

#### 考试建议

构造答案时，`+=` 是最高频写法之一。

------

### 1.5.5 `insert()`

```cpp
s.insert(pos, str);
s.insert(pos, count, ch);
```

#### 作用

在指定位置插入字符串或若干字符。

------

#### 形式 1：插入字符串

```cpp
string s = "abef";
s.insert(2, "cd");
cout << s << '\n';	// abcdef
```

这里表示在下标 `2` 前插入 `"cd"`。

------

#### 形式 2：插入多个相同字符

```cpp
string s = "abef";
s.insert(2, 3, 'x');
cout << s << '\n';	// abxxxef
```

------

#### 使用场景

- 构造格式化字符串
- 模拟编辑器操作
- 中间插入分隔符
- 某些贪心构造题

#### 易错点 1：是“在 pos 之前插入”

不是“覆盖 pos 的位置”。

#### 易错点 2：频繁中间插入代价高

如果你在循环中不断对中间位置做 `insert()`，复杂度可能很差。
算法考试里要警惕它退化为 `O(n^2)`。

------

### 1.5.6 `erase()`

这是字符串题里必须真正掌握的一个接口。

常见形式：

```cpp
s.erase(pos, len);
s.erase(iterator_pos);
s.erase(first, last);  // 删除迭代器区间 [first, last)
```

------

#### 形式 1：按位置删除一段

```cpp
string s = "abcdef";
s.erase(2, 3);
cout << s << '\n';	// abf
```

表示从下标 `2` 开始，删掉 `3` 个字符，即删除 `"cde"`。

------

#### 形式 2：删除一个字符

```cpp
string s = "abc";
s.erase(1, 1);
cout << s << '\n';	// ac
```

------

#### 算法题示例：删除字符串中的所有 `'x'`

##### 写法一：重新构造，最稳

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "axbxxcdx";
	string ans;

	for (char ch : s) {
		if (ch != 'x')
			ans.push_back(ch);
	}

	cout << ans << '\n';	// abcd
	return 0;
}
```

##### 写法二：原地 `erase`，但更容易错

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "axbxxcdx";

	for (int i = 0; i < (int)s.size(); ) {
		if (s[i] == 'x')
			s.erase(i, 1);
		else
			++i;
	}

	cout << s << '\n';	// abcd
	return 0;
}
```

##### 为什么这里不在删除后 `++i`

因为删除后，后面的字符会左移，新来到 `i` 位置的字符还没检查。

这正是字符串原地删除最容易错的地方。

##### 写法三　按值删除所有匹配字符

```cpp
#include <iostream>
#include <string>

int main() {
    std::string s = "axbxxcdx";
    auto removed = std::erase(s, 'x');
    std::cout << removed << ' ' << s << '\n';
}
```

C++20 的 `std::erase` 返回删除的数量，原串的大小随之改变。程序输出 `4 abcd`。若换成 `"abc"`，输出 `0 abc`。换成整型序列练习 [C43 原地删除指定值](../P07_vector/vector/C43_原地删除指定值/题目.md)，题目若要剩余个数，应读 `size()`。

##### 写法四　先用 `std::remove` 移动字符，再删除尾段

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "axbxxcdx";
	auto iter = std::remove(s.begin(), s.end(), 'x');
	s.erase(iter, s.end());
	cout << s << '\n';	// abcd
	return 0;
}
```

`std::remove` 把保留的 4 个字符按原顺序移到开头，返回新逻辑结尾 `s.begin() + 4`。此时 `s.size()` 仍是 8，只能把前 4 个字符当作答案。再用 `erase(iter, s.end())` 删除整个尾段，长度才变成 4。

如果写成 `s.erase(iter)`，只会删除一个字符。换成 `"abc"` 再试，`remove` 返回 `end()`，单点删除要求迭代器指向有效字符，不能传 `end()`。区间删除允许空区间 `[end(), end())`，原串保持不变。

------

### 1.5.7 修改类 API 的考试优先级

复习修改类接口时，可以按下面的顺序练习。

#### 第一梯队：必须熟

- `+=`
- `push_back()`
- `pop_back()`
- `erase()`

#### 第二梯队：要会用

- `append()`
- `insert()`

#### 第三梯队：后续再深入

- `replace()`
- `swap()`
- `resize()`

**继续之前先自查**　下面这些原因容易造成边界错误。

- 不清楚某个 API 到底返回什么
- 把长度参数错当成结束位置
- 忘了 `find()` 找不到时返回 `npos`
- 中途修改字符串后，下标和迭代器逻辑乱掉
- 以为某个库函数能直接解决题目，结果边界一变就失效

前六种修改操作练熟后，再比较 `replace()`、`swap()` 和 `resize()` 分别改变了哪一段内容。

------

### 1.5.8 `replace()`

```cpp
s.replace(pos, len, str);
```

#### 作用

先看起点。`pos > s.size()` 时，`s.replace(pos, len, str)` 抛出 `std::out_of_range`。起点有效时，要删除的字符数为 `std::min(len, s.size() - pos)`，这里 `pos` 和 `len` 都是 `string::size_type`。删除这些字符后，再在该处插入 `str`。若 `pos == s.size()`，删除数量为 0，相当于在末尾追加。

为什么要先做减法再调用 [`std::min`](https://cppreference.cn/w/cpp/algorithm/min)？设 `s = "abc"`，调用 `s.replace(1, string::npos, "X")`。从下标 1 到末尾只剩 2 个字符，结果为 `"aX"`。若先算 `pos + len`，无符号值 `1 + string::npos` 会回绕到 0，算出的右端就错了。

使用迭代器重载时，`s.replace(first, last, str)` 替换的是半开区间 `[first, last)`。

------

#### 基本示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "abcdef";
	s.replace(2, 3, "XYZ");

	cout << s << '\n';	// abXYZf
	return 0;
}
```

解释：

- 从下标 `2` 开始，即字符 `'c'`
- 删除长度 `3`，即删除 `"cde"`
- 插入 `"XYZ"`

最终得到 `"abXYZf"`

------

#### 参数语义

`replace(pos, len, str)` 中：

- `pos`：起始位置
- `len`：要删除的字符个数
- `str`：替换进去的新字符串

注意：第二个参数仍然是“长度”，不是结束下标。

------

#### 算法题场景

##### 场景一：模板替换

例如题目要求把字符串中的 `"dog"` 替换成 `"cat"`。

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "my dog is cute";
	size_t pos = s.find("dog");

	if (pos != string::npos)
		s.replace(pos, 3, "cat");

	cout << s << '\n';	// my cat is cute
	return 0;
}
```

这里 `3` 是 `"dog"` 的长度。

------

##### 场景二：模拟编辑器操作

有些题会给出若干条操作：

- 删除某段
- 用新字符串替换某段

这时 `replace()` 比先 `erase()` 再 `insert()` 更直接。

------

#### 容易踩坑的点

##### 坑一：把 `len` 当成结束位置

错误理解：

```cpp
s.replace(2, 5, "abc");
```

很多人以为是替换 `[2, 5]`。
如果起点有效，它从下标 2 开始，最多删掉 5 个字符。

------

##### 坑二：替换后长度变化

替换前后长度可能不同：

```cpp
string s = "abcdef";
s.replace(1, 2, "XYZW");
```

原来删掉 `"bc"`，长度 2；插入 `"XYZW"`，长度 4。
最终字符串长度会增加 2。

所以后面如果你还依赖旧下标，就必须重新审视边界。

------

##### 坑三：循环中边替换边扫描

如果在循环中不断 `replace()`，字符串长度和内容会不断变。
这种题不能机械写：

```cpp
for (int i = 0; i < s.size(); ++i) {
	// 中途 replace
}
```

因为：

- `size()` 在变
- 当前字符位置可能已不再对应原来的逻辑

------

#### 考试建议

在考试里，`replace()` 适合：

- 单次或少量替换
- 明确知道替换位置
- 题目本身就是“编辑字符串”

如果题目要求“替换所有子串”或“连续扫描替换”，通常更稳的写法是：

- 新开答案串 `ans`
- 边扫描边构造
- 这样更容易控制复杂度和边界

------

### 1.5.9 `swap()`

```cpp
s.swap(t);
```

#### 1.5.9.1 作用

交换两个字符串的内容。

------

#### 1.5.9.2 基本示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "hello";
	string t = "world";

	s.swap(t);

	cout << s << '\n';	// world
	cout << t << '\n';	// hello
	return 0;
}
```

------

#### 1.5.9.3 算法题场景

##### 场景一：快速接管新结果

有时你会先构造一个新字符串 `next`，确认没问题后再把它变成当前结果：

```cpp
string cur = "abc";
string next = "xyz";

cur.swap(next);
```

这在多轮模拟题里比较常见。

------

##### 场景二：减少中间拷贝的思维方式

虽然考试里未必需要你刻意优化到这个程度，但你要理解：

- `swap()` 的语义是交换所有权
- 它常用于“把新状态交接给旧变量”

例如：

```cpp
string old_state = "aaaa";
string new_state = "bbbb";

old_state.swap(new_state);
```

之后：

- `old_state` 变成 `"bbbb"`
- `new_state` 变成 `"aaaa"`

------

#### 1.5.9.4 容易踩坑的点

##### 坑一：以为 `swap()` 会只交换部分内容

不是。
它交换的是整个字符串对象内容。

------

##### 坑二：交换后变量含义变了

很多人写完：

```cpp
cur.swap(next);
```

后面还把 `next` 当成“新状态”，这就错了。
交换后，`next` 已经变成原来的 `cur`。

------

#### 1.5.9.5 考试建议

`swap()` 不是字符串题最核心的接口，但你要会用。
尤其在这些场景里很好用：

- 双缓冲更新
- 模拟多轮变换
- 结果串替换旧串

------

### 1.5.10 `resize()`

```cpp
s.resize(n);
s.resize(n, ch);
```

#### 1.5.10.1 作用

把字符串长度调整为 `n`。

分两种情况：

- 若 `n` 小于当前长度：截断后面的字符
- 若 `n` 大于当前长度：扩展字符串，新增部分用默认字符 `'\0'` 或指定字符 `ch` 填充

考试里最常见的是第二种：直接造一个固定长度的字符串。

------

#### 1.5.10.2 基本示例一：缩短

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "abcdef";
	s.resize(3);

	cout << s << '\n';	// abc
	return 0;
}
```

------

#### 1.5.10.3 基本示例二：变长并指定填充值

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "abc";
	s.resize(6, 'x');

	cout << s << '\n';	// abcxxx
	return 0;
}
```

------

#### 1.5.10.4 算法题场景

##### 场景一：预留答案长度

题目要求构造长度为 `n` 的答案串：

```cpp
int n = 8;
string ans;
ans.resize(n, '0');
```

然后按位置填：

```cpp
ans[0] = '1';
ans[7] = '9';
```

------

##### 场景二：截断多余尾部

有些模拟题最终只要前 `k` 个字符：

```cpp
if ((int)s.size() > k)
	s.resize(k);
```

------

#### 1.5.10.5 容易踩坑的点

##### 坑一：扩容后新增字符不一定是你想要的可见字符

```cpp
string s = "abc";
s.resize(6);
```

虽然长度变成 6，但新增部分不是 `'0'`、不是空格，也不是你眼里可见的默认字符。
考试里通常别这样写，最好明确指定填充值：

```cpp
s.resize(6, '0');
```

------

##### 坑二：`resize()` 改的是长度，不是容量

很多人会把 `resize()` 和 `reserve()` 混。
你现在只需要记住：

- `resize(n)`：真的改变字符串长度
- `reserve(n)`：是容量相关，不是考试重点

------

#### 1.5.10.6 考试建议

构造固定长度结果串时，`resize()` 很实用。
但如果你只是想不断追加字符，通常还是：

- `push_back()`
- `+=`

更直观。

------

## 1.6 截取与搜索类 API

> **动手试试**　找到最短覆盖后，怎样把从 1 开始的区间换成 substr 的两个参数？
>
> [C05 最小覆盖子串](C05_最小覆盖子串/题目.md)　[题解](C05_最小覆盖子串/题解.md) · [C++](C05_最小覆盖子串/C05.cpp) · [图解](assets/C05.svg)

同一个串 `std::string s = "data.csv.bak";`，三种需求对应三种不同的返回值。

| 要判断什么 | C++20 调用 | 结果 |
|---|---|---|
| 文件名以 data 开头吗 | `s.starts_with("data")` | 真 |
| 扩展名是 .csv 吗 | `s.ends_with(".csv")` | 假，末尾是 .bak |
| .csv 在哪里第一次出现 | `s.find(".csv")` | 下标 4，取出这一段用 `s.substr(4, 4)` |

`starts_with` 和 `ends_with` 直接给出真假。要找中间出现的片段或记录位置时，用 `find` 并检查 `npos`。回到 [string 起步程序](README.md#接口起步) 试试只在中间出现的旋转串。

------

### 1.6.1 `substr()`

```cpp
s.substr(pos, len)
```

#### 1.6.1.1 作用

从字符串 `s` 中，从下标 `pos` 开始，截取长度为 `len` 的子串，返回一个新的 `string`。

------

#### 1.6.1.2 基本示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "algorithm";
	cout << s.substr(2, 4) << '\n';	// gori
	return 0;
}
```

解释：

- 从下标 2 开始，即 `'g'`
- 取 4 个字符
- 得到 `"gori"`

------

#### 1.6.1.3 只写一个参数的情况

```cpp
s.substr(pos)
```

表示从 `pos` 一直截取到末尾。

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "algorithm";
	cout << s.substr(5) << '\n';	// ithm
	return 0;
}
```

------

#### 1.6.1.4 算法题场景

##### 场景一：取前缀 / 后缀

要恰好取 `k` 个字符，先保证 `0 <= k <= s.size()`。下面假定输入变量 `k` 是 `int`。先排除负数，再转成字符串的长度类型。

```cpp
if (k >= 0 && static_cast<string::size_type>(k) <= s.size()) {
	auto len = static_cast<string::size_type>(k);
	string prefix = s.substr(0, len);
	string suffix = s.substr(s.size() - len);
}
```

对 `"abc"`，`k = 0` 得到两个空串，`k = 3` 得到两个完整串。若 `k = 4`，直接截前缀会静默截短，计算后缀起点 `s.size() - 4` 又会发生无符号回绕，随后 `substr` 抛出 `std::out_of_range`。若题目允许“最多取 `k` 个”，先排除负数，再把长度限制到 `s.size()`。

------

##### 场景二：判断某一段是否满足条件

例如判断从 `i` 开始的长度为 `m` 的子串是否等于模式串：

```cpp
if (s.substr(i, m) == pattern) {
	// 命中
}
```

这种写法逻辑非常直观，但复杂度要小心。

------

#### 1.6.1.5 容易踩坑的点

##### 坑一：第二个参数是长度，不是结束位置

这是最常见错误。

错误理解：

```cpp
s.substr(2, 5);
```

很多人以为取 `[2, 5]`。
实际上是从 `2` 开始取 5 个字符。

------

##### 坑二：在循环里大量 `substr()` 可能很慢

例如：

```cpp
for (int i = 0; i + m <= n; ++i) {
	if (s.substr(i, m) == pattern)
		...
}
```

每次 `substr()` 都会构造新字符串。
在数据量大时，这可能导致复杂度上升。

考试里要会判断：

- 小数据、逻辑优先：可以这样写
- 大数据、高性能：改用双指针、直接比较、哈希、KMP 等方法

------

#### 1.6.1.6 小例题：判断是否为前缀

```cpp
#include <iostream>
#include <string>
using namespace std;

bool is_prefix(const string &text, const string &pattern)
{
	if (pattern.size() > text.size())
		return false;

	return text.substr(0, pattern.size()) == pattern;
}

int main()
{
	cout << is_prefix("abcdef", "abc") << '\n';	// 1
	cout << is_prefix("abcdef", "abd") << '\n';	// 0
	return 0;
}
```

------

### 1.6.2 `find()`

```cpp
s.find(target)
```

原型：

```cpp
size_type find(const std::string& str, size_type pos = 0) const noexcept;
size_type find(const char* s, size_type pos = 0) const;
size_type find(const char* s, size_type pos, size_type count) const;
size_type find(char ch, size_type pos = 0) const noexcept;
```



#### 1.6.2.1 作用

在字符串中查找目标字符或目标子串第一次出现的位置。
若找不到，返回 `string::npos`。

------

#### 1.6.2.2 查找字符

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "banana";
	cout << s.find('a') << '\n';	// 1
	return 0;
}
```

------

#### 1.6.2.3 查找子串

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "banana";
	cout << s.find("ana") << '\n';	// 1
	return 0;
}
```

------

#### 1.6.2.4 找不到时返回什么

```cpp
if (s.find("xyz") == string::npos) {
	// 没找到
}
```

`npos` 是必须记住的标记值。

------

#### 1.6.2.5 从指定位置开始找

```cpp
s.find(target, start_pos)
```

表示从 `start_pos` 开始向后找。

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "banana";
	cout << s.find("ana", 2) << '\n';	// 3
	return 0;
}
```

------

#### 1.6.2.6 算法题场景

##### 场景一：判断是否存在

```cpp
if (s.find("abc") != string::npos) {
	// 存在
}
```

------

##### 场景二：枚举多次出现位置

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "ababa";
	string pattern = "aba";

	size_t pos = s.find(pattern);
	while (pos != string::npos) {
		cout << pos << '\n';
		pos = s.find(pattern, pos + 1);
	}

	return 0;
}
```

输出：

```cpp
0
2
```

每次从上次命中位置的下一位继续，故能找到重叠匹配。这里和第 2 章 2.7.4 都约定空模式在每个字符间隙匹配，包含首尾。若 `s = "a"`、`pattern = ""`，输出位置 0 和 1。再从 2 开始查找，起点已超过长度，`find` 返回 `string::npos`，循环结束。

------

#### 1.6.2.7 容易踩坑的点

##### 坑一：查找失败时用 `string::npos` 判断

`find` 的返回类型是无符号的 `string::size_type`。保存位置时用 `auto` 或 `string::size_type`，直接与 `string::npos` 比较，避免把大下标存入 `int` 或混用有符号和无符号数。

```cpp
s.find(target) == string::npos
```

------

##### 坑二：`find()` 找的是第一次出现

如果题目要找最后一次，就不能直接用它，除非你自己循环找。

------

##### 坑三：不能把 `find()` 当万能字符串匹配算法

`find()` 在很多题里很好用，但以下情况要谨慎：

- 需要高性能的大规模多次匹配
- 需要自己控制匹配过程
- 题目本质是模式匹配专题

这类题后面会进入 KMP 等专题。

------

#### 1.6.2.8 小例题：判断口令是否包含连续片段

这里只在原串内查找，不能从末尾绕回开头。例如口令 `"abc"` 中找不到 `"ca"`。

```cpp
#include <iostream>
#include <string>
using namespace std;

bool contains_keyword(const string &s, const string &keyword)
{
	return s.find(keyword) != string::npos;
}

int main()
{
	cout << contains_keyword("abxyzc", "xyz") << '\n';	// 1
	cout << contains_keyword("abxyzc", "xya") << '\n';	// 0
	return 0;
}
```

------

### 1.6.3 `rfind()`

```cpp
s.rfind(target)
```

#### 1.6.3.1 作用

从右向左找，但返回的仍然是“匹配起始位置的下标”。

它本质上用于找“最后一次出现的位置”。

------

#### 1.6.3.2 基本示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "banana";
	cout << s.rfind("ana") << '\n';	// 3
	return 0;
}
```

这里最后一次 `"ana"` 从下标 3 开始。

------

#### 1.6.3.3 算法题场景

##### 场景：取最后一个分隔符之后的内容

例如文件路径、URL、命令参数等题：

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string path = "dir/subdir/file.txt";
	size_t pos = path.rfind('/');

	if (pos != string::npos)
		cout << path.substr(pos + 1) << '\n';	// file.txt

	return 0;
}
```

------

#### 1.6.3.4 容易踩坑的点

- 返回的仍然是正向下标
- 找不到也返回 `string::npos`
- “从右往左找”不等于“返回倒数位置编号”

------

### 1.6.4 `find_first_of()`

```cpp
s.find_first_of(chars)
```

#### 1.6.4.1 作用

查找字符串中第一个属于给定字符集合的字符位置。

例如：

```cpp
string s = "hello123";
s.find_first_of("0123456789");
```

它会返回第一个数字出现的位置。

------

#### 1.6.4.2 示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "abc#def";
	size_t pos = s.find_first_of("#$%");

	cout << pos << '\n';	// 3
	return 0;
}
```

------

#### 1.6.4.3 算法题场景

- 找到第一个数字
- 找到第一个分隔符
- 找到第一个元音
- 在若干非法字符中找第一个命中位置

------

#### 1.6.4.4 小例题：找到第一个数字位置

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "abc45xyz";
	size_t pos = s.find_first_of("0123456789");

	if (pos != string::npos)
		cout << pos << '\n';	// 3
	else
		cout << -1 << '\n';

	return 0;
}
```

------

### 1.6.5 `find_first_not_of()`

```cpp
s.find_first_not_of(chars)
```

#### 1.6.5.1 作用

找到第一个“不属于给定字符集合”的位置。

------

#### 1.6.5.2 示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "   hello";
	size_t pos = s.find_first_not_of(' ');
	cout << pos << '\n';	// 3
	return 0;
}
```

更常见写法是传字符串：

```cpp
size_t pos = s.find_first_not_of(" ");
```

------

#### 1.6.5.3 算法题场景

##### 场景：去除前导空格

```cpp
#include <iostream>
#include <string>
using namespace std;

string trim_left(const string &s)
{
	size_t pos = s.find_first_not_of(" ");

	if (pos == string::npos)
		return "";

	return s.substr(pos);
}

int main()
{
	cout << "[" << trim_left("   hello") << "]\n";
	return 0;
}
```

------

#### 1.6.5.4 容易踩坑的点

若整串全部都是这些字符，则返回 `string::npos`。
例如：

```cpp
string s = "     ";
s.find_first_not_of(" ");
```

结果是 `npos`，这时不能直接拿来做 `substr(pos)`。

------

### 1.6.6 `compare()`

```cpp
s.compare(t)
```

#### 1.6.6.1 作用

按照字典序比较两个字符串。

返回值规则：

- 小于 0：`s < t`
- 等于 0：`s == t`
- 大于 0：`s > t`

------

#### 1.6.6.2 基本示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string a = "apple";
	string b = "banana";

	cout << a.compare(b) << '\n';	// 负数
	cout << b.compare(a) << '\n';	// 正数
	cout << a.compare("apple") << '\n';	// 0
	return 0;
}
```

------

#### 1.6.6.3 和普通比较运算符的关系

实际上大部分算法题中，你更常写：

```cpp
if (a < b) ...
if (a == b) ...
if (a > b) ...
```

因为更直观。

`compare()` 更多是：

- 你需要明确拿到三态结果
- 代码逻辑中想表达“字典序比较结果”

------

#### 1.6.6.4 算法题场景

##### 场景：挑选字典序更小的答案

```cpp
if (candidate < ans)
	ans = candidate;
```

虽然这里一般不会显式写 `compare()`，但你要理解它背后的比较机制。

------

## 1.7 迭代器与遍历方式

字符串题虽然多数直接用下标，但你仍然要知道几种遍历方式的适用边界。

------

### 1.7.1 下标遍历

```cpp
for (int i = 0; i < (int)s.size(); ++i) {
	cout << s[i] << ' ';
}
```

#### 1.7.1.1 适用场景

这是考试里最常见、最稳的方式，尤其适合：

- 需要当前位置下标
- 需要访问前后字符
- 双指针
- 滑动窗口
- 动态规划状态转移

------

#### 1.7.1.2 示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "abcde";

	for (int i = 0; i < (int)s.size(); ++i)
		cout << i << ": " << s[i] << '\n';

	return 0;
}
```

------

#### 1.7.1.3 考试建议

字符串算法题默认首选下标遍历，因为：

- 逻辑清楚
- 好控制边界
- 容易和数组思维统一

------

### 1.7.2 范围 `for`

```cpp
for (char ch : s) {
	...
}
```

#### 1.7.2.1 适用场景

适合只关心字符值、不关心位置时。

例如：

- 统计某类字符个数
- 判断是否存在某种字符
- 构造过滤结果

------

#### 1.7.2.2 示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "banana";
	int cnt = 0;

	for (char ch : s) {
		if (ch == 'a')
			++cnt;
	}

	cout << cnt << '\n';
	return 0;
}
```

------

#### 1.7.2.3 容易踩坑的点

##### 坑一：默认是值拷贝

```cpp
for (char ch : s)
	ch = 'x';
```

这样不会修改原字符串。

若要修改，必须写引用：

```cpp
for (char &ch : s)
	ch = 'x';
```

------

### 1.7.3 迭代器遍历

```cpp
for (string::iterator it = s.begin(); it != s.end(); ++it) {
	cout << *it << ' ';
}
```

#### 1.7.3.1 适用场景

在算法考试里不如下标遍历常用，但这些时候有价值：

- 你在练习 STL 统一风格
- 需要和某些算法接口配合
- 你想表达“按容器遍历”的思路

------

#### 1.7.3.2 示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "hello";

	for (string::iterator it = s.begin(); it != s.end(); ++it)
		cout << *it << ' ';

	cout << '\n';
	return 0;
}
```

------

#### 1.7.3.3 容易踩坑的点

字符串修改后，某些旧迭代器可能失效。
尤其在这些操作后要小心：

- `insert()`
- `erase()`
- `replace()`
- 追加导致扩容

考试里若非必要，不建议一边用迭代器一边大规模修改字符串。

------

### 1.7.4 反向迭代器遍历

```cpp
for (string::reverse_iterator it = s.rbegin(); it != s.rend(); ++it) {
	cout << *it;
}
```

#### 1.7.4.1 作用

从后往前遍历字符串。

------

#### 1.7.4.2 示例

```cpp
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "abcde";

	for (string::reverse_iterator it = s.rbegin(); it != s.rend(); ++it)
		cout << *it;

	cout << '\n';	// edcba
	return 0;
}
```

------

#### 1.7.4.3 考试场景

- 倒序输出
- 从尾部扫描
- 某些后缀处理题

但多数情况下，直接写下标倒序更容易控制：

```cpp
for (int i = (int)s.size() - 1; i >= 0; --i) {
	...
}
```

------

## 1.8 与 `<algorithm>` 联动的高频操作

> **动手试试**　初始串是 baa，为什么先排序才能输出全部排列？
>
> [C16 含重复字符的全排列](../P10_algorithm/next_permutation/C16_含重复字符的全排列/题目.md)　[题解](../P10_algorithm/next_permutation/C16_含重复字符的全排列/题解.md) · [C++](../P10_algorithm/next_permutation/C16_含重复字符的全排列/C16.cpp) · [图解](../P10_algorithm/next_permutation/assets/C16.svg)

这一节开始把 `string` 当作“字符序列容器”看待。
既然它支持迭代器，那么很多 `<algorithm>` 里的算法都能直接用于 `string`。

------

### 1.8.1 `reverse()`

```cpp
reverse(s.begin(), s.end());
```

#### 1.8.1.1 作用

把整个字符串反转。

------

#### 1.8.1.2 示例

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "abcdef";
	reverse(s.begin(), s.end());

	cout << s << '\n';	// fedcba
	return 0;
}
```

------

#### 1.8.1.3 算法题场景

- 判断回文
- 反转单词
- 构造逆序串
- 模拟翻转操作

------

#### 1.8.1.4 小例题：判断是否为回文串

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

bool is_palindrome(const string &s)
{
	string t = s;
	reverse(t.begin(), t.end());
	return t == s;
}

int main()
{
	cout << is_palindrome("level") << '\n';	// 1
	cout << is_palindrome("hello") << '\n';	// 0
	return 0;
}
```

------

#### 1.8.1.5 容易踩坑的点

`reverse()` 会原地修改。
若你只是想比较原串和反串，记得先拷贝。

------

### 1.8.2 `sort()`

```cpp
sort(s.begin(), s.end());
```

#### 1.8.2.1 作用

按字符从小到大排序字符串。

------

#### 1.8.2.2 示例

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "dbca";
	sort(s.begin(), s.end());

	cout << s << '\n';	// abcd
	return 0;
}
```

------

#### 1.8.2.3 算法题场景

- 判断两个字符串是否为异位词
- 构造最小字典序形式
- 分组前做标准化表示
- 去重前整理字符顺序

------

#### 1.8.2.4 小例题：判断异位词

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

bool is_anagram(string a, string b)
{
	if (a.size() != b.size())
		return false;

	sort(a.begin(), a.end());
	sort(b.begin(), b.end());

	return a == b;
}

int main()
{
	cout << is_anagram("listen", "silent") << '\n';	// 1
	cout << is_anagram("hello", "world") << '\n';	// 0
	return 0;
}
```

------

#### 1.8.2.5 容易踩坑的点

排序会打乱原字符顺序。
若题目需要保留原位置关系，就不能直接对原串排序。

------

### 1.8.3 `unique()`

```cpp
unique(s.begin(), s.end());
```

#### 1.8.3.1 作用

把相邻重复元素压缩到前面，返回“新逻辑结尾”的迭代器。

它**不会自动缩短字符串长度**。

------

#### 1.8.3.2 示例

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "aaabbbcc";
	auto new_end = unique(s.begin(), s.end());
	s.erase(new_end, s.end());

	cout << s << '\n';	// abc
	return 0;
}
```

------

#### 1.8.3.3 算法题场景

- 删除连续重复字符
- 先排序再去重
- 压缩相邻重复段

------

#### 1.8.3.4 容易踩坑的点

##### 坑一：`unique()` 只去除相邻重复

例如：

```cpp
string s = "abca";
```

直接 `unique()` 后，结果仍然不是去重后的 `"abc"`，因为最后的 `'a'` 不和前一个字符相邻。

若题目要“全局去重”，常见做法有三种。若还要保留首次出现的顺序，可边扫描边查集合或频次数组，只输出首次遇到的字符。

- 先 `sort()` 再 `unique()`
- 用 `set` / `unordered_set`
- 用布尔数组 / 频次数组

------

##### 坑二：忘了 `erase()`

`unique()` 后若不 `erase()`，字符串物理长度不变。

------

### 1.8.4 `count()`

```cpp
count(s.begin(), s.end(), ch)
```

#### 1.8.4.1 作用

统计某个字符出现次数。

------

#### 1.8.4.2 示例

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "banana";
	cout << count(s.begin(), s.end(), 'a') << '\n';	// 3
	return 0;
}
```

------

#### 1.8.4.3 算法题场景

- 统计某个字符频次
- 快速判断条件
- 简单字符串计数题

------

#### 1.8.4.4 局限

它只能统计单个具体值。
若题目需要：

- 统计所有字符频次
- 动态维护窗口频次
- 统计多类字符

那更适合：

- `vector<int>(26)`
- `unordered_map<char, int>`

------

### 1.8.5 `binary_search()`

```cpp
binary_search(s.begin(), s.end(), ch)
```

#### 1.8.5.1 作用

在**有序序列**中二分查找某个字符是否存在。

------

#### 1.8.5.2 示例

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "cadbe";
	sort(s.begin(), s.end());

	cout << binary_search(s.begin(), s.end(), 'c') << '\n';	// 1
	cout << binary_search(s.begin(), s.end(), 'x') << '\n';	// 0
	return 0;
}
```

------

#### 1.8.5.3 算法题场景

这个在字符串题里不如数组题常见，但有时会用于：

- 已排序字符集合中查找
- 快速判断某字符是否属于某标准化集合

------

#### 1.8.5.4 容易踩坑的点

必须保证区间已有序。
否则结果不可靠。

------

### 1.8.6 `lower_bound()` / `upper_bound()`

```cpp
lower_bound(s.begin(), s.end(), ch)
upper_bound(s.begin(), s.end(), ch)
```

#### 1.8.6.1 作用

在有序字符串中二分定位：

- `lower_bound`：第一个大于等于 `ch` 的位置
- `upper_bound`：第一个大于 `ch` 的位置

------

#### 1.8.6.2 示例

```cpp
#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main()
{
	string s = "aaabccdd";
	auto it1 = lower_bound(s.begin(), s.end(), 'c');
	auto it2 = upper_bound(s.begin(), s.end(), 'c');

	cout << (it1 - s.begin()) << '\n';	// 4
	cout << (it2 - s.begin()) << '\n';	// 6
	return 0;
}
```

两个 `c` 的下标是 4 和 5。`upper_bound` 停在第一个大于 `c` 的字符 `d` 上，下标为 6。命中范围是左闭右开的 `[4, 6)`，因此 `it2 - it1` 恰好等于 2。

------

#### 1.8.6.3 算法题场景

字符串题里它更多是“字符有序序列上的二分定位工具”，不是绝对高频，但你要知道它的语义。

------

## 1.9 字符处理函数与字符串题的关系

> **动手试试**　读入 A--a，怎样只在两个词之间留一个空格？
>
> [A01 字符清洗与分词](../P02_cctype/A01_字符清洗与分词/题目.md)　[题解](../P02_cctype/A01_字符清洗与分词/题解.md) · [C++](../P02_cctype/A01_字符清洗与分词/A01.cpp) · [图解](../P02_cctype/assets/A01.svg)

这一节不是 `string` 成员函数，但在字符串题里极其高频。
很多题目都会涉及：

- 判断是不是数字
- 判断是不是字母
- 忽略大小写
- 统一转小写再比较

这些都离不开 `<cctype>` 里的字符分类与转换函数。

------

### 1.9.1 `isdigit`

```cpp
isdigit(ch)
```

#### 1.9.1.1 作用

判断字符是否为数字字符：

- `'0'` 到 `'9'`

------

#### 1.9.1.2 示例

```cpp
#include <cctype>
#include <iostream>
using namespace std;

int main()
{
	cout << isdigit('5') << '\n';	// 非0
	cout << isdigit('a') << '\n';	// 0
	return 0;
}
```

------

#### 1.9.1.3 算法题场景

- 提取数字
- 解析字符串中的整数
- 判断某位置是否合法

------

### 1.9.2 `isalpha`

```cpp
isalpha(ch)
```

#### 1.9.2.1 作用

判断是否为字母字符。

------

#### 1.9.2.2 场景

- 只保留英文字母
- 跳过标点
- 回文题中过滤非字母数字字符

------

### 1.9.3 `isalnum`

```cpp
isalnum(ch)
```

#### 1.9.3.1 作用

判断是否为字母或数字。

这在字符串题里很常用，因为很多题会说：

- 忽略所有非字母数字字符
- 只保留有效字符

------

#### 1.9.3.2 小例题：规范化字符串

```cpp
#include <cctype>
#include <iostream>
#include <string>
using namespace std;

string normalize(const string &s)
{
	string ans;

	for (char ch : s) {
		if (isalnum((unsigned char)ch))
			ans += (char)tolower((unsigned char)ch);
	}

	return ans;
}

int main()
{
	cout << normalize("A man, a plan!") << '\n';	// amanaplan
	return 0;
}
```

------

### 1.9.4 `tolower`

```cpp
tolower(ch)
```

#### 1.9.4.1 作用

把大写字母转为小写。

------

#### 1.9.4.2 示例

```cpp
#include <cctype>
#include <iostream>
using namespace std;

int main()
{
	cout << (char)tolower('A') << '\n';	// a
	return 0;
}
```

------

#### 1.9.4.3 算法题场景

- 忽略大小写比较
- 统一转换后统计
- 规范化输入

------

### 1.9.5 `toupper`

```cpp
toupper(ch)
```

#### 1.9.5.1 作用

把小写字母转为大写。

------

#### 1.9.5.2 示例

```cpp
#include <cctype>
#include <iostream>
using namespace std;

int main()
{
	cout << (char)toupper('b') << '\n';	// B
	return 0;
}
```

------

### 1.9.6 使用这些函数时的类型坑

这节很重要。
考试里大多数样例可能看不出来问题，但隐藏数据或不同平台上可能出错。

------

#### 1.9.6.1 坑：直接把 `char` 传给字符分类函数

更稳的写法是：

```cpp
isalnum((unsigned char)ch)
tolower((unsigned char)ch)
```

原因是：某些平台上 `char` 可能是有符号类型。
当字符值超出普通 ASCII 范围时，直接传入可能产生未定义行为或错误判断。

虽然普通算法考试多数是纯英文字母数字数据，但你现在就应该养成稳妥写法习惯。

------

#### 1.9.6.2 小例题：忽略大小写和符号判断回文

```cpp
#include <cctype>
#include <iostream>
#include <string>
using namespace std;

bool is_valid_palindrome(const string &s)
{
	int left = 0;
	int right = (int)s.size() - 1;

	while (left < right) {
		while (left < right &&
		       !isalnum((unsigned char)s[left]))
			++left;

		while (left < right &&
		       !isalnum((unsigned char)s[right]))
			--right;

		if (tolower((unsigned char)s[left]) !=
		    tolower((unsigned char)s[right]))
			return false;

		++left;
		--right;
	}

	return true;
}

int main()
{
	cout << is_valid_palindrome("A man, a plan, a canal: Panama")
	     << '\n';	// 1
	return 0;
}
```

这道题非常典型，因为它把：

- `string`
- 双指针
- `isalnum`
- `tolower`

结合到了一起。

这就是后面你要求的“API 不只讲语法，还要和算法题关联”的真正落点。

------

## 1.10 本章速记表

这一节把整章最关键内容压缩成复习版。

------

### 1.10.1 高频 API 速查表

| 类别 | API                        | 作用                     | 备注                  |
| ---- | -------------------------- | ------------------------ | --------------------- |
| 访问 | `s[i]`                     | 访问第 `i` 个字符        | 不检查越界            |
| 访问 | `front()` / `back()`       | 首尾字符                 | 空串不能用            |
| 状态 | `size()`                   | 当前长度                 | 高频                  |
| 状态 | `empty()`                  | 是否为空                 | 比 `size()==0` 更直观 |
| 修改 | `push_back(ch)`            | 尾部加一个字符           | 高频                  |
| 修改 | `pop_back()`               | 删除尾字符               | 空串不能用            |
| 修改 | `+=`                       | 追加字符或字符串         | 高频                  |
| 修改 | `erase(pos, len)`          | 删除一段                 | 第二个参数是长度      |
| 修改 | `insert(pos, str)`         | 插入字符串               | 中间插入可能慢        |
| 修改 | `replace(pos, len, str)`   | 替换一段                 | 本质是删后插          |
| 修改 | `resize(n, ch)`            | 调整长度                 | 常用于造固定长度答案  |
| 截取 | `substr(pos, len)`         | 取子串                   | 第二个参数是长度      |
| 搜索 | `find(x)`                  | 找第一次出现位置         | 找不到返回 `npos`     |
| 搜索 | `rfind(x)`                 | 找最后一次出现位置       | 仍返回正向下标        |
| 搜索 | `find_first_of(chars)`     | 找第一个属于集合的字符   | 适合找数字/分隔符     |
| 搜索 | `find_first_not_of(chars)` | 找第一个不属于集合的字符 | 适合去前导空格        |
| 比较 | `compare()`                | 字典序比较               | 常可被 `<` `==` 替代  |

------

### 1.10.2 时间复杂度速查表

这里给你一个考试视角下的粗粒度记忆版本：

| 操作                 | 复杂度               | 说明                       |
| -------------------- | -------------------- | -------------------------- |
| 下标访问 `s[i]`      | `O(1)`               | 随机访问                   |
| `size()` / `empty()` | `O(1)`               | 状态查询                   |
| `push_back()`        | 均摊 `O(1)`          | 尾插                       |
| `pop_back()`         | `O(1)`               | 尾删                       |
| `substr(pos, len)`   | `O(len)`             | 要构造新串                 |
| `find()`             | 与实现和匹配情况相关 | 考试里按“可能扫描整串”理解 |
| `erase(pos, len)`    | 常需移动后续字符     | 中间删除通常不便宜         |
| `insert(pos, str)`   | 常需移动后续字符     | 中间插入通常不便宜         |
| `replace()`          | 与删和插的规模有关   | 注意长度变化               |
| `reverse()`          | `O(n)`               | 原地反转                   |
| `sort()`             | `O(n log n)`         | 排序字符                   |
| `count()`            | `O(n)`               | 线性扫描                   |

考试中真正要记住的核心结论是：

1. **尾部追加/删除通常便宜**
2. **中间插入/删除通常不便宜**
3. **`substr()` 会构造新串，不能在大循环里乱用**
4. **`sort()` 会打乱原顺序**

------

### 1.10.3 易错 API 速查表

#### 1. `substr(pos, len)` 的第二个参数是长度

不是结束下标。

------

#### 2. `erase(pos, len)` 的第二个参数也是长度

不是结束下标。

------

#### 3. `find()` 找不到返回 `string::npos`

不要写死成 `-1`。

------

#### 4. `unique()` 返回新的逻辑结尾

只遍历去重结果时，用返回值作终点即可。要让 `size()` 同步缩短，再调用 `s.erase(new_end, s.end())`。

------

#### 5. `sort()` 会破坏原顺序

异位词判断很好用，但位置相关题不能乱排。

------

#### 6. `front()` / `back()` / `pop_back()` 不能对空串用

写之前先判断 `empty()`。

------

#### 7. `size()` 返回无符号类型

涉及倒序、减法、比较时容易出坑。
考试里常先写：

```cpp
int n = (int)s.size();
```

------

#### 8. 在循环中修改字符串时，下标语义会变化

尤其是：

- `erase`
- `insert`
- `replace`

改完后不能默认后续位置还和原来一致。

------

#### 9. `tolower` / `isalnum` 等函数，稳妥写法要转 `unsigned char`

例如：

```cpp
tolower((unsigned char)ch)
isalnum((unsigned char)ch)
```

------

## 本章小结

这一章到这里，`std::string` 作为容器的基础手册部分就完整了。

你现在应该已经建立下面这些认识：

1. `string` 不是普通字符数组，而是动态字符串容器
2. 算法考试中最重要的是：
   - 下标访问
   - 长度状态
   - 拼接删除
   - 截取搜索
3. 真正常用的高频接口集中在：
   - `size`
   - `empty`
   - `[]`
   - `+=`
   - `push_back`
   - `erase`
   - `substr`
   - `find`
4. 很多字符串题的错误，不是出在“不会算法”，而是：
   - API 语义记错
   - 长度和下标关系处理错
   - 中途修改字符串后逻辑没跟着变

所以这一章不是可有可无的入门，它本身就是后面字符串算法题的基础支撑。

