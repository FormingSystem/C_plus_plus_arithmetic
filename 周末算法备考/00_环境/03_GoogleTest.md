# 03 用 GoogleTest 区分算法错误和输入输出错误

[环境目录](README.md) · [备考总览](../README.md) · [上一章 02 从 VS Code 生成程序，核对标准输入输出](02_编译与样例.md) · [回到 C23 题解](../../P05_map/map/C23_未排序数组中累加和为给定值的最长子数组长度/题解.md)

先看资源管理器顶部的文件夹名。若仍是 `practice-A04`，用 **文件 → 打开文件夹…** 切回第一章建立的 C23 练习副本 `algo-lab`。确认 `main.cpp` 有 `solve` 函数和 `first.emplace(sum, i);`，`sample.out` 是 `3`。

在资源管理器双击 [main.cpp](algo-lab/main.cpp)，右键它的标签，选 **向右拆分**。如果已有两栏，先点左侧编辑组再打开 `main.cpp`，跳过拆分。单击右侧编辑组，再在资源管理器双击 [tests.cpp](algo-lab/tests.cpp)。对照下图，左边是待提交的程序，右边是测试它的代码。

## 1 从一条测试读起

![左侧是可直接提交的 main.cpp，右侧是调用相同 solve 的四项 GoogleTest](assets/11-gtest.jpg)

```cpp
TEST(LongestSum, StartsInMiddle) {
    EXPECT_EQ("3\n", run("4 2\n1 -1 1 2\n"));
}
```

`TEST` 的第一个名字把同类测试归到 `LongestSum` 下，第二个名字表示“答案从中间开始”。`EXPECT_EQ` 左边是手算的期望字符串，右边调用 `run` 得到实际输出。字符串中的 `\n` 表示换行，`"3\n"` 与 `"3"` 不相等。

跟着这条数据走一遍。`run` 用 `std::istringstream` 把两行文本变成输入流，用 `std::ostringstream` 接收结果。`solve(in, out)` 从流中读取数字，把答案写到 `out`，`out.str()` 把它取回供比较。每个测试各自创建两条新流，上一组输入不会留给下一组。

| 看哪里 | 验证哪条路径 | 能发现什么 |
|---|---|---|
| `LongestSum.StartsInMiddle` | 输入 `4 2` 和 `1 -1 1 2`，直接调用 `solve` | 最长段从中间开始，长度 3。只判断前缀和等于 K 会漏掉它 |
| `LongestSum.KeepsFirstPrefix` | 输入 `2 0` 和 `0 0` | 整段长 2。覆盖最早的前缀位置会算成 1 |
| `LongestSum.AtElementLimit` | 输入 `3 300` 和 `100 100 100` | 每项恰好等于原题上限，整段和为 300，长度 3 |
| `LongestSum.NoSolution` | 输入 `3 0` 和 `1 2 3` | 找不到满足条件的非空段，应输出 0 |
| `Algo.Stdio` | 启动 `algo.exe`，用两个样例文件检查真实读写 | `main` 没有调用 `solve`、额外提示语、运行超时或样例文件错误 |

旧版截图中如见 `Uses64BitSum`，当前对应 `AtElementLimit`。牛客原题限制每项绝对值不超过 100，这里使用范围内的上界测试。

上表中，`StartsInMiddle` 与 `Stdio` 用了相同输入。它们走过的路径不同。若只把 `sample.out` 改错，四条内存测试仍会通过。若两条同时算出同一个错误值，就先查它们共用的 `solve`。

## 2 切换工程配置，生成测试程序

1. 选 **查看 → 命令面板… → CMake: 选择配置预设**，点击 **2 - GoogleTest (C++20)**。如果未自动配置，再执行 **CMake: 配置**。在 **查看 → 输出** 的 CMake 通道中等到配置完成，确认生成目录以 `build/gcc-debug` 结尾。
2. 首次配置会从 `codeload.github.com` 获取 GoogleTest 1.17.0，核对 [CMakeLists.txt](algo-lab/CMakeLists.txt) 固定的 SHA-256 后在本工程中使用。网络超时先检查访问条件，再运行配置。校验不一致时核对下载来源，保留校验。赶时间可先回到离线预设继续练题。
3. 选 **CMake: 选择生成预设 → 2 - GoogleTest (C++20)**。如果曾把生成目标固定为 `algo`，先在命令面板选择 **CMake: 设置生成目标**（`CMake: Set Build Target`），选 **all**，这样测试程序也会参与生成。再点 **CMake: 生成**。结束后展开 `build → gcc-debug`，应同时看到 `algo.exe` 和 `algo_tests.exe`。
4. 选 **CMake: 选择测试预设 → 2 - GoogleTest (C++20)**，再执行 **CMake: 刷新测试**。若同名预设已经被自动选中，核对名称即可。点左侧 **测试** 烧杯，展开 `LongestSum` 和 `Algo`。若名称平铺，按表中的完整名字查找。
5. 先把鼠标移到 `StartsInMiddle` 行，点三角形，确认它单独通过。再点测试视图顶部的 **运行所有测试**，检查 5 个叶节点。单点 `LongestSum` 只覆盖 4 项，`Algo.Stdio` 要单独算上。

