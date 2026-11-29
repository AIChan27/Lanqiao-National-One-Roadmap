# C++ 二分查找与二分答案

> 环境：C++17（1.5、1.7 节用到结构化绑定）
>
> 全文分两部分：**第一部分 二分查找** 面向已有的有序序列，以标准库函数为主；**第二部分 二分答案** 面向单调的答案空间，以手写模板为主。

## 目录

**第一部分　二分查找（Binary Search）**

- 1.1 前提：区间必须有序
- 1.2 `std::binary_search`：只回答“在不在”
- 1.3 `std::lower_bound`：第一个 `>= value` 的位置
- 1.4 `std::upper_bound`：第一个 `> value` 的位置
- 1.5 `std::equal_range`：一次拿到相等区间
- 1.6 如何选择
- 1.7 完整示例
- 1.8 自定义比较器
- 1.9 `set` / `map` 的成员函数
- 1.10 库函数 vs 手写二分

**第二部分　二分答案（Binary Search on Answer）**

- 2.1 核心思想
- 2.2 二分查找 vs 二分答案
- 2.3 整数二分的两套标准模板
- 2.4 如何设计 `check(mid)`
- 2.5 实战：洛谷 P1873 砍树
- 2.6 常见陷阱
- 2.7 与暴力枚举的对比
- 2.8 扩展：实数域上的二分（浮点模板）

---

## 第一部分：二分查找（Binary Search）

### 1.1 前提：区间必须有序

标准库的二分查找函数**不会**自动排序，也**不会**检查区间是否有序。对无序区间调用属于违反先决条件，行为未定义（UB），而不是“返回 `false`”。

这些函数都作用于**前闭后开**区间 `[first, last)`，默认按 `operator<` 升序比较，也可以传入自定义比较器（见 1.8）。

```cpp
#include <algorithm>
#include <vector>

std::vector<int> v{3, 1, 4, 1, 5};

// std::binary_search(v.begin(), v.end(), 4);  // 错误：v 无序，行为未定义
std::sort(v.begin(), v.end());                  // v = {1, 1, 3, 4, 5}
bool ok = std::binary_search(v.begin(), v.end(), 4);  // 正确，返回 true
```

两点容易误解的地方：

- **不要求元素唯一**：有重复元素完全可以二分，只是 `binary_search` 不回答“第几个”；
- **对随机访问容器才高效**：`vector`、`array`、`deque`、原生数组上，迭代器移动是 `O(1)`，总复杂度 `O(log n)`；对 `list`、`set` 这类非随机访问容器，`std::lower_bound` 的比较次数仍是 `O(log n)`，但迭代器前进是线性的，整体退化为 `O(n)`。关联容器请用成员函数（见 1.9）。

### 1.2 `std::binary_search`：只回答“在不在”

返回 `bool`，表示区间中是否存在等于 `value` 的元素。

```cpp
std::vector<int> v{10, 20, 30, 30, 40};

bool exists  = std::binary_search(v.begin(), v.end(), 30);  // true
bool missing = std::binary_search(v.begin(), v.end(), 25);  // false
```

它不返回位置，也不告诉你有几个。需要这些信息时用 1.3 ~ 1.5 的函数。时间复杂度：`O(log n)` 次比较。

### 1.3 `std::lower_bound`：第一个 `>= value` 的位置

返回第一个**不小于** `value` 的元素位置，即最小的迭代器 `it` 满足 `*it >= value`。

```cpp
std::vector<int> v{10, 20, 30, 30, 30, 40};

auto it1 = std::lower_bound(v.begin(), v.end(), 30);   // 指向第一个 30，索引 2
auto it2 = std::lower_bound(v.begin(), v.end(), 25);   // 指向 30，索引 2（25 不存在）
auto it3 = std::lower_bound(v.begin(), v.end(), 100);  // 所有元素都 < 100：返回 v.end()

// 注意 it2：lower_bound 只保证“下界”，不保证元素等于 25
bool found = (it2 != v.end() && *it2 == 25);           // false
```

