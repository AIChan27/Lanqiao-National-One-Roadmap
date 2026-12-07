# C++ 素数判断与筛法整理

> 环境：C++11（赛点 Dev-C++ 5.11 / CodeBlocks 20.03）。代码统一 `#include <bits/stdc++.h>` + `using namespace std;`。
>
> 从项目里的 [P1036.cpp](../Provincial-Competition/Stage-one/Program/P1036.cpp) 出发：第 1 节复盘这份 `isPrime` 为什么对、代价多大，第 2~7 节系统整理试除法、埃氏筛、线性筛、区间筛和大数判定，第 10 节给出 P1036 的原版与优化版。文中代码都在本地 `g++ -std=c++11` 编译验证过，关键函数与两个完整程序实际运行验证；标出的耗时是本机实测值（只作量级参考）。

## 目录

1. 从 P1036 说起：一份正确的 `isPrime`
2. 素数的定义与基本事实
3. 单个数判断：试除法
4. 批量判断：埃氏筛与线性筛
5. 区间筛
6. 64 位大数：Miller-Rabin
7. 顺带：质因数分解
8. 常见坑清单
9. 速查表
10. 完整代码：P1036
11. 小结
12. 参考

---

## 1. 从 P1036 说起：一份正确的 `isPrime`

### 1.1 题目

从 `n` 个数里任选 `k` 个求和，问有多少种选法的和是素数。`n ≤ 20`，`k < n`，`x_i ≤ 5 × 10^6`。

```text
输入：
4 3
3 7 12 19

输出：
1
```

（只有 `3 + 7 + 19 = 29` 是素数。）

### 1.2 你的 `isPrime`

```cpp
bool isPrime(int x)
{
    if (x <= 1)        // 0、1、负数都不是素数
        return false;
    if (x == 2)        // 2 是唯一的偶素数
        return true;
    if (x % 2 == 0)    // 其余偶数都是合数
        return false;
    for (int i = 3; i <= x / i; i += 2)   // 只试奇数因子，上界 √x
        if (x % i == 0)
            return false;
    return true;
}
```

### 1.3 为什么这几行是对的

1. **`x <= 1` 先挡住边界**。1 既不是素数也不是合数，0 和负数同理。
2. **`x == 2` 必须单独判**。如果先写 `x % 2 == 0` 再判 2，2 会被当成合数——顺序反了就是 WA。
3. **其余偶数直接判合数**，一步砍掉一半。
4. **从 3 开始、每次 `+2`**，只检查奇数因子，又砍掉一半。
5. **`i <= x / i` 是重点**。它等价于 `i² ≤ x`，但用除法不会像 `i * i` 那样在 `x` 接近 `INT_MAX` 时溢出。
6. **试到 √x 就够**。若 `x` 是合数，`x = a × b`（`a ≤ b`），必有 `a ≤ √x`；所以 √x 以内找不到因子，就一定是素数。

一个容易写错的边界：条件必须是 `<=`，不能是 `<`。比如 49：`i = 7` 时 `7 <= 49 / 7 = 7` 成立，会试到 7，返回合数；写成 `i < x / i` 就漏掉了 √x 这个因子，49 会被判成素数。

### 1.4 配套的 DFS

DFS 是组合枚举：`b[dep]` 存第 `dep` 个选的数，`start` 保证只往后选、不重复，循环上界 `n - (k - dep)` 保证后面还够选（剪枝）；到叶子时求和并调用 `isPrime`。完整写法见 10.1，DFS 本身的细节见 [dfs.md](dfs.md)。

### 1.5 实测：代码对，但代价在“每个叶子都重新试除”

在本机用你的 `Datain/P1036.datain`（`n = 20, k = 11`）实测：

| 方案 | 输出 | 耗时 |
| :--- | :---: | :---: |
| 原版（`freopen` + `cin`） | 54967 | 约 0.75 s |
| 去掉 I/O 的纯计算 | 54967 | 约 0.67 s |
| 极端情况：约 17 万个和都接近 `10^8` 且为素数 | — | 约 2.1 s |
| 改成“筛到最大可能和”，查询 O(1) | 54967 | 约 0.08 s（筛 5.2×10^7）+ 0.001 s |

