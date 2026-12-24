# `<cctype>` 字符分类与转换

> **[cctype · 接口用法与配套题](README.md)**　输入 `A,,a` 时，怎样分出两个相同的单词？
>
> 遇到字母时转小写并追加，遇到非字母时只结算非空单词。使用 `isalpha` 和 `tolower` 前先把字符转为 `unsigned char`。统计次数时跳过禁用词。
>
> [A01 最常见的单词](A01_最常见的单词/题目.md)　[题解](A01_最常见的单词/题解.md) · [C++](A01_最常见的单词/A01.cpp) · [图解](assets/A01.svg)

先判断输入是有效字符还是文件结束标记，再选择分类或转换函数。代码示例采用 **Kernel 代码风格**，使用大括号并将不同操作分行。

------

## 第一章：字符分类矩阵 (Character Classification)

在底层实现中，`<cctype>` 函数通常通过**静态查找表 (Lookup Table)** 实现，其时间复杂度为 $O(1)$。这种设计允许算法在处理大规模文本时保持极高的判别效率。

### 1.1 核心谓词接口

> **动手试试**　连续两个逗号之间没有字母，会多统计一个单词吗？
>
> [A01 最常见的单词](A01_最常见的单词/题目.md)　[题解](A01_最常见的单词/题解.md) · [C++](A01_最常见的单词/A01.cpp) · [图解](assets/A01.svg)

本表按默认 C 区域设置下的 ASCII 输入说明。例如空格可打印但属于空白，`std::ispunct(' ')` 为 0，`std::ispunct('!')` 才返回非零值。

下表的分类函数均接受一个 `int` 参数并返回 `int`。非零表示真，零表示假。`tolower` 和 `toupper` 则返回转换后的字符值，不能用这条规则解释其返回值。

| **函数**       | **判定逻辑**                   | **适用算法场景**                   |
| -------------- | ------------------------------ | ---------------------------------- |
| **`isalnum`**  | 字母或数字                     | 变量名合法性检查、特殊符号过滤     |
| **`isalpha`**  | 字母（不分大小写）             | 纯文本词频统计                     |
| **`isdigit`**  | 十进制数字 `0-9`               | 高精读入（快读）、数值字符串解析   |
| **`isxdigit`** | 十六进制 `0-9`, `a-f`, `A-F`   | 内存地址或颜色编码解析             |
| **`isspace`**  | 空白符（空格、`\n`, `\t` 等）  | 词法分析器中的分词（Tokenization） |
| **`islower`**  | 小写字母                       | 字符串标准化、敏感匹配             |
| **`isupper`**  | 大写字母                       | 驼峰命名规则校验                   |
| **`ispunct`**  | 可打印、非空白且非字母数字 | 句子边界判定、文本清洗             |

### 1.2 先区分字符与文件结束标记

当参数来自 `string` 中的 `char` 时，先转为 `unsigned char`。当参数来自 `std::getchar()` 时，保留它返回的 `int`，以便区分输入字节和 `EOF`。

```c++
#include <cctype>

bool is_digit_byte(char c) {
    return std::isdigit(static_cast<unsigned char>(c)) != 0;
}
```

------

## 第二章：字符转换逻辑 (Character Transformation)

### 2.1 标准接口转换

> **动手试试**　M01 的输入只含小写字母，怎样在第二次读到同一字母时直接返回？
>
> [M01 第一个出现两次的字母](../P06_set/set/M01_第一个出现两次的字母/题目.md)　[题解](../P06_set/set/M01_第一个出现两次的字母/题解.md) · [C++](../P06_set/set/M01_第一个出现两次的字母/M01.cpp) · [图解](../P06_set/set/assets/M01.svg)

`tolower` 和 `toupper` 是最稳健的转换方案。如果输入不符合转换条件，函数将返回原值。

```c++
#include <cctype>

void transformation_demo() {
    char upper = 'A';
    char lower = 'a';

    /* 转换为小写：显式强转确保类型严谨 */
    char result1 = static_cast<char>(std::tolower(static_cast<unsigned char>(upper)));
    
    /* 转换为大写 */
    char result2 = static_cast<char>(std::toupper(static_cast<unsigned char>(lower)));
}
```

### 2.2 只在 ASCII 字母间切换大小写

在 ASCII 编码中，大小写字母的编码相差 32。给定字母可以用异或切换大小写，但对标点和数字也执行异或会改变原字符。例如 `'0' ^ 0x20` 的值是 16。题目只要求统一为小写时，上一节的 `std::tolower` 更直接。

```c++
void bitwise_transform(char& c) {
    if (('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z')) {
        c ^= 0x20;
    }
}
```

