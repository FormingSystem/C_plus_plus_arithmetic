# list 与 unordered_map · 用法与题型

[仓库首页](../README.md) › [七章目录](../周末算法备考/01_标准库/README.md) › [07 排列、链表、位集合与动态规划](../周末算法备考/01_标准库/07_位运算与进阶工具.md)

**本节路线**　固定位置前插入 → 按值定位后增删 → 索引与淘汰联动。先看接口的返回值，再用题目条件决定保存什么。

## 接口起步

下面的 C++20 程序可以单独运行。数据已写在程序里，先预测输出，再与下方结果核对。

```cpp
#include <iostream>
#include <list>

int main() {
    std::list<char> line{'x'};
    auto cursor = line.begin();
    line.insert(cursor, 'a');
    line.insert(cursor, 'b');
    for (char c : line) std::cout << c;
}
```

**程序输出**　`abx`

打印 `abx`。两次都插在 x 之前，原迭代器仍指向 x。`insert` 返回指向新节点的迭代器，C57 仍要保留原右邻，C58 则用返回值建立索引。若第二次改插到 `begin()` 前面，会得到 `bax`。对应练习是 [C57 Broken Keyboard (a.k.a. Beiju Text)](C57_Broken_Keyboard/题目.md)。

## 缓存命中，怎样把这一项移到最前而不重新找位置？

头文件　`<list>`、`<unordered_map>`。下面的片段放在 `main` 内，先预测最后一行执行后的值。

```cpp
std::list<int> order{2, 1};
std::unordered_map<int, std::list<int>::iterator> pos;
for (auto it = order.begin(); it != order.end(); ++it) pos.emplace(*it, it);
auto p = pos.find(1);
if (p != pos.end()) order.splice(order.begin(), order, p->second);
```

命中 1 后，顺序从 2、1 变为 1、2。原来指向 1 的链表迭代器仍有效，下一次可以继续使用。

同一条链表移动单个节点 O(1)。哈希查找平均 O(1)，最坏 O(n)。淘汰尾节点时还须清除哈希索引，容量为零时不要读空链表。

## 调用后发生了什么

哈希表负责找到节点，链表负责把它移到最前面。

下表用简写展示关键操作。点题号看题面，点「源码」查看完整参数和变量定义。

| 调用或表达式 | 返回值、状态变化与使用条件 | 应用 |
|---|---|---|
| `pos.find(key)` | 返回哈希表迭代器。命中时其 second 才是指向链表节点的迭代器。 | [C14 LRU 缓存](C14_LRU缓存/题目.md) · [源码](C14_LRU缓存/C14.cpp) |
| `recent.splice(recent.begin(), recent, it->second)` | 把已有节点移到表头，无返回值，原来的链表迭代器仍可用。 | [C14 LRU 缓存](C14_LRU缓存/题目.md) · [源码](C14_LRU缓存/C14.cpp) |
| `recent.pop_back()` | 非空时删除最久未使用的节点，无返回值。先记住键并清理哈希表。 | [C14 LRU 缓存](C14_LRU缓存/题目.md) · [源码](C14_LRU缓存/C14.cpp) |

### 对照实验 · 哈希表扩桶后，链表节点还能用吗？