组合数最多 `C(20,10) = 184756`，每个和都用试除法从 3 试到 √sum（最坏约 5000 次取模），乘起来就是 `10^8 ~ 10^9` 次取模——本题数据能过，但已经贴在时限边缘。`isPrime` 本身没有问题，优化方向是**别在每个叶子上重新试除**。

---

## 2. 素数的定义与基本事实

- **素数**：大于 1、且只有 1 和自身两个正因子的自然数；否则叫**合数**；
- **1 既不是素数也不是合数**；0 和负数也不是；
- **2 是唯一的偶素数**，其余偶数全是合数；
- 若 `x` 是合数，则存在素数 `p ≤ √x` 使 `p | x`；
- 素数计数 `π(N)`：`π(10^6) = 78498`，`π(10^7) = 664579`，`π(10^8) = 5761455`（后两个本地实测）。这些数可以用来估数组大小和复杂度；
- `int` 范围内最大的素数是 `2147483647`（即 `2^31 - 1`）。

---

## 3. 单个数判断：试除法

### 3.1 朴素写法

```cpp
bool isPrime(int x) {
    if (x <= 1) return false;
    for (int i = 2; i < x; ++i)
        if (x % i == 0) return false;
    return true;
}
```

最坏做 `x - 2` 次取模。`x = 10^9` 时就是 `10^9` 次，必然超时。它唯一的用途是理解定义。

### 3.2 只试到 √x

```cpp
bool isPrime(int x) {
    if (x <= 1) return false;
    for (int i = 2; i <= x / i; ++i)
        if (x % i == 0) return false;
    return true;
}
```

复杂度 `O(√x)`。`x = 10^9` 时约 3.2 万次，瞬间完成。

几种上界写法的对比：

| 写法 | 问题 |
| :--- | :--- |
| `i * i <= x` | `x` 接近 `INT_MAX` 时 `i * i` 溢出，行为未定义 |
| `i <= x / i` | **推荐**，无溢出 |
| `(long long)i * i <= x` | 也可以，多一次类型转换 |
| `i <= sqrt(x)` | 浮点误差可能少 1，需要 `sqrt(x) + 1` 再修，不推荐 |

### 3.3 跳过偶数（P1036 的写法）

```cpp
bool isPrime(int x) {
    if (x <= 1) return false;
    if (x == 2) return true;
    if (x % 2 == 0) return false;
    for (int i = 3; i <= x / i; i += 2)
        if (x % i == 0) return false;
    return true;
}
```

试除次数约为 `√x / 2`。这是性价比最高的一档：代码只多三行，速度快一倍。

### 3.4 再进一步：6k ± 1

大于 3 的素数一定形如 `6k ± 1`（因为 `6k`、`6k+2`、`6k+3`、`6k+4` 都能被 2 或 3 整除）。所以每 6 个数只需试 2 个：

```cpp
bool isPrime(int x) {
    if (x <= 1) return false;
    if (x % 2 == 0) return x == 2;
    if (x % 3 == 0) return x == 3;
    for (int i = 5; i <= x / i; i += 6)
        if (x % i == 0 || x % (i + 2) == 0) return false;
    return true;
}
```

试除次数约为 `√x / 3`。实测 0 ~ 10^6 与筛法逐一对照零差异，`2147483647` 判素正确。

### 3.5 适用范围

| `x` 的量级 | 试除法可行性 |
| :--- | :--- |
| `10^9` | 3 万次取模，随便过 |
| `10^12` | `√x = 10^6`，6k±1 约 33 万次，单次判断毫秒级 |
| `10^18` | `√x = 10^9`，不可行 → 用 Miller-Rabin（第 6 节） |

> 试除法只适合**单个数**或**少量数**。要判 `10^5` 个 `10^9` 以内的数，逐个试除就是 `3×10^9` 次，必须换筛法。

---

## 4. 批量判断：埃氏筛与线性筛

### 4.1 埃氏筛（Eratosthenes）

