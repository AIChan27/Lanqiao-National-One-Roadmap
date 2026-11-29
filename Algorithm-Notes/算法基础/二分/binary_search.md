# C++ 二分查找库函数用法整理

## 目录
1. 前提：序列必须有序
2. `std::binary_search`
3. `std::lower_bound`
4. `std::upper_bound`
5. `std::equal_range`
6. 如何选择
7. 完整示例
8. 自定义比较器
9. `set` / `map` 的成员函数
10. 库函数 vs 手写

---

## 1. 前提：序列必须有序

标准库二分查找函数不会自动排序。  
如果序列无序，结果未定义。

```cpp
std::vector<int> v{3, 1, 4, 1, 5};
// std::binary_search(v.begin(), v.end(), 4); // 错误！结果未定义
std::sort(v.begin(), v.end());
std::binary_search(v.begin(), v.end(), 4);     // 正确
```

这些函数都作用于前闭后开范围 `[first, last)`。

---

## 2. `std::binary_search`

只判断元素是否存在，返回 `bool`。

```cpp
bool exists = std::binary_search(v.begin(), v.end(), 30);
```

不关心位置，不返回迭代器。

---

## 3. `std::lower_bound`

返回第一个**不小于**目标值的位置。

默认升序下，即第一个 `>= value` 的位置。

```cpp
std::vector<int> v{10, 20, 30, 30, 30, 40};

auto it = std::lower_bound(v.begin(), v.end(), 30);
// it 指向第一个 30，索引为 2
```

如果所有元素都小于目标值，返回 `last`。

常见用途：
- 查找元素首次出现位置；
- 获取安全插入位置；
- 与 `upper_bound` 配合统计相等元素个数。

---

## 4. `std::upper_bound`

返回第一个**严格大于**目标值的位置。

```cpp
auto it = std::upper_bound(v.begin(), v.end(), 30);
// 在上面的 v 中，it 指向 40，索引为 5
```

---

## 5. `std::equal_range`

一次性返回相等元素的完整范围，类型为 `pair<迭代器, 迭代器>`。

```cpp
auto [beg, end] = std::equal_range(v.begin(), v.end(), 30);

int count = std::distance(beg, end); // 3
// [beg, end) 内全是 30
```

---

## 6. 如何选择

| 需求 | 应使用的函数 |
|---|---|
| 只想知道在不在 | `binary_search` |
| 找第一个 `>=` 目标值的位置 | `lower_bound` |
| 找第一个 `>` 目标值的位置 | `upper_bound` |
| 拿到所有等于目标值的范围 | `equal_range` |
| 获取目标值首次出现索引 | `lower_bound` + 距离计算 |
| 统计目标值出现次数 | `upper_bound - lower_bound` |

---

## 7. 完整示例

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v{10, 20, 30, 30, 30, 40, 50};

    // 存在性
    std::cout << std::boolalpha
              << std::binary_search(v.begin(), v.end(), 30)
              << '\n'; // true

    // 第一个 >= 30 的位置
    auto lb = std::lower_bound(v.begin(), v.end(), 30);
    std::cout << "lower_bound index: "
              << (lb - v.begin()) << '\n'; // 2

    // 第一个 > 30 的位置
    auto ub = std::upper_bound(v.begin(), v.end(), 30);
    std::cout << "upper_bound index: "
              << (ub - v.begin()) << '\n'; // 5

    // 相等范围
    auto [beg, end] = std::equal_range(v.begin(), v.end(), 30);
    std::cout << "count of 30: "
              << std::distance(beg, end) << '\n'; // 3

    // 安全插入，保持有序
    v.insert(std::lower_bound(v.begin(), v.end(), 25), 25);
}
```

---

## 8. 自定义比较器

所有二分查找函数都支持自定义比较器。  
以 `lower_bound` 为例：

```cpp
std::vector<int> v{50, 40, 30, 30, 20, 10};

auto it = std::lower_bound(
    v.begin(), v.end(), 30, std::greater<int>());