[实验源码](接口实验.cpp) · [运行方法与两套工具链](../周末算法备考/接口实验.md) · [接口依据](https://timsong-cpp.github.io/cppwp/n4861/list.ops)

先把键 1、2 放进链表，哈希表保存各键对应的链表迭代器。实验显式请求更多桶，GCC 的桶数由 13 到 113，MSVC 由 8 到 128。再把键 2 对应的节点 `splice` 到表头，仍是原来的地址，查表也仍指向该节点。

区分两类迭代器。`unordered_map` 重新散列使自身的迭代器失效，保留对其元素的引用和指针。映射值中保存的 `list` 迭代器属于另一容器，链表内部移动单节点保持有效。删除该节点后它才会失效。[C14](C14_LRU缓存/题目.md) 淘汰时先从索引移除键，再删表尾，避免通过悬空迭代器访问。

`reserve(n)` 按预计元素数和负载因子安排桶。大量冲突时单次哈希查询最坏仍为 O(n)。链表已知位置时单节点移动是常数时间，若每次从头查找，整个缓存就失去平均常数操作的优势。

## 题型归纳

**你能否直接定位要移动的节点？**

队列 `1 2 3`，把 3 移到 1 前，`splice` 只接回原来的节点，得到 `3 1 2`。若手里只有编号，需要额外的迭代器表。缓存里再访问 1 就把它接到开头，变成 `1 3 2`，淘汰时还要从索引里删掉 2。按第 k 个位置查询却要逐步移动迭代器。

| 顺序 | 题目要求 | 关键调用 | 题面与答案 |
|---|---|---|---|
| 基础 | 多行独立输入，按 Home 和 End 的键盘操作还原各行文本。 | `line.insert(cursor, c)` | [C57 Broken Keyboard (a.k.a. Beiju Text)](C57_Broken_Keyboard/题目.md) · [题解](C57_Broken_Keyboard/题解.md) |
| 进阶 | 按指定值找到位置，在其后插入新值，或删除已存在的值。 | `line.insert(std::next(it->second), y)、line.erase(it->second)` | [C58 Insert or Erase](C58_Insert_or_Erase/题目.md) · [题解](C58_Insert_or_Erase/题解.md) |
| 综合 | 实现 LRU 缓存，读写都要刷新已有键的使用顺序。 | `recent.splice(recent.begin(), recent, it->second)、recent.pop_back()` | [C14 LRU 缓存](C14_LRU缓存/题目.md) · [题解](C14_LRU缓存/题解.md) |

**练习方法**　先遮住对应输出手算。只看题面写完程序，再打开题解检查状态变化。仓库根目录运行 `python 周末算法备考/自测.py C57`，替换末尾题号即可换题。

## 基础例题 · 固定位置前插入

### C57　Broken Keyboard (a.k.a. Beiju Text)

多行独立输入，按 Home 和 End 的键盘操作还原各行文本。

[C57 Broken Keyboard (a.k.a. Beiju Text)](C57_Broken_Keyboard/题目.md)　[题解](C57_Broken_Keyboard/题解.md) · [C++](C57_Broken_Keyboard/C57.cpp) · [UVa 11988](https://onlinejudge.org/external/119/11988.pdf) · [放大原图](assets/C57.svg)

**调用**　`line.insert(cursor, c)`。光标常在行首和行尾间跳转，链表在已知位置前插入，无需整体搬移字符。

样例输入

```text
ab[CD]x[yz
[[a]b]
```

对应输出

```text
yzCDabx
ab
```

**看图前先想**　按下行首键后连续输入 C、D，为什么得到 CDab 而非 DCab？

![Broken Keyboard (a.k.a. Beiju Text) · 样例 1 的推演](assets/C57.svg)

光标指向右侧原有的 a。先在它前面插入 C，再在它前面插入 D，两个新字符按输入顺序保留。下一行重新建空链表，连续两次回到行首也不会沿用旧文本。

**易错点**　`x[ab` 应得 `abx`。若把插入返回的迭代器赋给光标，下次会插在 a 前，得到 `bax`。

## 进阶例题 · 按值定位后增删

### C58　Insert or Erase

按指定值找到位置，在其后插入新值，或删除已存在的值。

[C58 Insert or Erase](C58_Insert_or_Erase/题目.md)　[题解](C58_Insert_or_Erase/题解.md) · [C++](C58_Insert_or_Erase/C58.cpp) · [AtCoder ABC344 E](https://atcoder.jp/contests/abc344/tasks/abc344_e?lang=en) · [放大原图](assets/C58.svg)

**调用**　`line.insert(std::next(it->second), y)、line.erase(it->second)`。有序映射保存值到链表迭代器的对应关系，插入后记录新迭代器，删除后同步清理索引。

样例输入

```text
3
4 9 2
3
1 9 5
2 9
1 4 3
```

对应输出

```text
4 3 5 2
```

**看图前先想**　删除 9 之后，插入 3 之前，4 的右邻是谁？

![Insert or Erase · 样例 1 的推演](assets/C58.svg)

先把 5 插到 9 与 2 之间。删除 9 后，4 的右邻成为 5。对 4 的迭代器调用 `std::next`，在返回位置前插入 3，得到 `4 3 5 2`。

**易错点**　`insert` 在指定位置之前插入，要在 x 之后插入，先取得 x 的下一个位置。

## 综合例题 · 索引与淘汰联动

### C14　LRU 缓存

实现 LRU 缓存，读写都要刷新已有键的使用顺序。

[C14 LRU 缓存](C14_LRU缓存/题目.md)　[题解](C14_LRU缓存/题解.md) · [C++](C14_LRU缓存/C14.cpp) · [放大原图](assets/C14.svg) · [力扣 146](https://leetcode.cn/problems/lru-cache/)

**调用**　`recent.splice(recent.begin(), recent, it->second)、recent.pop_back()`。用哈希表存链表迭代器，命中后把节点移到表头。满载写入新键前，同时删除表尾和它的索引。

样例输入

```text
2 7
put 1 10
put 2 20
get 1
put 3 30
get 2
get 3
get 1
```

对应输出

```text
10
-1
30
10
```

**看图前先想**　写入 1、2 后，读取 1 再写入 3，应该淘汰谁？

![LRU 缓存 · 样例推演](assets/C14.svg)

`get(1)` 将键 1 移到表头，键 2 留在表尾。写入 `(3,30)` 时容量已满，淘汰键 2，此后 `get(2)` 才返回 −1。

## 相邻题型与其他接口

- [A04 两数之和](../P05_map/map/A04_两数之和/题目.md)　先查补数，再登记当前位置，避免同一个下标被使用两次。 [map 用法与题型](../P05_map/map/README.md)
- [M01 第一个出现两次的字母](../P06_set/set/M01_第一个出现两次的字母/题目.md)　检查 `insert` 返回值的 `second`，首次为假时就找到了第一个重复出现的字母。 [set 用法与题型](../P06_set/set/README.md)

[07 排列、链表、位集合与动态规划](../周末算法备考/01_标准库/07_位运算与进阶工具.md) · [七章目录](../周末算法备考/01_标准库/README.md) · [按题名找](../周末算法备考/题库.md) · [图论与树](../周末算法备考/图论.md) · [模拟卷](../周末算法备考/03_模拟/README.md) · [仓库首页](../README.md)