```cpp
// 返回 1..n 的合数标记表：isComp[i] == true 表示 i 是合数
vector<bool> buildCompositeTable(int n) {
    vector<bool> isComp(n + 1, false);
    isComp[0] = true;
    if (n >= 1) isComp[1] = true;

    for (int i = 2; (long long)i * i <= n; ++i) {
        if (isComp[i]) continue;
        for (long long j = (long long)i * i; j <= n; j += i)
            isComp[(size_t)j] = true;
    }
    return isComp;
}

// 需要素数列表就再扫一遍
vector<int> collectPrimes(const vector<bool>& isComp) {
    vector<int> primes;
    for (int i = 2; i < (int)isComp.size(); ++i)
        if (!isComp[i]) primes.push_back(i);
    return primes;
}
```

四个细节：

1. **内层从 `i * i` 开始**：比 `i * i` 小的 `i` 的倍数一定含更小的素因子，早被筛过了；
2. **`j` 用 `long long`**：`i * i` 在 `n` 接近 `int` 上限时会溢出；
3. **只对素数 `i` 执行内层**（`if (isComp[i]) continue;`）；
4. **`vector<bool>` 是按位存储**：`n = 10^8` 只占 12.5 MB；换成 `bool[]` 或 `vector<char>` 就是 100 MB。

复杂度 `O(n log log n)`。实测：`n = 10^8` 约 0.18 s；`n = 9.5×10^7` 约 0.17 s。

### 4.2 线性筛（欧拉筛）

```cpp
// 线性筛：返回 1..n 的所有素数
vector<int> linearSieve(int n) {
    vector<int> primes;
    vector<bool> isComp(n + 1, false);

    for (int i = 2; i <= n; ++i) {
        if (!isComp[i]) primes.push_back(i);
        for (int p : primes) {
            if ((long long)i * p > n) break;
            isComp[i * p] = true;      // p 是 i*p 的最小质因子
            if (i % p == 0) break;     // 关键：保证每个合数只被筛一次
        }
    }
    return primes;
}
```

- 每个合数只在“`p` 是它的最小质因子”时被筛一次，总复杂度 `O(n)`；
- 常数比埃氏筛大：`n = 10^8` 实测 214 ms，而埃氏筛 179 ms；
- 真正的价值是**顺手拿到最小质因子**：把 `isComp` 换成 `int lp[]`，就能在线性时间内求欧拉函数、约数个数等积性函数。

线性筛求最小质因子的写法：

```cpp
// 线性筛 + 最小质因子：lp[i] 是 i 的最小质因子
vector<int> linearSieveWithLp(int n, vector<int>& lp) {
    lp.assign(n + 1, 0);
    vector<int> primes;
    for (int i = 2; i <= n; ++i) {
        if (lp[i] == 0) { lp[i] = i; primes.push_back(i); }
        for (int p : primes) {
            if (p > lp[i] || (long long)i * p > n) break;
            lp[i * p] = p;
        }
    }
    return primes;
}
```

### 4.3 怎么选

| 需求 | 选择 |
| :--- | :--- |
| 只要 1 ~ n 的“是不是素数”表 | 埃氏筛，短且快 |
| 要最小质因子 / 欧拉函数 / 约数个数 | 线性筛 |
| `n ≤ 10^7` | 两者都行 |
| `n = 10^8` | 埃氏筛；注意 `vector<bool>` 12.5 MB |
| 多组测试点、范围相同 | 预处理一次，别每组重筛 |

---

## 5. 区间筛

求 `[L, R]` 内的素数，`R` 很大（`≤ 10^12`），但区间长度 `R - L` 不大（`≤ 10^6`）。

思路：`[L, R]` 里的合数 `x` 必有素因子 `≤ √x ≤ √R`。所以先筛出 `√R` 以内的小素数，再用它们把区间内的倍数划掉。

```cpp
// 返回 [L, R] 内所有素数
vector<long long> primesInRange(long long L, long long R) {
    if (L < 2) L = 2;                    // 0、1 不是素数
    vector<bool> isPrime(R - L + 1, true);

    int limit = (int)sqrt((double)R) + 1;
    vector<bool> smallComp(limit + 1, false);
    vector<int> small;
    for (int i = 2; i <= limit; ++i) {
        if (smallComp[i]) continue;
        small.push_back(i);
        for (long long j = (long long)i * i; j <= limit; j += i)
            smallComp[(size_t)j] = true;
    }

    for (int p : small) {
        long long start = max((long long)p * p, (L + p - 1) / p * p);  // 第一个 ≥ L 的 p 的倍数
        for (long long j = start; j <= R; j += p)
            isPrime[(size_t)(j - L)] = false;
    }

    vector<long long> res;
    for (long long x = L; x <= R; ++x)
        if (isPrime[(size_t)(x - L)]) res.push_back(x);
    return res;
}
```