如上面的 `found` 所示，`lower_bound` 只保证“下界”，不保证元素真的等于 `value`，命中判断需要额外比较。

如果所有元素都小于 `value`，返回 `last`（即 `v.end()`）；转成下标时等于 `v.size()`。

常见用途：

- 查找元素**首次出现**的位置；
- 求第一个**大于等于** `value` 的元素；
- 求**保持有序的插入位置**：`v.insert(std::lower_bound(v.begin(), v.end(), x), x)`；
- 与 `upper_bound` 配合，统计 `value` 的出现次数。

### 1.4 `std::upper_bound`：第一个 `> value` 的位置

返回第一个**严格大于** `value` 的元素位置。

```cpp
std::vector<int> v{10, 20, 30, 30, 30, 40};

auto it = std::upper_bound(v.begin(), v.end(), 30);   // 指向 40，索引 5

// 1. value 的出现次数
int count = static_cast<int>(
    it - std::lower_bound(v.begin(), v.end(), 30));  // 3

// 2. 最后一个 <= 30 的元素（前驱），需保证 it != v.begin()
auto last_le = std::prev(it);
```

如果所有元素都小于等于 `value`，返回 `last`。上面两个结论中的 `std::prev` 需要包含 `<iterator>`。

### 1.5 `std::equal_range`：一次拿到相等区间

返回 `std::pair<It, It>`，等价于 `{lower_bound(...), upper_bound(...)}`，C++17 起可用结构化绑定一次取出。

```cpp
std::vector<int> v{10, 20, 30, 30, 30, 40};

auto [beg, end] = std::equal_range(v.begin(), v.end(), 30);
// beg 指向索引 2，end 指向索引 5，区间 [beg, end) 内全是 30

int count = static_cast<int>(std::distance(beg, end));   // 3
```

- `value` 存在时，`[beg, end)` 恰好是所有等于 `value` 的元素；
- `value` 不存在时，`beg == end`，指向“应该插入的位置”（与 `lower_bound` 的返回值相同）。

比较次数为 `2·log₂(n) + O(1)`，与分别调用 `lower_bound`、`upper_bound` 同量级，但写法更集中，适合“既要范围又要判空”的场景。

### 1.6 如何选择

| 需求 | 推荐函数 | 说明 |
| :--- | :--- | :--- |
| 只判断是否存在 | `std::binary_search` | 返回 `bool`，不涉及位置 |
| 第一个 `>= value` 的位置 | `std::lower_bound` | 不存在时返回 `end()` |
| 第一个 `> value` 的位置 | `std::upper_bound` | 不存在时返回 `end()` |
| 全部等于 `value` 的区间 | `std::equal_range` | 返回 `[beg, end)` |
| `value` 首次出现的下标 | `lower_bound` + 距离 | `it - v.begin()`，需先判断命中 |
| `value` 的出现次数 | `upper_bound - lower_bound` | 或 `equal_range` + `distance` |
| 保持有序的插入位置 | `lower_bound` | `v.insert(it, value)` |
| 最后一个 `< value` 的元素（前驱） | `lower_bound` 前一位 | 需保证 `it != begin()` |
| 最后一个 `<= value` 的元素 | `upper_bound` 前一位 | 需保证 `it != begin()` |

### 1.7 完整示例

```cpp
#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    std::vector<int> v{10, 20, 30, 30, 30, 40, 50};

    std::cout << std::boolalpha;

    // 存在性
    std::cout << "binary_search(30): "
              << std::binary_search(v.begin(), v.end(), 30) << '\n';   // true

    // 第一个 >= 30 的位置
    std::cout << "lower_bound(30): "
              << (std::lower_bound(v.begin(), v.end(), 30) - v.begin()) << '\n';  // 2

    // 第一个 > 30 的位置
    std::cout << "upper_bound(30): "
              << (std::upper_bound(v.begin(), v.end(), 30) - v.begin()) << '\n';  // 5

    // 相等区间
    auto [beg, end] = std::equal_range(v.begin(), v.end(), 30);
    std::cout << "count(30): "
              << std::distance(beg, end) << '\n';                       // 3

    // 保持有序地插入 25
    v.insert(std::lower_bound(v.begin(), v.end(), 25), 25);
    for (int x : v) std::cout << x << ' ';   // 10 20 25 30 30 30 40 50
    std::cout << '\n';
}
```

