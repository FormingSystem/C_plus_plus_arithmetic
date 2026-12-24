# `std::multimap` 同键记录与区间查询

> **[multimap · 接口用法与配套题](multimap/README.md)**　单词排序后相同，怎样取回一整组原词？
>
> 对每个词的副本排序，用排序结果作键、原词作值，逐条插入。`equal_range` 给出同键记录的半开区间。两个相同的词也必须保留两次。
>
> [C13 字母异位词分组](multimap/C13_一键多条报名记录/题目.md)　[题解](multimap/C13_一键多条报名记录/题解.md) · [C++](multimap/C13_一键多条报名记录/C13.cpp) · [图解](multimap/assets/C13.svg)

针对 `std::multimap` 的复习，我们将从底层红黑树的变体逻辑、键值对的区间管理以及在算法竞赛中的“一对多”映射场景进行深度拆解。

我们将严格遵循 **Kernel 代码风格**（逻辑分行、强制大括号）与 **snake_case 命名规范**。

------

## 第一章：`std::multimap` 的底层逻辑与设计哲学

`std::multimap` 定义在 `<map>` 头文件中，它是一个允许**重复键**的关联容器。

### 1.1 红黑树的“多值”演进

与 `std::map` 一样，`std::multimap` 常用红黑树实现，具体数据结构由实现选择。

- **排序规则：** 元素始终按键（Key）有序排列。
- **等价键**　比较器在两个方向都返回假时，两键等价。等价键在迭代顺序中连续，内存地址未必相邻。应使用 `++it` 访问下一条记录。逐条使用无提示的 `insert(value)` 或 `emplace(...)` 时，新记录追加到等价区间末尾。带位置提示的插入可能改变新记录的落点。
- **时间复杂度**　无提示单项插入、`find` 和 `equal_range` 定位均为 $O(\log N)$。已知位置时，`erase(it)` 摊还 $O(1)$。若有 $K$ 条匹配，`erase(key)` 需要 $O(\log N + K)$。
- **存储单元：** 每个节点存储一个 `std::pair<const Key, Value>`。

### 1.2 按键访问同一组记录

由于一个键可能对应多个值，`std::multimap` **没有**提供 `operator[]` 或 `at()` 接口。

- **只问有没有**　`contains(key)` 在至少有一条匹配记录时返回 `true`。C++20 下查询耗时 O(log(n+1))，无需数完所有同键记录。
- **取一条**　`find(key)` 返回任意一条匹配记录的迭代器，未命中时返回 `end()`。
- **取整组**　用 `equal_range(key)` 得到半开区间。若要最前面那条，先检查两端不相等，再读区间起点。

------

## 第二章：核心修改器接口

### 2.1 插入操作 (Insertion)

`std::multimap` 允许重复键。单条 `insert(value)` 正常返回时，容器大小增加 1，返回值指向新增记录。

```c++
#include <map>
#include <string>

void multimap_insert_demo()
{
    std::multimap<int, std::string> task_queue;

    /* 1. 插入相同键的不同值 */
    task_queue.insert({10, "process_irq"});
    task_queue.insert({10, "handle_dma"});
    task_queue.insert({20, "update_ui"});

    if (task_queue.size() == 3) {
        /* 逻辑成立 */
    }
}
```

### 2.2 精确删除与全量删除 (Deletion Trap)

下面两种删除各从相同数据开始。在同一份数据上先执行 `erase(1)`，之后就找不到键 1 了。

```c++
#include <map>
#include <string>

void erase_strategy_demo()
{
    std::multimap<int, std::string> m = {
        {1, "a"}, {1, "b"}, {1, "c"}, {2, "d"}
    };
    auto all = m;

    /* A 删除键为 1 的整组，返回 3，all 中只剩 {2, "d"} */
    [[maybe_unused]] auto num_deleted = all.erase(1);

    /* B 只删一条 {1, "b"}，找不到时不删除 */
    auto [first, last] = m.equal_range(1);
    for (auto it = first; it != last; ++it) {
        if (it->second == "b") {
            m.erase(it);
            break;
        }
    }
    /* m 中还保留 {1, "a"}、{1, "c"}、{2, "d"} */
}
```