// 降序序列中，返回第一个 <= 30 的位置
```

比较器语义：`lower_bound` 返回第一个使 `comp(*it, value)` 为 `false` 的位置。

---

## 9. `set` / `map` 的成员函数

对于 `std::set`、`std::map`，优先使用成员函数：

```cpp
std::set<int> s{10, 20, 30};
auto it = s.lower_bound(20); // 使用 set 自己的 lower_bound
```

成员函数通常比通用 `std::lower_bound` 更高效。

---

## 10. 库函数 vs 手写

大多数情况下直接使用标准库函数，不需要手写二分查找。

需要手写的典型场景：
- 比较逻辑非常特殊，标准库函数难以表达；
- 在非标准数据结构上实现二分；
- 教学或面试要求。

常规业务代码优先使用 `std::lower_bound` / `std::upper_bound`。

二分答案（Binary Search on Answer）
核心思想：当直接求解答案很困难，但判断某个候选答案是否“合法”很容易时，我们可以二分枚举答案，用 check(mid) 验证单调性，从而快速逼近最优解。

1. 二分查找 vs 二分答案：到底区别在哪？
维度	二分查找（Binary Search）	二分答案（Binary Search on Answer）
查找对象	已经存在的数组元素	一个抽象的数值范围（如锯片高度、速度、长度）
前提条件	数组有序	答案区间具有单调性（即：答案越大/越小，越容易/越难满足条件）
核心逻辑	if (a[mid] == target) 或 a[mid] > target	自己手写 check(mid) 函数，判断该答案是否可行
常见问题	找某个数、统计频次	求最大值的最小值、求最小值的最大值、求满足条件的最优解
2. 整数二分的两种标准模板
整数二分最容易写错的就是边界更新和中点取整，导致死循环或漏掉答案。请牢记以下两套模板（以 check(mid) 返回 true 表示 mid 合法为例）：

模板一：求“最小的满足条件的值”（左边界，mid 向下取整）
适用场景：答案越大越容易满足条件（如：最小速度、最小长度、最小花费）。

cpp
int l = 0, r = MAX_VAL; // 答案范围的左右端点
while (l < r) {
    int mid = (l + r) >> 1; // 等价于 (l + r) / 2，向下取整
    if (check(mid)) {
        r = mid;            // mid 可行，尝试更小的值
    } else {
        l = mid + 1;        // mid 不可行，必须往大的找
    }
}
// 循环结束后 l == r，即为答案
return l;
模板二：求“最大的满足条件的值”（右边界，mid 向上取整）
适用场景：答案越小越容易满足条件（如 P1873 求最高锯片高度、最大容量）。

cpp
int l = 0, r = MAX_VAL;
while (l < r) {
    int mid = (l + r + 1) >> 1; // 注意 +1，向上取整，防止死循环
    if (check(mid)) {
        l = mid;                // mid 可行，尝试更大的值
    } else {
        r = mid - 1;            // mid 不可行，必须往小的找
    }
}
// 循环结束后 l == r，即为答案
return l;
记忆口诀：

“找最小”用 mid = (l+r)/2，可行就 r = mid，不行就 l = mid + 1；

“找最大”用 mid = (l+r+1)/2，可行就 l = mid，不行就 r = mid - 1。

3. 如何设计 check(mid) 函数？
这是二分答案的核心。check(mid) 的任务是：给定一个候选答案 mid，判断它是否满足题目要求。

以经典例题 洛谷 P1873 砍树 为例：

题目：有 
N
N 棵树，高度为 
a
i
a 
i
​
 ，需要砍到至少 
M
M 米木材。求锯片最高可以设置的高度。

答案区间：[0, max(a[i])]。

单调性：锯片高度越高，砍下的木材越少。

check 函数设计：

cpp
bool check(int h, int M, vector<int>& a) {
    long long sum = 0; // 注意防溢出
    for (int x : a) {
        if (x > h) sum += (x - h);
    }
    return sum >= M;
}
4. 完整实战模板：P1873 砍树
cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;

bool check(int h, int M, const vector<int>& a) {
    ll sum = 0;
    for (int x : a) {
        if (x > h) sum += (x - h);
    }
    return sum >= M;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<int> a(N);
    int max_h = 0;
    for (int i = 0; i < N; i++) {
        cin >> a[i];
        max_h = max(max_h, a[i]);
    }

    // 二分答案：求“最大的满足条件的锯片高度”
    int l = 0, r = max_h;
    while (l < r) {
        int mid = l + (r - l + 1) / 2; // 向上取整，防死循环
        if (check(mid, M, a)) {
            l = mid;       // 高度可行，尝试更高
        } else {
            r = mid - 1;   // 高度太高，木材不够，降低高度
        }
    }

    cout << l << "\n";
    return 0;
}
5. 二分答案的常见陷阱
数据溢出：累加和极大时，务必使用 long long。

死循环：在“找最大”的模板中，mid 必须向上取整（+1），否则当 l 和 r 相邻时，区间无法缩小。

漏解：初始化时，右端点必须取最大可能值。

check 逻辑错误：手算几个边界情况（如 mid=0 或 mid=max_h）验证。

freopen 未注释：提交前切记注释掉，防 RE。