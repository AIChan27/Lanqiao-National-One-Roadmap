# 📅 做题笔记 (Problem-Solving Notes)

> 规则：总结做题技巧

## 计数类题目，先看一眼数据范围：

1. **看值域**：如果最大值 ≤ 10<sup>7</sup>（甚至 10<sup>6</sup>），直接开数组当桶（桶排序），最快。
2. **看值域大**（如 10<sup>9</sup>、10<sup>18</sup>）：
   * 如果题目只要求“找对数”或“找是否存在” → **优先排序 + 二分/双指针**（极其稳定）。
   * 如果要求快速统计频次且有多种复杂操作 → 用 `unordered_map`（记得加防卡代码）。
   * 如果只是想快速写出来且不卡时间 → 用 `map`。

## 算法基础-排序：`std::sort`

📖 **[点击这里查看C++ `std::sort` 用法整理 (sort.md)](./Algorithm-Notes/sort.md)**

## 算法基础-二分：二分查找

📖 **[点击这里查看C++ 二分查找库函数用法整理 (binary_search.md)](./Algorithm-Notes/binary_search.md)**

## C++中，无穷大与无穷小模板：

1. `0x3f3f3f3f` 
2. 它刚好大于绝大多数题目中的值域上限
3. 两个 `0x3f3f3f3f` 相加等于 `0x7e7e7e7e`，依然小于 `int` 的最大值 `0x7fffffff`。
```C++
const int INF = 0x3f3f3f3f; // 约 10 亿

int min_val = INF;          // 求最小值
int max_val = -INF;         // 求最大值

// 如果是 long long 类型：
const long long INF_LL = 0x3f3f3f3f3f3f3f3fLL; // 约 4e18
```

##  思维策略：判断“可能”，必用“极限构造”

- 当题目问你**有多少人有可能成为第一/赢家**时，千万别去模拟比赛过程（会超时且容易算错）,直接问自己两个问题：
  1. 我的最强状态是什么？
  2. 对手的最强状态是什么？
- 只要 我的最强状态 ≥ 对手的最强状态，我就有可能赢。

##  字符串拼接排序的终极法则

1. 以后看到**拼成最大的数**、**拼成最小的数**，闭着眼睛写 `return a + b > b + a`;。不要尝试逐位去写，100% 会有前缀盲区导致 WA。
2. 对于这种只拼接不计算数值的题，用 `string` 接收输入最完美，不仅免去了 `to_string` 的麻烦，还天然免疫前导零和溢出。
3. 在字典序比较中，如果 A 是 B 的前缀，别单纯根据长度断生死，具体情况要具体推演

## 算法基础-结构体：`struct`

📖 **[点击这里查看C++ 结构体 (struct) 竞赛使用指南 (struct.md)](./Algorithm-Notes/struct.md)**

## 算法基础-字符串：`string`

📖 **[点击这里查看C++ string头文件竞赛使用指南 (string.md)](./Algorithm-Notes/string.md)**

## 算法基础-DFS：`Depth First Search`

📖 **[点击这里查看C++ Depth First Search竞赛使用指南 (dfs.md)](./Algorithm-Notes/dfs.md)**

## 算法基础-素数判断

📖 **[点击这里查看C++ 素数判断竞赛使用指南 (prime.md)](./Algorithm-Notes/prime.md)**

## 【算法模板】差分数组 (Difference Array)

**核心作用**：
- 高效处理“多次区间修改，最后统一查询”的问题。
- 将 \(O(N)\) 的区间修改降维到 \(O(1)\) 的端点修改，最后用 \(O(N)\) 的前缀和还原。

**经典应用场景**：
1. 统计多个区间操作后，每个位置被访问（覆盖）的总次数（如：P3406 海底高铁、LeetCode 1094 拼车）。
2. 对区间 [L, R] 的所有数统一加上 v。

**操作步骤**：
1. **构造/修改**：对于区间 [L, R] 加 v，只需两步：
   `diff[L] += v;`
   `diff[R + 1] -= v;`
2. **还原**：对 diff 数组求前缀和，得到原数组：
   `a[i] = a[i - 1] + diff[i];`

**注意事项（易错点）**：
- 数组一定要开到 n + 2，防止 `R + 1` 越界。
- 累加结果容易超 `int`，建议开 `long long`。
- 区间修改是“离线”的，不能在修改过程中频繁去求前缀和。

## 现代计算机编程中常用求`mid`的方法

```cpp
int mid = low + (high - low) / 2;          // 向下取整
int mid = low + (high - low + 1) / 2;      // 向上取整
```

## 算法基础-BFS图论： `Breadth First Search`

📖 **[点击这里查看C++ Breadth First Search竞赛使用指南 (bfs.md)](./Algorithm-Notes/bfs.md)**