------

## 第三章：算法实战场景 (Algorithmic Scenarios)

### 3.1 高效数值解析：快速读入 (Quick Read)

若输入由空白分隔的十进制整数构成，可以用 `std::getchar()` 逐字节读取。关键是区分“最后一个数字之后遇到文件末尾”和“还没读到任何数字就到文件末尾”。前者仍有一个完整的整数，后者应当停止读取。

下面的函数接受可选的正负号。成功时把整数写入 `value` 并返回 `true`。没有下一个数、格式错误或数值超出 `long long` 范围时返回 `false`，调用方应停止读取。

```c++
#include <cctype>
#include <cstdio>
#include <limits>

bool quick_read(long long& value) {
    int c = std::getchar();
    while (c != EOF && std::isspace(c)) {
        c = std::getchar();
    }

    bool negative = (c == '-');
    if (c == '+' || c == '-') {
        c = std::getchar();
    }
    if (c == EOF || !std::isdigit(c)) {
        return false;
    }

    // 按负值累加，避免先求最小负数的绝对值。
    const long long limit = negative
        ? std::numeric_limits<long long>::lowest()
        : -std::numeric_limits<long long>::max();
    long long result = 0;
    while (c != EOF && std::isdigit(c)) {
        int digit = c - '0';
        if (result < limit / 10 ||
            (result == limit / 10 && digit > -(limit % 10))) {
            return false;
        }
        result = result * 10 - digit;
        c = std::getchar();
    }
    if (c != EOF && !std::isspace(c)) {
        return false;
    }

    value = negative ? result : -result;
    return true;
}
```

例如用 `while (quick_read(x))` 读取 `-12 0`，末尾没有换行也应依次读到 −12 和 0，第三次调用才返回 `false`。单独输入一个负号，第一次调用就返回 `false`。若把 `getchar()` 的返回值提前存成 `char`，再反复跳过非数字，遇到文件末尾就可能一直等待下一个数字。

以 64 位 `long long` 为例，最小值是 −9223372036854775808，最大值是 9223372036854775807。函数在乘 10 之前先比较十位及以上的部分。只有已经读到 `922337203685477580` 这个临界前缀时，才需要对下一位分别设限，正数最多允许 7，负数可到 8。这样能避免先算出越界结果再检查。

### 3.2 广义回文校验 (General Palindrome)

要求：判断字符串是否回文，忽略大小写且仅考虑字母与数字。

```c++
#include <cctype>
#include <string>

bool is_palindrome(const std::string& s) {
    if (s.empty()) {
        return true;
    }
    std::string::size_type left = 0;
    std::string::size_type right = s.size() - 1;

    while (left < right) {
        /* 过滤左侧非合法字符 */
        if (!std::isalnum(static_cast<unsigned char>(s[left]))) {
            left++;
            continue;
        }
        
        /* 过滤右侧非合法字符 */
        if (!std::isalnum(static_cast<unsigned char>(s[right]))) {
            right--;
            continue;
        }

        /* 统一转小写后比较逻辑 */
        if (std::tolower(static_cast<unsigned char>(s[left])) !=
            std::tolower(static_cast<unsigned char>(s[right]))) {
            return false;
        }

        left++;
        right--;
    }
    
    return true;
}
```

------

## 第四章：工程安全与坑点总结

### 4.1 符号扩展隐患 (The Signedness Trap)

`<cctype>` 的参数必须能用 `unsigned char` 表示，或者等于 `EOF`。在 `char` 为有符号 8 位类型且 `EOF` 等于 −1 的环境中，字节 `0xFE` 可能被提升为 −2，直接传入会触发未定义行为。字节 `0xFF` 则可能被误认成文件结束标记。

> 从字符串取得的字节先转为 `unsigned char`。从 `getchar()` 取得的 `int` 先与 `EOF` 比较，保留结束标记的含义。

### 4.2 先判界，再追加数字

给非负的 `int res` 末尾追加一个十进制数字时，先判断乘加能否表示。以 32 位有符号整数为例，`res = 214748364` 时可以追加 7，追加 8 会越界。下面的函数仅处理一个字节，失败时保持原值。需要读入正负号和完整整数时，用 §3.1 的读入方法。

```c++
#include <cctype>
#include <limits>

bool append_digit(int& res, char c) {
    if (res < 0 || !std::isdigit(static_cast<unsigned char>(c))) return false;
    int digit = c - '0';
    if (res > (std::numeric_limits<int>::max() - digit) / 10) return false;
    res = res * 10 + digit;
    return true;
}
```

------