输出：

```text
binary_search(30): true
lower_bound(30): 2
upper_bound(30): 5
count(30): 3
10 20 25 30 30 30 40 50
```

### 1.8 自定义比较器

四个函数都接受一个可选的比较器 `comp`，含义是“`comp(a, b)` 为真表示 `a` 应排在 `b` 前面”。比较器必须与排序时使用的顺序一致，并且满足严格弱序（不能用 `<=`）。

统一语义：

- `lower_bound(first, last, value, comp)`：返回第一个使 `comp(*it, value) == false` 的位置；
- `upper_bound(first, last, value, comp)`：返回第一个使 `comp(value, *it) == true` 的位置。

默认比较器是 `std::less<>`，代入后正好得到“第一个 `>= value`”和“第一个 `> value`”。

降序序列示例（`std::greater` 定义在 `<functional>`）：

```cpp
#include <functional>

std::vector<int> v{50, 40, 30, 30, 20, 10};   // 降序

auto lb = std::lower_bound(v.begin(), v.end(), 30, std::greater<int>());
// 指向第一个 30，索引 2（降序下即第一个 <= 30 的位置）

auto ub = std::upper_bound(v.begin(), v.end(), 30, std::greater<int>());
// 指向 20，索引 4（降序下即第一个 < 30 的位置）
```

自定义结构体：

```cpp
struct Player {
    std::string name;
    int score;
};

std::vector<Player> ps{
    {"A", 95}, {"B", 90}, {"C", 90}, {"D", 80}   // 按 score 降序
};

// 找第一个 score <= 90 的玩家
auto it = std::lower_bound(
    ps.begin(), ps.end(), 90,
    [](const Player& p, int s) { return p.score > s; });
// 指向 {"B", 90}
```

> 比较器写错的典型后果：排序用 `>`、二分用 `<`，或比较器不满足严格弱序——前者找不到结果，后者行为未定义。

### 1.9 `set` / `map` 的成员函数

对有序关联容器，优先用**成员函数**，不要对迭代器区间调用 `std::lower_bound`：

```cpp
#include <set>

std::set<int> s{10, 20, 30};

auto it = s.lower_bound(20);   // O(log n)：沿平衡树下行
if (it != s.end() && *it == 20) { /* 命中 */ }

// 能编译，但每次 ++ 都是链表式移动，整体 O(n)，不要这样写
// auto slow = std::lower_bound(s.begin(), s.end(), 20);
```

- `std::set` / `std::multiset`：`lower_bound`、`upper_bound`、`equal_range`、`count`、`find` 均为 `O(log n)`；
- `std::map` / `std::multimap`：成员函数按 **key** 比较，`m.lower_bound(key)` 返回指向首个 key 不小于 `key` 的 `pair<const Key, T>` 迭代器；
- `multimap` 上想统计某个 key 的所有值，用 `m.equal_range(key)` 最直接。

### 1.10 库函数 vs 手写二分

“在有序序列中找元素”这一类问题，直接用标准库：

- 边界不用自己推，减少 off-by-one；
- 复杂度有保证；
- 语义统一为“`lower_bound` + 判断”，可读性好。

需要手写的情形：

- 要二分的不是现成序列，而是**答案空间**（见第二部分）；
- 比较逻辑无法用“一个 `value` + 比较器”表达，例如二分求方程根、交互题；
- 需要在二分过程中维护额外结构，例如线段树 / 树状数组上二分；
- 教学或面试要求手写。