------

## 第三章：区间查询矩阵 (Query Matrix)

由于存在重复键，查询的核心在于获取该键对应的**迭代器区间**。

`multimap` 也有 `lower_bound()` 成员 和 `upper_bound()` 成员。

### 3.1 `equal_range`：获取值序列

> **动手试试**　`arc、car、arc` 共用哪个键？为什么不能用一个字符串覆盖旧值？
>
> [C13 字母异位词分组](multimap/C13_一键多条报名记录/题目.md)　[题解](multimap/C13_一键多条报名记录/题解.md) · [C++](multimap/C13_一键多条报名记录/C13.cpp) · [图解](multimap/assets/C13.svg)

这是 `multimap` 最精华的接口。

```c++
#include <iostream>
#include <map>
#include <string>

void find_all_values() {
    std::multimap<int, std::string> registry;
    registry.emplace(100, "dev_0");
    registry.emplace(100, "dev_1");
    registry.emplace(200, "dev_2");

    /* 获取键为 100 的所有元素区间 [first, second) */
    auto range = registry.equal_range(100);

    /* 遍历该键下的所有值 */
    for (auto it = range.first; it != range.second; ++it) {
        /* it->first 是键，it->second 是值 */
        if (!it->second.empty()) {
            std::cout << it->second << '\n';
        }
    }
}
```

### 3.2 计数与边界检测

- **`count(key)`：** 返回该键出现的总频数。复杂度为 $O(\log N + K)$，其中 $K$ 是重复个数。
- **`lower_bound` / `upper_bound`：** 同样适用于获取区间，但 `equal_range` 更为简便。

------

## 第四章：算法实战场景

### 4.1 任务调度与优先级 (Grouping)

当多个任务具有相同的优先级时，`multimap` 可以作为优先级队列的替代品，且支持遍历。

```c++
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct kernel_task {
    int priority;
    std::string task_name;
};

void schedule_tasks(const std::vector<kernel_task>& tasks)
{
    std::multimap<int, std::string> scheduler;

    for (const auto& t : tasks) {
        scheduler.insert({t.priority, t.task_name});
    }

    /* 按照优先级从高到低遍历 (假设优先级数值越小越高) */
    for (const auto& [priority, name] : scheduler) {
        std::cout << name << '\n';
    }
}
```

------

## 第五章：`std::map` vs `std::multimap` 对照

| **特性**            | **std::map**           | **std::multimap**        |
| ------------------- | ---------------------- | ------------------------ |
| **键的唯一性**      | 唯一                   | 允许重复                 |
| **`operator[]`**    | 支持（且有副作用）     | **不支持**               |
| **`insert(value)` 返回值** | `pair<iterator, bool>` | `iterator`               |
| **`erase(key)`**    | 删除 0 或 1 个         | 删除该键下的**所有**元素 |
| **主要用途**        | 字典、唯一映射         | 分组、多维关联、有序日志 |

------

## 考前 Checklist：`std::multimap` 避坑指南

1. **[ ] 单删与整删**　`m.erase(key)` 删除全部等价键。只删一条时，把指向该记录的有效迭代器传给 `erase`，不能传 `end()`。
2. **[ ] 循环删除**　`erase` 只使指向被删记录的普通迭代器和引用失效。循环中可写 `it = m.erase(it)`，删除分支不要再执行 `++it`。反向迭代器要看 `base()` 是否仍有效、是否仍有前驱。删掉一组同键记录后，重新获取所需的反向迭代器再读。
3. **[ ] 同键顺序**　若要按输入顺序取回同组原词，逐条无提示插入，再遍历 `equal_range`。不能依赖 `find` 返回最早一条。
4. **[ ] 自定义排序**　可为键定义 `operator<`，也可给 `std::multimap<Key, Value, Compare>` 指定满足严格弱序的比较器。