注意：

- `start` 取 `max(p * p, ⌈L/p⌉ × p)`：小于 `p²` 的倍数已被更小的素数筛掉；
- 下标统一减 `L`，`vector` 只开 `R - L + 1`；
- `limit` 用 `sqrt(R) + 1`，避免浮点少算 1；
- `L = 1` 时要先把 `L` 调到 2。

实测 `[10^9, 10^9 + 20000]`：958 个素数，与逐个试除完全一致，前几个是：

```text
1000000007  1000000009  1000000021  1000000033  1000000087
```

---

## 6. 64 位大数：Miller-Rabin

`x` 到了 `10^18`，`√x = 10^9`，试除法不可行。这时用 Miller-Rabin：

- 把 `n - 1` 写成 `d × 2^s`（`d` 为奇数）；
- 对每个底数 `a`，算 `a^d mod n`，再连续平方 `s - 1` 次；
- 如果某一步得到 `n - 1`，这个底数通过；否则 `n` 一定是合数；
- 底数取 `{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}` 时，对 64 位整数是**确定性**的（不是概率算法）。

```cpp
using u64 = unsigned long long;

// 64 位乘法取模：不依赖 __int128，32 位编译器也能用（要求 m <= 1e18）
u64 mulMod(u64 a, u64 b, u64 m) {
    u64 res = 0;
    a %= m;
    while (b > 0) {
        if (b & 1) {
            res += a;
            if (res >= m) res -= m;
        }
        a <<= 1;
        if (a >= m) a -= m;
        b >>= 1;
    }
    return res;
}

u64 powMod(u64 a, u64 e, u64 m) {
    u64 r = 1 % m;
    a %= m;
    while (e > 0) {
        if (e & 1) r = mulMod(r, a, m);
        a = mulMod(a, a, m);
        e >>= 1;
    }
    return r;
}

bool isPrime64(u64 n) {
    if (n < 2) return false;
    // 先试除小素数：既处理小 n，又加速
    for (u64 p : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {
        if (n % p == 0) return n == p;
    }

    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }

    for (u64 a : {2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL}) {
        u64 x = powMod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mulMod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}
```

要点：

- **乘法会溢出**：`a * b` 最大到 `10^36`，必须用 `__int128` 或上面的二进制乘法。如果编译器是 32 位的（例如 Dev-C++ 5.11 默认自带的 TDM-GCC），`__int128` 会编译失败，所以这里用二进制乘法；
- 二进制乘法要求 `m ≤ 10^18`（`a <<= 1` 不会溢出 64 位）；
- 先试除 2 ~ 37，`n` 很小时直接返回，`n` 很大时能快速排除；
- 实测：`10^6` 以内与筛法逐一对照零差异；`2^61 - 1`、`10^18 + 9` 判素正确；两个大素数之积判合；`10^18` 附近连续 1001 个数约 9 ms。

> 如果只要判“一个数”，Miller-Rabin 够用；如果要判 `10^6` 个 `10^9` 以内的数，还是筛法。

---

## 7. 顺带：质因数分解

```cpp
// 返回 {质因子, 指数} 列表，x >= 1
vector<pair<long long, int>> factorize(long long x) {
    vector<pair<long long, int>> res;
    for (long long p = 2; p <= x / p; p += (p == 2 ? 1 : 2)) {
        if (x % p != 0) continue;
        int cnt = 0;
        while (x % p == 0) { x /= p; ++cnt; }
        res.push_back({p, cnt});
    }
    if (x > 1) res.push_back({x, 1});   // 剩下的一定是素数
    return res;
}
```

- 循环条件 `p <= x / p` 里的 `x` 在变（边除边小），所以会提前结束；
- 最后剩下的 `x > 1` 本身就是一个质因子；
- 复杂度 `O(√x)`，`x ≤ 10^12` 可行；
- 例：`360 = 2^3 × 3^2 × 5`；`factorize(1)` 返回空表。

---

## 8. 常见坑清单