手写时只需守住一条：**每次循环区间必须严格缩小，且答案始终留在区间内**。第二部分的两个模板就是这条原则的直接结果。

---

## 第二部分：二分答案（Binary Search on Answer）

### 2.1 核心思想

当“直接算出答案”很困难，但“判断某个候选答案是否可行”很容易，并且这个判定关于候选值具有**单调性**时，可以对答案空间二分：每次取中点 `mid`，用 `check(mid)` 判断，然后丢弃不可能的那一半。

三个要素：

1. **答案范围** `[L, R]`：必须完整覆盖所有可能解；
2. **单调性**：候选值增大时，可行性只会单向变化（`false → true` 或 `true → false`）；
3. **判定函数** `check(x)`：能在可接受的代价内判断 `x` 是否可行，通常为 `O(n)`。

本质上，二分答案把**最优化问题**（求最大 / 最小的可行值）转化成了**判定问题**（`P(x)` 是否成立），再找谓词 `P(x)` 的真假分界点。

> 与第一部分的区别：二分查找的搜索对象是**已经存在的数组元素**；二分答案的搜索对象是**你自己划定的数值区间**，数组里往往根本没有这个值。

### 2.2 二分查找 vs 二分答案

| 维度 | 二分查找 | 二分答案 |
| :--- | :--- | :--- |
| 查找对象 | 有序序列中已存在的元素 | 抽象答案区间 `[L, R]` 中的数值 |
| 前提条件 | 序列有序 | 判定函数具有单调性 |
| 核心操作 | 比较 `a[mid]` 与 `target` | 调用 `check(mid)` 判断可行性 |
| 典型问题 | 查找元素、统计出现次数 | 最大值最小化、最小值最大化、最优可行解 |
| 代码来源 | 标准库 `std::lower_bound` 等 | 手写模板 |
| 复杂度 | `O(log n)` 次比较 | `O(log V)` 次 `check`，每次通常 `O(n)` |

其中 `V = R - L + 1` 表示答案区间 `[L, R]` 的长度。

### 2.3 整数二分的两套标准模板

约定：`check(mid) == true` 表示 `mid` 合法（可行）。整数二分最容易写错的是**中点取整方向**和**边界更新**，写反会导致死循环或漏解。

#### 模板一：求“最小的可行值”

适用：答案越大越容易可行（`P(x)` 形如 `false … false true … true`），例如求最小速度、最小长度、最小花费。

```cpp
int l = L, r = R;               // 答案一定落在 [L, R] 内
while (l < r) {
    int mid = l + (r - l) / 2;  // 向下取整
    if (check(mid)) {
        r = mid;                // mid 可行 → 答案在 [l, mid]
    } else {
        l = mid + 1;            // mid 不可行 → 答案在 [mid + 1, r]
    }
}
// 循环结束时 l == r，即最小可行值
```

不变量：若存在可行解，则最小可行解始终在 `[l, r]` 内。

#### 模板二：求“最大的可行值”

适用：答案越小越容易可行（`P(x)` 形如 `true … true false … false`），例如 P1873 求最高锯片高度、求最大容量。

```cpp
int l = L, r = R;
while (l < r) {
    int mid = l + (r - l + 1) / 2;  // 向上取整，+1 不能省
    if (check(mid)) {
        l = mid;                    // mid 可行 → 答案在 [mid, r]
    } else {
        r = mid - 1;                // mid 不可行 → 答案在 [l, mid - 1]
    }
}
// 循环结束时 l == r，即最大可行值
```

不变量：若存在可行解，则最大可行解始终在 `[l, r]` 内。

为什么模板二必须向上取整：当 `r == l + 1` 时，若 `mid` 向下取整则 `mid == l`；一旦 `check(l)` 为真，执行 `l = mid` 后 `l` 不变，区间永远不缩小，死循环。反过来，模板一若误用向上取整也会死循环（`r == l + 1` 时 `mid == r`，`check(r)` 为真则 `r` 不变）。

