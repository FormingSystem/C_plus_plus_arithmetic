# `std::queue` 队列与广度优先搜索

> **[queue · 接口用法与配套题](queue/README.md)**　同一步到达的格子，怎样排在下一层前面？
>
> 每步可以走向相邻的八个方向。到终点最少要经过多少格？起点长度为 1，坐标入队时写长度。先把队首坐标拷贝出来，再弹出。
>
> [A14 二进制矩阵中的最短路径](queue/A14_二进制矩阵中的最短路径/题目.md)　[题解](queue/A14_二进制矩阵中的最短路径/题解.md) · [C++](queue/A14_二进制矩阵中的最短路径/A14.cpp) · [图解](queue/assets/A14.svg) · [力扣 1091](https://leetcode.cn/problems/shortest-path-in-binary-matrix/)
>
> 继续练　[岛屿数量](queue/C07_岛屿数量/题目.md) · [腐烂的橘子](queue/C08_腐烂的橘子/题目.md) · [判断二分图](queue/C09_判断二分图/题目.md) · [Tree Diameter](queue/C12_Tree_Diameter/题目.md) · [【模板】最近公共祖先（LCA）](queue/A25_最近公共祖先（LCA）/题目.md) · [网格中的最短路径](queue/M04_网格中的最短路径/题目.md)

`std::queue`（队列）是管理“公平竞争”与“顺序处理”的核心容器。它在 **广度优先搜索 (BFS)**、**层序遍历**以及**任务缓冲区**设计中起着至关重要的作用。

------

## 第一章：`std::queue` 的设计哲学与适配器模式

`std::queue` 定义在 `<queue>` 头文件中。与 `vector` 不同，它不直接管理物理内存，而是一个**容器适配器 (Container Adapter)**。

### 1.1 适配器逻辑 (The Wrapper Pattern)

`std::queue` 封装现有容器，默认使用 `std::deque`。通过限制底层容器的接口，它按**先进先出 (FIFO, First-In-First-Out)** 的顺序处理元素。

- **逻辑规则：** 第一个进入队列的元素必须是第一个被处理并移出的。
- **接口限制：** 为了保证 FIFO 的严谨性，`std::queue` **不支持迭代器**，也不支持随机访问。这意味着你不能使用 `begin()`、`end()` 或 `operator[]`。

### 1.2 时间复杂度

默认底层是 `std::deque`。表中只计容器操作，元素的构造和复制另算。比如把长 L 的字符串左值 `s` 用 `q.push(s)` 入队，需要 O(L) 复制。读取 `q.front()` 的引用只需 O(1)，写成 `auto word = q.front();` 则又复制了一份。

- **入队 (`push`)：** $O(1)$
- **出队 (`pop`)：** $O(1)$
- **查首/尾 (`front`/`back`)：** $O(1)$

------

## 第二章：核心接口与 Kernel 风格示例

### 2.1 基础生命周期与操作

> **动手试试**　为什么开始一轮时要把队列长度记下来？
>
> [C08 腐烂的橘子](queue/C08_腐烂的橘子/题目.md)　[题解](queue/C08_腐烂的橘子/题解.md) · [C++](queue/C08_腐烂的橘子/C08.cpp) · [图解](queue/assets/C08.svg)

在算法考试中，务必养成“访问前先判空”的习惯，以避免运行时错误（RE）。

```c++
#include <queue>
#include <iostream>
#include <string>

void queue_lifecycle_demo() {
    /* 1. 声明与初始化 */
    std::queue<std::string> task_queue;

    /* 2. 入队 (Push) */
    task_queue.push("init_kernel");
    task_queue.push("load_driver");
    task_queue.push("mount_fs");

    /* 3. 安全访问与处理 */
    while (!task_queue.empty()) {
        /* 获取队首元素 (最先进入的) */
        std::string current_task = task_queue.front();

        if (!current_task.empty()) {
            std::cout << "Processing: " << current_task << std::endl;
        }

        /* 弹出队首。注意：pop() 不返回任何值 */
        task_queue.pop();
    }
}
```

### 2.2 队尾访问 (Back)

虽然不常用，但 `queue` 允许查看最新进入的元素。

```c++
#include <queue>

void queue_back_access() {
    std::queue<int> q;
    q.push(1);
    q.push(2);

    if (!q.empty()) {
        /* 返回 2 */
        int latest_val = q.back(); 
    }
}
```

------

## 第三章：算法实战：广度优先搜索 (BFS) 模板

> **动手试试**　从哪个时刻开始，邻居就不应该再次入队？
>
> [A14 二进制矩阵中的最短路径](queue/A14_二进制矩阵中的最短路径/题目.md)　[题解](queue/A14_二进制矩阵中的最短路径/题解.md) · [C++](queue/A14_二进制矩阵中的最短路径/A14.cpp) · [图解](queue/assets/A14.svg) · [力扣 1091](https://leetcode.cn/problems/shortest-path-in-binary-matrix/)

下面的无权图 BFS 模板接收邻接表。顶点从 0 开始编号，起点和邻居均为有效编号。`adj[u]` 直接列出顶点 u 的邻居，例如 `{1,3}` 表示可以从 u 到达 1 和 3。若手中是 0/1 邻接矩阵，应当先检查每列的值，再把值为 1 的列号当作邻居。

```c++
#include <queue>
#include <vector>

void bfs_kernel_search(int start_node, const std::vector<std::vector<int>>& adj) {
    std::queue<int> visit_queue;
    std::vector<bool> visited(adj.size(), false);

    /* 初始状态入队 */
    visit_queue.push(start_node);
    visited[start_node] = true;

    while (!visit_queue.empty()) {
        int current_node = visit_queue.front();
        visit_queue.pop();

        /* 遍历邻接节点 */
        for (int neighbor : adj[current_node]) {
            /* 如果未访问过，则加入队列 */
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                visit_queue.push(neighbor);
            }
        }
    }
}
```

------

## 第四章：工程细节与性能考量

### 4.1 为什么默认底层是 `std::deque`？

在定义 `std::queue<T>` 时，其完整声明是 `std::queue<T, std::deque<T>>`。

- 默认的 `deque` 能在两端提供常数时间增删。它支持随机访问，`queue` 只公开队首、队尾等排队所需的操作。
- 底层容器须支持 `front()`、`back()`、`push_back()` 和 `pop_front()`。`std::list` 满足这些要求，但链表节点不保证连续。`std::vector` 缺少 `pop_front()`，用它作底层容器时无法正常调用 `queue::pop()`。

### 4.2 空间清理

`std::queue` 没有 `clear()`。若要丢弃所有待处理项，可赋值一个新的空队列。旧元素仍需销毁，不能假设清空操作为常数时间。

```c++
#include <queue>

void clear_queue(std::queue<int>& q) {
    /* 显式替换为空容器 */
    q = std::queue<int>();
}
```

------

## 考前 Checklist：`std::queue` 避坑指南

1. **[ ] `pop()` 不返回值：** 永远记住 `val = q.pop()` 是语法错误。必须先 `val = q.front()` 再 `q.pop()`。
2. **[ ] 空队列访问**　调用 `front()`、`back()` 或 `pop()` 的前提是队列非空。若前面的逻辑未保证这一点，先用 `empty()` 检查。
3. **[ ] 遍历**　`queue` 不提供迭代器。若需保留队列，可以遍历它的副本，或直接用 `deque` 管理元素。
4. **[ ] BFS 状态标记**　无权图中，第一次入队就标记能保证每个顶点最多入队一次。若两个顶点都指向同一个未标记的邻居，延后标记可能让它重复入队。使用邻接表并在入队时标记，时间为 O(V+E)。若边权有 0 和 1，首次发现的距离还可能被改进，见 [A36](deque/A36_到达角落需要移除障碍物的最小数目/题解.md)。