| 坑 | 后果 | 正确做法 |
| :--- | :--- | :--- |
| 忘判 0 / 1 | 把 1 当素数 | 先 `if (x <= 1) return false;` |
| 先判偶数、后判 2 | 2 被误判成合数 | `x == 2` 放在 `x % 2 == 0` 前面 |
| `i * i <= x` 溢出 | `x` 接近 `INT_MAX` 时死循环 / 乱判 | 用 `i <= x / i` |
| 上界写成 `i < x / i` | 漏掉 √x 这个因子（49 判成素数） | 必须 `<=` |
| 用 `sqrt(x)` 当上界 | 浮点少 1，完全平方数漏判 | 用 `i <= x / i`，或 `sqrt(x) + 1` |
| 筛法数组只开 n | `isComp[n]` 越界 | 开 `n + 1`，并处理 `n = 0/1` |
| 埃氏筛内层 `j` 用 `int` | `i * i` 溢出 | `long long j`，或 `j` 从 `i` 开始 |
| 用 `bool[]` 筛 `10^8` | 100 MB，容易 MLE | `vector<bool>`（12.5 MB） |
| 多组数据反复重筛 | 每组都花一次 `O(n log log n)` | 预处理一次，全局复用 |
| 试除法判 `10^5` 个数 | `10^5 × √10^9` 次取模，TLE | 换成筛法 |
| Miller-Rabin 底数不够 | 大合数被误判成素数 | 64 位用 12 个固定底数 |
| 大数乘法直接 `a * b` | 溢出，判素结果随机 | `__int128` 或二进制乘法 |
| 32 位编译器用 `__int128` | 编译错误 | 用本文的二进制 `mulMod` |
| `factorize` 把 1 当质因子 | 输出多一个 1 | 循环从 2 开始，`x = 1` 返回空 |

---

## 9. 速查表

| 场景 | 方法 | 复杂度 | 内存 |
| :--- | :--- | :--- | :--- |
| 单个数 `x ≤ 10^9` | 试除（跳过偶数 / 6k±1） | `O(√x)` | O(1) |
| 单个数 `x ≤ 10^12` | 6k±1 试除 | 约 `√x / 3` 次取模 | O(1) |
| `1 ~ n` 全判断，`n ≤ 10^7` | 埃氏筛 / 线性筛 | `O(n log log n)` / `O(n)` | `n / 8` |
| `1 ~ 10^8` 全判断 | 埃氏筛 + `vector<bool>` | 实测约 0.18 s | 12.5 MB |
| 需要最小质因子 / 欧拉函数 | 线性筛 | `O(n)` | 约 `5n` 字节 |
| `[L, R]` 素数，`R ≤ 10^12` 且 `R-L ≤ 10^6` | 区间筛 | `O((R-L) log log R + √R log log R)` | `(R-L)/8` |
| 单个数 `x ≤ 10^18` | Miller-Rabin | `O(log^3 n)` | O(1) |
| 质因数分解 `x ≤ 10^12` | 试除到 √x | `O(√x)` | O(1) |

---

## 10. 完整代码：P1036

### 10.1 原版（清理掉 `freopen`）

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 26;
int a[MAXN], b[MAXN], n, k, ans = 0;

int sum_array() {
    int sum = 0;
    for (int i = 1; i <= k; i++) sum += b[i];
    return sum;
}

bool isPrime(int x) {
    if (x <= 1) return false;
    if (x == 2) return true;
    if (x % 2 == 0) return false;
    for (int i = 3; i <= x / i; i += 2)
        if (x % i == 0) return false;
    return true;
}

void dfs(int dep, int start) {
    if (dep == k + 1) {
        if (isPrime(sum_array())) ++ans;
        return;
    }
    for (int i = start + 1; i <= n - (k - dep); i++) {
        b[dep] = a[i];
        dfs(dep + 1, i);
    }
}