记忆口诀：

- **求最小**：`mid` 向下取整，可行就 `r = mid`，不可行就 `l = mid + 1`；
- **求最大**：`mid` 向上取整，可行就 `l = mid`，不可行就 `r = mid - 1`。

两个工程细节：

- 中点写成 `l + (r - l) / 2` 而不是 `(l + r) / 2`，避免 `l + r` 溢出 `int`；
- `>> 1` 对非负数是向下取整，但对负数在 C++20 之前是实现定义的，可移植代码请用除法。

### 2.4 如何设计 `check(mid)`

`check(mid)` 是二分答案的核心：给定候选答案 `mid`，判断它是否满足题目要求。设计步骤：

1. **固定语义**：`true` 表示“可行”还是“不可行”？全文统一，不要中途反转。
2. **验证单调性**：说明“`mid` 变大时可行性为什么只会朝一个方向变化”。说不出单调性，就不能用二分答案。
3. **划答案范围**：`L` 取最小可能值，`R` 取最大可能值；宁可放宽，不能漏解。
4. **估算代价**：`check` 一般是 `O(n)` 扫描，总复杂度 `O(n log V)`，其中 `V = R - L + 1` 是答案区间长度。
5. **手算边界**：至少代入 `L`、`R` 和几个中间值，确认 `check` 的方向和等号都没写错。

写 `check` 时的常用技巧：

- 能提前返回就提前返回（如累加和已达标立即 `return true`）；
- 累加、乘积开 `long long`，必要时用 `__int128`；
- 判定式里的等号按题意确定（“至少 `M`” 是 `>=`，“严格多于”是 `>`）。

### 2.5 实战：洛谷 P1873 砍树

**题目**：有 `N` 棵树，第 `i` 棵高 `a[i]`。设定锯片高度 `h`，第 `i` 棵树被砍下的木材为 `max(0, a[i] - h)`。要求总木材不少于 `M`，求**最大**的 `h`。

**分析**：

- 答案范围：`[0, max(a[i])]`——锯片高度不能为负，也不能超过最高的树；
- 单调性：`h` 越大，砍下的木材越少，`check(h)` 由 `true` 逐步变为 `false`；
- 因此是“求最大的可行值”，套用**模板二**。

**判定函数**：

```cpp
bool check(int h, int M, const std::vector<int>& a) {
    long long sum = 0;
    for (int x : a) {
        if (x > h) {
            sum += x - h;
            if (sum >= M) return true;  // 已达标，提前返回
        }
    }
    return sum >= M;
}
```

**溢出提醒**：`N` 可达 `10^6` 量级，最坏情况下累加和远超 `int` 上限，`sum` 必须用 `long long`（部分题目甚至需要 `__int128`）。

**完整代码**：

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

using ll = long long;

bool check(int h, int M, const std::vector<int>& a) {
    ll sum = 0;
    for (int x : a) {
        if (x > h) {
            sum += x - h;
            if (sum >= M) return true;
        }
    }
    return sum >= M;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, M;
    std::cin >> N >> M;

    std::vector<int> a(N);
    int max_h = 0;
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
        max_h = std::max(max_h, a[i]);
    }

    // 二分答案：求最大的可行锯片高度
    int l = 0, r = max_h;
    while (l < r) {
        int mid = l + (r - l + 1) / 2;  // 向上取整，防死循环
        if (check(mid, M, a)) {
            l = mid;                    // 可行，尝试更高的锯片
        } else {
            r = mid - 1;                // 木材不够，降低高度
        }
    }

    std::cout << l << '\n';
    return 0;
}
```

**示例**（自拟数据：4 棵树，需要 20 米木材）：

```text
输入：
4 20
4 42 40 26