**为什么配置完成后可能还没有四个用例？** [CMake 的 GoogleTest 模块](https://cmake.org/cmake/help/latest/module/GoogleTest.html)通过 `gtest_discover_tests(algo_tests)` 询问编译完成的程序有哪些测试，再注册给 CTest。CMake Tools 把 CTest 的列表送到 VS Code。未生成测试程序时可能看到占位项或旧结果。

**用文件核对。** 若要查看完整日志，在 `algo-lab` 的集成终端运行 `ctest --preset gcc-debug`。单击右侧编辑组，在资源管理器展开 `build → gcc-debug`，双击 `ctest.log`。从 `1/5` 读到 `5/5`。下面的报告有四条 `LongestSum` 和一条 `Algo.Stdio`。

![生成两个可执行文件后，右侧日志显示五项测试均通过](assets/14-pass.jpg)

## 3 改错一行，先预测，再运行

在练习副本操作。先确定上一步是 5 项全通过，把以下语句从左边的写法换成右边的写法。只改循环内登记当前前缀的那一行，保留前面的 `first.emplace(0, 0)`。

| 原写法 | 故意改错 |
|---|---|
| `first.emplace(sum, i);` | `first[sum] = i;` |

打开左侧 `main.cpp`，选菜单 **编辑 → 替换**，上框填原写法，下框填故意改错的写法。关闭正则表达式匹配，确认右侧显示 `1 of 1` 后点 **替换**，再按 `Esc`。此时旁边的 `ctest.log` 仍是上次结果。即使保存了源码，它也不能证明改过的程序通过。

![查找栏显示唯一的匹配项，右侧仍是修改前的测试报告](assets/15-replace.jpg)

**先预测。** 输入 `1 -1 1 2` 的前缀依次为 `0,1,0,1,3`。处理第 4 个元素时，需要查 `3 - 2 = 1`。两种写法分别会查到第几个前缀？用此结果判断哪几项会失败。

1. 保存 `main.cpp`，执行 **CMake: 生成**。确认输出里重新编译了 `main.cpp`，并成功生成两个程序。
2. 进入 **测试 → 运行所有测试**。这里改的是有效 C++ 语句，编译应成功。预期还剩 2 项通过，有 **3 项失败**。
3. 单击失败的 `StartsInMiddle`，展开失败详情或打开测试输出。找到 `tests.cpp` 中对应的 `EXPECT_EQ`。`"3\n"` 是期望值，`Which is: "1\n"` 是新程序的结果。断言行指出哪个观察不符，改动的根源在 `main.cpp`。
4. 再检查 `KeepsFirstPrefix` 和 `Algo.Stdio`。前者期望 2、实际 1。后者期望 3、实际 1。`AtElementLimit` 和 `NoSolution` 仍通过。

需要与截图对照时，像第 2 步一样重跑 `ctest --preset gcc-debug`，检查 `build/gcc-debug/ctest.log`。下图右边的 `tests.cpp:15` 指向断言，左边第 21 行才是写入错误位置的语句。

![左侧下标赋值覆盖最早位置，右侧第一项测试期望 3 实际为 1](assets/16-fail.jpg)

**复算。** 键 1 最早出现在前缀位置 1，后来又出现在位置 3。`emplace` 保留 1，最长长度为 `4 - 1 = 3`。下标赋值覆盖成 3，长度只剩 `4 - 3 = 1`。全零数组中，位置 0 同样会被覆盖。另两项的前缀严格递增，触发不了这个错误。

**恢复。** 把该行恢复为 `first.emplace(sum, i);`，按 `Ctrl+S`，重新生成，再点 **运行所有测试**。在 **测试** 视图确认本次 **5/5** 通过。不要为了绿色结果修改正确的断言。

**要对照下图时**，在 `algo-lab` 的集成终端重跑 `ctest --preset gcc-debug`。从测试视图运行用例时，旧日志可能仍显示 3 项失败。打开 `build/gcc-debug/ctest.log`，核对工程路径和文件修改时间，确认读到的是恢复后的报告。

![恢复第 21 行并重新生成后，新一轮五项全部通过](assets/17-repaired.jpg)

## 4 独立添加一条测试

新用例的数组为 `2 -2 2 -2 2`，目标为 0。先写出每个前缀和最早出现的位置和最长段长度。只在 `tests.cpp` 末尾追加一个名字不同的 `TEST`，保持 `sample.in` 和 `sample.out` 不变。

<details>
<summary>核对手算与代码</summary>

空前缀和位置 2、4 的前缀和都等于 0，取最早位置 0 得到长度 4。整段和为 2，长度 5 不成立。前缀位置 1 和 5 的差也能得到长度 4。

```cpp
TEST(LongestSum, AlternatingValues) {
    EXPECT_EQ("4\n", run("5 0\n2 -2 2 -2 2\n"));
}
```

</details>

1. 保存 `tests.cpp`，执行 **CMake: 生成** 和 **CMake: 刷新测试**。在烧杯视图里先单独运行新用例，再点 **运行所有测试**。5 条 GoogleTest 加 1 项 `Algo.Stdio`，应为 **6/6**。
2. **进入下一步前恢复到 5 项。** 只移除刚才追加的 `TEST`，再保存、生成、刷新，点 **运行所有测试**，确认回到 **5/5**。若仍有第六项，下一步的通过数会和表格对不上。

## 5 同一行输出，换个位置会怎样？

原工程的 5 项已经通过。若 `solve` 只执行 `out << best;`，把 `std::cout << '\n';` 移到 `main` 调用 `solve` 之后，两种测试会分别得到什么？再想一想，若两个位置都保留换行呢？

<details>
<summary>核对两次实验</summary>

| 输出换行的位置 | 4 条 GoogleTest | Algo.Stdio | 共通过 |
|---|---|---|---|
| 只在 `main` | 全部失败，分别得到没有换行的 `3`、`2`、`3`、`0` | 通过，最终输出仍是 `3\n` | 1/5 |
| `solve` 和 `main` 各一次 | 全部通过，内存流里只有一个换行 | 失败，多出一个空行 | 4/5 |

判断的关键是 `run` 只执行 `solve`。进程测试会经过 `main`，看到的是整个程序写出的内容。

</details>

**实验后**，恢复到只有 `solve` 输出换行，保存、生成并重跑所有测试，确认 **5/5** 后再换题。

## 6 把这套测试搬到下一道题

[工程定义](algo-lab/CMakeLists.txt)生成两个目标。`algo` 只编译 `main.cpp`，保留标准输入输出入口。`algo_tests` 编译 `tests.cpp` 和同一个 `main.cpp`，仅为这个目标定义 `ALGO_TEST`，跳过 `#ifndef ALGO_TEST` 里的入口，使用 `GTest::gtest_main` 提供的入口。这样测试不会和提交程序争用同一个 `main`。

下图用于对照两个目标，左侧仍显示升级前的标准值 17。当前 [CMakeLists.txt](algo-lab/CMakeLists.txt) 使用 `set(CMAKE_CXX_STANDARD 20)`，配置输出为 `C++20 compiler`。打开 **build → gcc-debug → compile_commands.json**，查找 `tests.cpp` 和 `main.cpp`，两者的编译命令都应含 `-std=c++20`。下载地址里的 `v1.17.0` 是 GoogleTest 的版本号，保持不变。

![左边 CMakeLists.txt 的目标定义和右边 tests.cpp 用例相互对应](assets/12-cmake-targets.jpg)

1. 复制一份不带 `build` 的练习工程。保留 `void solve(std::istream& in, std::ostream& out)` 与底部入口，把算法换成新题的读写逻辑。在 `solve` 里面用 `in`、`out`，直接写 `std::cin` 或 `std::cout` 会绕过测试流。
2. 更换 `sample.in`、`sample.out`，再替换 `tests.cpp` 的四条 C23 测试。保留 `run` 和 `solve` 声明。先选最小输入，再挑一组能戳破错误写法的数据。
3. 编译并运行两条路径。提交机考时只交 `main.cpp`，不用携带 GoogleTest 和 CMake 文件。对已有题库还可以用[仓库自测](../README.md)运行全部样例与补测。

| 现象 | 先核对什么 |
|---|---|
| 只看到 `Algo.Stdio` | 看输出目录是 `gcc-sample` 还是 `gcc-debug`，再核对 `algo_tests.exe` 是否已生成并刷新测试 |
| `gtest/gtest.h` 找不到 | 不要对 `tests.cpp` 单击“运行 C/C++ 文件”。用第二种预设生成整个工程，检查配置下载是否成功 |
| `multiple definition of main` | 测试目标的 `ALGO_TEST` 和 `main.cpp` 里的条件编译应成对保留 |
| 4 条 GoogleTest 都过，只有 `Stdio` 失败 | 回查样例原文、程序的 `main`、额外提示和末尾换行。仅凭这一项失败无法判断具体原因 |
| 测试树仍显示旧结果 | 保存、生成、刷新，再运行。对比本次生成目录和输出时间，区分旧二进制与旧测试列表 |

参考 [GoogleTest 与 CMake 官方入门](https://google.github.io/googletest/quickstart-cmake.html)、[CMake Tools 预设](https://github.com/microsoft/vscode-cmake-tools/blob/main/docs/cmake-presets.md) 与 [VS Code 测试视图](https://code.visualstudio.com/docs/debugtest/testing)。

[回到 map 接口与题型](../../P05_map/map/README.md) · [继续学习标准库](../01_标准库/README.md) · [环境目录](README.md)