int main() {
#ifdef LOCAL
    freopen("../Datain/P1036.datain", "r", stdin);
#endif
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];
    dfs(1, 0);
    cout << ans << "\n";
    return 0;
}
```

### 10.2 优化版：先把所有可能和筛出来

`n ≤ 20`、`x_i ≤ 5×10^6`、`k ≤ 19`，所以和不超过 `9.5×10^7`。直接开一个到最大可能和的筛表，DFS 叶子处 O(1) 查询：

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 26;
int a[MAXN], b[MAXN], n, k, ans = 0;

void dfs(int dep, int start, const vector<bool>& isComp) {
    if (dep == k + 1) {
        int sum = 0;
        for (int i = 1; i <= k; i++) sum += b[i];
        if (!isComp[sum]) ++ans;          // O(1) 查询
        return;
    }
    for (int i = start + 1; i <= n - (k - dep); i++) {
        b[dep] = a[i];
        dfs(dep + 1, i, isComp);
    }
}

int main() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i];

    // 最大可能和 = 最大的 k 个数之和，作为筛的上界
    vector<int> tmp(a + 1, a + n + 1);
    sort(tmp.begin(), tmp.end());
    int maxSum = 0;
    for (int i = 0; i < k; i++) maxSum += tmp[tmp.size() - 1 - i];

    vector<bool> isComp(maxSum + 1, false);
    isComp[0] = true;
    if (maxSum >= 1) isComp[1] = true;
    for (int i = 2; (long long)i * i <= maxSum; ++i) {
        if (isComp[i]) continue;
        for (long long j = (long long)i * i; j <= maxSum; j += i)
            isComp[(size_t)j] = true;
    }

    dfs(1, 0, isComp);
    cout << ans << "\n";
    return 0;
}
```

### 10.3 几种写法对比（本机实测，`Datain/P1036.datain`，n=20、k=11）

| 方案 | 输出 | 本题数据耗时 | 说明 |
| :--- | :---: | :---: | :--- |
| 原版试除 | 54967 | 约 0.67 s | 每个叶子都从 3 试到 √sum |
| 6k±1 试除 | 54967 | 约 0.56 s | 常数小一点，但叶子多、早退多，提升有限 |
| 预筛 `10^4` 内小素数，只用素数试除 | 54967 | 约 0.09 s | 1229 个素数代替约 5000 个奇数 |
| 筛到最大可能和 | 54967 | 约 0.08 s（上界 9.5×10^7 时约 0.17 s） | 查询 O(1)，内存 12 MB |

结论：**本题试除法能 AC，但建议改成筛法**——多写十几行，从“卡时限”变成“稳过”。如果不想开 `10^8` 的数组，就预筛 `√maxSum` 以内的小素数，用素数去试除，也是数量级的优化。

### 10.4 样例与自测

```text
输入：
4 3
3 7 12 19

输出：
1
```

```text
输入（你的本地数据，前两行）：
20 11
4965871 4919461 4873051 ...
输出：
54967
```

### 10.5 提交前检查

- `freopen` 关掉了吗（建议 `#ifdef LOCAL`）；
- `isPrime` 里 `x == 2` 是否在偶数判断之前；
- 试除上界是不是 `i <= x / i`；
- 用筛法时数组是否开到 `maxSum + 1`、`0` 和 `1` 是否标记；
- `ans` 用 `int` 够不够（本题 `C(20,10) = 184756`，够）。

---

## 11. 小结

- **单个数判断**：试除到 √x；跳过偶数，或 6k±1；上界写 `i <= x / i`，别写 `i * i`。
- **`x == 2` 必须单独判**，否则会被偶数分支误杀。
- **多个数判断**：埃氏筛 `O(n log log n)`，线性筛 `O(n)`；只要布尔表用埃氏，要最小质因子用线性。
- **内存**：`vector<bool>` 按位存，`10^8` 只要 12.5 MB；`bool[]` 是 100 MB。
- **区间筛**：`R` 大、区间小时，用 `√R` 内的小素数去划区间。
- **`10^18` 级别**：Miller-Rabin + 12 个固定底数；乘法用二进制乘法或 `__int128`（注意 32 位编译器）。
- **P1036 的教训**：`isPrime` 写得再对，也架不住 `18 万 × 5000` 次取模；批量查询就该预处理。

## 12. 参考

- [洛谷 P1036 选数](https://www.luogu.com.cn/problem/P1036)
- [OI Wiki：素数](https://oi-wiki.org/math/number-theory/prime/)
- [OI Wiki：筛法](https://oi-wiki.org/math/number-theory/sieve/)
- [项目内 P1036 代码](../Provincial-Competition/Stage-one/Program/P1036.cpp)