输出：
31
```

验证：`h = 31` 时砍下 (42−31) + (40−31) = 11 + 9 = 20，恰好达标；`h = 32` 时只有 18，不够。

### 2.6 常见陷阱

| 陷阱 | 典型现象 | 正确做法 |
| :--- | :--- | :--- |
| 数据溢出 | 累加和、乘积超出 `int`，答案异常（偏小甚至为负） | 使用 `long long`，必要时 `__int128` |
| 死循环 | 程序卡在 `while (l < r)` 里 | “求最大”时 `mid` 必须向上取整 |
| 答案漏解 | 结果比正确答案小（或大） | 初始区间覆盖全部可能解，如 P1873 的右端取 `max(a[i])` |
| 模板选反 | 求出的不是想要的极值 | 先判断单调性：越大越可行用模板一，越小越可行用模板二 |
| `check` 边界错 | 只有边界值不对 | 手算 `mid = L`、`mid = R`，检查等号 |
| 无解未处理 | 返回一个根本不可行的值 | 先判 `check(R)`（或 `check(L)`），或设置哨兵 |
| 调试代码残留 | 洛谷上 RE / WA | 提交前注释掉 `freopen` 和调试输出 |

### 2.7 与暴力枚举的对比

| 对比项 | 暴力枚举 | 二分答案 |
| :--- | :--- | :--- |
| 做法 | 从 `L` 到 `R` 逐个尝试 | 每次排除一半区间 |
| 尝试次数 | `O(V)`，`V = 10^9` 时约 `10^9` 次 | `O(log V)`，约 30 次 |
| 单次代价 | `O(n)` 验证 | `O(n)` 验证 |
| 总复杂度 | `O(n · V)`，极易 TLE | `O(n log V)`，轻松通过 |
| 编码难度 | 简单，但可能超时 | 代码很短，但要理解单调性与边界 |

举例：`n = 10^5`、`V = 10^9`。暴力需要约 `10^14` 次基本操作；二分答案是 `10^5 × 30 = 3×10^6` 次，两者相差约 7 个数量级。

### 2.8 扩展：实数域上的二分（浮点模板）

当答案是实数（求方程根、最小化平均值等）时，套用整数模板会因精度问题出错，通常用**固定迭代次数**：

```cpp
double l = L, r = R;                  // 保证答案在 [L, R] 内
for (int iter = 0; iter < 80; ++iter) {
    double mid = (l + r) / 2;
    if (check(mid)) {
        r = mid;                      // 按单调性方向调整；此处表示“答案不超过 mid”
    } else {
        l = mid;
    }
}
return (l + r) / 2;
```

要点：

- 固定迭代次数比 `while (r - l > eps)` 更稳：不会因 `eps` 取太小而死循环，也不会因浮点误差提前退出；
- 一般 60 ~ 100 次足够（`2^-60 ≈ 8.7×10^-19`）；
- 答案范围要足够大：若 `[L, R]` 跨度为 `10^9`，迭代 60 次后区间长度约为 `10^-9`；
- 浮点 `check` 里尽量少用等号，避免精度问题。

## 小结

- **二分查找**：搜索对象是已有数组，优先用标准库；`lower_bound` 是四个函数的核心，`upper_bound` / `equal_range` 都能由它推导；
- **二分答案**：搜索对象是答案区间，必须手写；成败取决于单调性判断、答案范围是否完整，以及中点取整方向；
- **共同点**：每次排除一半，且永远不能把答案排除在区间外。写完二分后，用 `l`、`r` 相邻的边界情况自测一遍，能规避绝大多数 bug。

## 参考

- [cppreference：`std::binary_search`](https://en.cppreference.com/w/cpp/algorithm/binary_search)
- [cppreference：`std::lower_bound`](https://en.cppreference.com/w/cpp/algorithm/lower_bound)
- [cppreference：`std::upper_bound`](https://en.cppreference.com/w/cpp/algorithm/upper_bound)
- [cppreference：`std::equal_range`](https://en.cppreference.com/w/cpp/algorithm/equal_range)
- [洛谷 P1873 砍树](https://www.luogu.com.cn/problem/P1873)
