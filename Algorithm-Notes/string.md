# C++ `std::string` 用法整理

> 环境：C++11（蓝桥杯赛点 Dev-C++ 5.11 / CodeBlocks 20.03 只到 C++11；文中完整程序与关键片段都在本地 `g++ -std=c++11` 编译、运行验证过）
>
> 本文只讲 `<string>` 头文件本身：构造、访问、修改、查找、转换、输入输出。排序、二分等算法函数见 [sort.md](sort.md)、[binary_search.md](binary_search.md)。

## 目录

1. 头文件与基本概念
2. 构造与赋值
3. 访问与遍历
4. 容量管理
5. 修改内容
6. 查找：`find` 家族
7. 子串与比较
8. 数值互转
9. 字符分类与大小写
10. 配合算法函数
11. 输入输出
12. 分割与拼接
13. 常见坑与效率
14. 用法速查表
15. 完整示例
16. 赛点提醒：C++11 之后才有的东西
17. 小结
18. 参考

---

## 1. 头文件与基本概念

```cpp
#include <string>
```

`std::string` 本质是 `std::basic_string<char>` 的别名，是一个**自己管理内存的可变长字符串**。它有三个相关的头文件，别用混：

| 头文件 | 提供 | 典型函数 |
| :--- | :--- | :--- |
| `<string>` | C++ 的 `std::string` | `substr`、`find`、`stoi`、`to_string` |
| `<cstring>` | C 风格字符串函数 | `strlen`、`strcmp`、`strcpy`、`memset` |
| `<cctype>` | 单字符分类与转换 | `isdigit`、`isalpha`、`tolower`、`toupper` |

用 `std::string` 时**不需要**再写 `strlen` / `strcpy` / `strcmp`，也不用手动维护 `'\0'`。三件事要先记住：

- 长度：`s.size()`（等价 `s.length()`），返回**无符号**的 `std::size_t`，O(1)；
- 下标：`0 ~ s.size() - 1`，越界不报错（`operator[]`）或抛异常（`at`）；
- 失败标记：`std::string::npos`，即 `std::size_t(-1)`，在 64 位上是 `18446744073709551615`。

`npos` 是 `size_t` 的最大值，所以判断“没找到”必须写成：

```cpp
std::string s = "abc";

if (s.find("x") == std::string::npos) { /* 没找到 */ }
```

### 1.1 与 `char[]` 怎么选

| 维度 | `std::string` | `char[]` / `char*` |
| :--- | :--- | :--- |
| 长度 | 可变长 | 定长，必须预留足够空间 |
| 求长度 | `s.size()`，O(1) | `strlen(s)`，O(n) |
| 比较 | `s1 == s2`、`s1 < s2` | `strcmp(s1, s2) == 0` |
| 赋值 | `s = "abc"` | `strcpy`，注意容量 |
| 拼接 | `s += "x"`，自动扩容 | `strcat`，越界是静默的内存破坏 |
| 作函数参数 | 值传递 / 引用都可以 | 退化成指针，长度得另传 |

结论：**默认用 `std::string`**。只有在题目已经给了定长字符数组、且要压常数时才考虑 `char[]`。本仓库的题目规模（`10^6` 级）用 `std::string` 完全够。

### 1.2 与 `char` 数组互转

```cpp
#include <cstring>
#include <string>

char buf[100] = "hello";

std::string a = buf;              // 从 C 字符串构造：到 '\0' 为止
std::string b(buf, 5);            // 指定长度，可包含 '\0'
std::string c("literal");         // 字符串字面量

const char* p = a.c_str();        // std::string → C 字符串（只读）
std::strcpy(buf, a.c_str());      // 回写 char[]，必须确认 buf 放得下
```

C++11 起 `std::string` 保证**连续存储**，所以 `&s[0]` 可以直接当 `char*` 用（空串时 `&s[0]` 也有效，C++11 起 `s[s.size()]` 是可读的 `'\0'`）。

---

## 2. 构造与赋值

```cpp
std::string s1;                              // 空串
std::string s2 = "hello";                    // 拷贝初始化
std::string s3("hello");                     // 直接初始化
std::string s4(5, 'a');                      // "aaaaa"：count 个字符
std::string s5(s2, 1, 3);                    // "ell"：从下标 1 起取 3 个
std::string s6(s2.begin(), s2.begin() + 3);  // "hel"：迭代器区间
std::string s7(3, 'x');                      // "xxx"
```

参数顺序是 `(个数, 字符)`，写反成 `s('a', 5)` 会编译失败。

赋值与重新赋值：

```cpp
std::string s;
std::string other = "0123456789";

s = "abc";                              // 直接赋值
s = 'd';                                // 单个字符也可以（赋值运算符重载了 char）
s.assign("abcdef", 3);                  // 取 C 字符串前 3 个："abc"
s.assign(4, '#');                       // "####"
s.assign(other);                        // 整串拷贝
s.assign(other, 2, 3);                  // 取 other 从下标 2 起的 3 个字符："234"
s.assign(other.begin(), other.end());   // 迭代器区间
```

两个容易踩的构造 / 赋值坑：

```cpp
// 1) 没有 char → string 的隐式转换
// std::string s = 'a';               // 编译错误
std::string s(1, 'a');                // 正确

// 2) assign 的 "指针 + 个数" 与 "串 + 起点 + 个数" 是两个不同重载
std::string t;
t.assign("abcdef", 3);                // "abc"：从指针起 3 个
t.assign(std::string("abcdef"), 2, 3); // "cde"：从下标 2 起 3 个
// t.assign("abcdef", 2, 3);          // 会先隐式构造 string 再取子串，也得到 "cde"，但容易看错
```

---

## 3. 访问与遍历

```cpp
std::string s = "Hello";

char c1 = s[0];              // 'H'：不检查越界，越界是 UB
char c2 = s.at(1);           // 'e'：越界抛 std::out_of_range
char c3 = s.front();         // 'H'（C++11）
char c4 = s.back();          // 'o'（C++11）

const char* p = s.c_str();   // 以 '\0' 结尾的 C 字符串
const char* q = s.data();    // C++11 起同样以 '\0' 结尾
```

几个边界细节：

- `operator[]` 不做任何检查，写错了读到的就是别处的值（可能“看起来能过”一半测试点）；
- C++11 起 `s[s.size()]` 合法，返回 `'\0'` 的引用，**只能读不能写**；空串的 `s[0]` 因此也是合法的 `'\0'`；
- 空串上调用 `front()` / `back()` 是 UB，先判 `!s.empty()`；
- `c_str()` / `data()` 拿到的指针在字符串**被修改后立即失效**，不要存起来跨修改使用。

遍历的四种写法：

```cpp
std::string s = "abc";
for (std::size_t i = 0; i < s.size(); ++i) std::cout << s[i];   // 下标
for (char c : s) std::cout << c;                                // 只读（C++11）
for (char& c : s) c = 'x';                                      // 引用才能修改
for (char c : s) { c = 'x'; }                                   // 改的是副本，s 不变
```

`s.size()` 是 `std::size_t`：写 `for (int i = 0; i < s.size(); ++i)` 会触发 `-Wsign-compare` 警告。习惯上写成 `int n = static_cast<int>(s.size());` 再用 `i < n`，或者直接全程用 `std::size_t`。

---

## 4. 容量管理

| 函数 | 作用 | 说明 |
| :--- | :--- | :--- |
| `size()` / `length()` | 字符个数 | 两者完全等价，C++11 起保证 O(1) |
| `empty()` | 是否为空 | 比 `s.size() == 0` 可读 |
| `capacity()` | 当前容量 | 不重新分配时最多能装多少字符 |
| `reserve(n)` | 预分配至少 `n` 个 | 只改容量，不改内容、不改 `size()` |
| `resize(n)` | 把长度改成 `n` | 变长部分填 `'\0'`；`resize(n, c)` 填 `c` |
| `clear()` | 清空 | `size()` 变 0，**容量不变** |
| `shrink_to_fit()` | 请求收缩容量 | 只是请求，实现可以不理会（C++11） |
| `max_size()` | 理论最大长度 | 竞赛里基本不用 |

```cpp
std::string s = "ab";
s.reserve(100);        // size 仍是 2，只是不会再频繁扩容
s.resize(5);           // size 变 5，后 3 个字符是 '\0'
s.resize(8, 'x');      // 后 3 个填 'x'
s.clear();             // size 变 0，capacity 不变
```

`resize(n)` 填的是 `'\0'`，所以 `cout << s` 看不出内容，但 `printf("%s", s.c_str())` 会在第一个 `'\0'` 处截断——这正好说明“`std::string` 允许含 `'\0'`，长度以 `size()` 为准”。

---

## 5. 修改内容

### 5.1 追加

```cpp
std::string s = "ab";
std::string t = "jk";

s += 'c';                       // "abc"
s += "de";                      // "abcde"
s.push_back('f');               // "abcdef"（C++11）
s.append("gh");                 // "abcdefgh"
s.append(2, 'i');               // "abcdefghii"：个数在前，字符在后
s.append(t.begin(), t.end());   // 追加另一个串的区间
s.pop_back();                   // 删掉最后一个字符（C++11），空串上 UB
```

`+=` 的均摊复杂度是 O(1)（不够就扩容），而 `s = s + c` 每次都要复制整串，是 O(n)。**循环里拼接只写 `+=`。**

### 5.2 插入

```cpp
std::string s = "abc";
s.insert(1, "XY");          // 在下标 1 前插入："aXYbc"
s.insert(0, 3, '#');        // 头部插入 3 个 '#'："###aXYbc"
s.insert(s.begin(), '^');   // 迭代器版本："^###aXYbc"，返回新字符的位置
```

- `insert` 的 `pos` 不能大于 `size()`，否则抛 `std::out_of_range`；
- 头部插入是 O(n)，在循环里反复 `insert(0, ...)` 会退化成 O(n²)。要大量前置拼接时，先 append 到临时串、最后统一拼接或 `reverse`。

### 5.3 删除

```cpp
std::string s = "abcdef";
s.erase(1, 2);                          // 从下标 1 起删 2 个 → "adef"

s = "abcdef";
s.erase(2);                             // 从下标 2 删到结尾 → "ab"

s = "abcdef";
auto it = s.erase(s.begin());           // 删第一个，返回下一个位置的迭代器（指向 'b'）→ "bcdef"

s = "abcdef";
s.erase(s.begin() + 1, s.end() - 1);    // 删中间一段 → "af"

s.clear();                              // 全清
```

`erase` 本身是 O(n)（后面的字符要整体前移）。**在循环里逐个 `erase` 是 O(n²)**，要“筛掉某些字符”请新建字符串 `+=`（见 13.2）。

### 5.4 替换

```cpp
std::string s = "abcdef";
s.replace(1, 3, "XY");                       // 下标 1 起 3 个换成 "XY"："aXYef"
s.replace(s.begin(), s.begin() + 3, "1234"); // 区间版本："1234ef"
s.replace(0, 0, ">>");                       // 长度为 0 时相当于"在下标 0 处插入"：">>1234ef"
```

`replace(pos, count, ...)` 的 `count` 超过剩余长度时会被**截到末尾**（不会抛异常），`pos > size()` 才抛 `out_of_range`。

替换全部出现：

```cpp
std::string s = "banana";
std::size_t pos = 0;
while ((pos = s.find('a', pos)) != std::string::npos) {
    s.replace(pos, 1, "oo");
    pos += 2;                           // 前进"替换后"的长度，否则替换串里含 'a' 会死循环
}
// s = "boonoonoo"
```

### 5.5 交换

```cpp
std::string a = "left", b = "right";
a.swap(b);        // 标准保证 O(1)：只交换内部指针和长度
std::swap(a, b);  // 等价
```

---

## 6. 查找：`find` 家族

### 6.1 六个查找函数

| 函数 | 语义 | 找不到时 |
| :--- | :--- | :--- |
| `find(str, pos)` / `find(c, pos)` | 从 `pos` 起**从左往右**找第一次出现 | `npos` |
| `rfind(str, pos)` / `rfind(c, pos)` | 从 `pos` 起**从右往左**找最后一次出现 | `npos` |
| `find_first_of(set, pos)` | 找**任意一个**出现在 `set` 中的字符 | `npos` |
| `find_last_of(set, pos)` | 反向找任意一个 `set` 中的字符 | `npos` |
| `find_first_not_of(set, pos)` | 找第一个**不在** `set` 中的字符 | `npos` |
| `find_last_not_of(set, pos)` | 反向找第一个不在 `set` 中的字符 | `npos` |

`pos` 默认 0（`rfind` 默认 `npos`，即从末尾开始）；`pos > size()` 时 `find` 直接返回 `npos`。

```cpp
std::string s = "Hello World";

s.find("World");     // 6
s.find('o');         // 4：第一个 'o'
s.find('o', 5);      // 7：从下标 5 开始找
s.rfind('o');        // 7：最后一个 'o'
s.find("xyz");       // std::string::npos
```

判断命中：

```cpp
std::string s = "Hello World";

if (s.find("World") != std::string::npos) { /* 命中 */ }

// 能跑但不推荐：把 size_t 和 -1 比较，靠的是 -1 转成同值的 npos
// if (s.find("World") != -1) { ... }
```

### 6.2 `find` 与 `find_first_of` 的区别

这是最容易混的一对：`find` 找的是**整段子串**，`find_first_of` 找的是**字符集合里的任意一个字符**。

```cpp
std::string s = "hello";
s.find("lo");            // 3：子串 "lo" 出现在下标 3
s.find_first_of("lo");   // 2：'l' 和 'o' 里先出现的是下标 2 的 'l'
```

所以 `find_first_of` 常用来“找第一个元音 / 标点 / 分隔符”，`find` 才是常规的子串查找。

### 6.3 统计出现次数

```cpp
std::string text = "abcabcabcab";
std::string pat  = "abc";

int cnt = 0;
std::size_t pos = 0;
while ((pos = text.find(pat, pos)) != std::string::npos) {
    ++cnt;
    pos += pat.size();     // 不重叠计数 → 3
    // pos += 1;           // 重叠计数：pat 有自重叠（如 "aba"）时结果会不同
}
```

要点：

- 匹配成功后**必须让 `pos` 前进**，否则死循环；
- `pat` 为空串时 `find` 永远返回当前 `pos`，循环不会结束——先判 `pat.empty()`；
- `find` 是朴素匹配，最坏 O(n·m)。`10^6` 级长串匹配要用 KMP 或字符串哈希（见后续笔记）。

### 6.4 前缀 / 后缀 / 包含

```cpp
std::string s = "main.cpp";

bool has = s.find(".cpp") != std::string::npos;                    // 包含
bool pre = s.compare(0, 4, "main") == 0;                           // 前缀
bool suf = s.size() >= 4 && s.compare(s.size() - 4, 4, ".cpp") == 0; // 后缀
```

后缀判断一定要先写 `s.size() >= 4`：否则 `s.size() - 4` 在短串上会**无符号下溢**成天文数字，`compare` 抛 `out_of_range` 直接 RE。

---

## 7. 子串与比较

### 7.1 `substr`

```cpp
std::string s = "Hello World";
s.substr(0, 5);     // "Hello"
s.substr(6);        // "World"：省略 count 表示到结尾
s.substr(6, 100);   // "World"：count 超长只截到末尾
s.substr(11);       // ""：pos == size() 合法
// s.substr(12);    // 抛 std::out_of_range：pos > size()
```

`substr` 每次都**拷贝**出新字符串。循环里写 `s = s.substr(1)` 就是 O(n²)，想“从某处开始处理”应该用下标变量移动。

### 7.2 `compare` 与关系运算符

```cpp
std::string a = "abc", b = "abd";
a.compare(b);      // 负数
a.compare("abc");  // 0
b.compare(a);      // 正数
a < b;             // true：关系运算符更常用
a == "abc";        // true
```

- 返回值只有**符号**有意义（标准只保证 `<0`、`==0`、`>0`，libstdc++ 上正好是 `-1`/`0`/`1`）；
- 字典序规则：从左往右逐字符比较，第一个不同的字符决定大小；一个是另一个的前缀时，短的更小（`"ab" < "abc"`）；空串最小；
- 标准规定按 `unsigned char` 值比较，所以 ASCII 就是普通字典序；中文等非 ASCII 字符按 UTF-8 **字节序**比较，不是拼音序，也不是简繁规则；
- 比较某一段时用 `compare(pos, len, other)`：

```cpp
std::string date = "2026-11-30";
date.compare(0, 4, "2026") == 0;   // 年份
date.compare(5, 2, "11") == 0;     // 月份
```

---

## 8. 数值互转

### 8.1 `stoi` 家族（C++11，声明在 `<string>`）

| 函数 | 返回类型 |
| :--- | :--- |
| `std::stoi` | `int` |
| `std::stol` | `long` |
| `std::stoll` | `long long` |
| `std::stoul` | `unsigned long` |
| `std::stoull` | `unsigned long long` |
| `std::stof` | `float` |
| `std::stod` | `double` |
| `std::stold` | `long double` |

```cpp
int a = std::stoi("123");                      // 123
int b = std::stoi("123abc");                   // 123：遇到非数字就停，不报错
int c = std::stoi("  -42");                    // -42：跳过前导空白
int d = std::stoi("ff", nullptr, 16);          // 255：第三个参数指定进制（2 ~ 36）

std::size_t pos = 0;
int e = std::stoi("12abc", &pos);              // e = 12，pos = 2（第一个没转换的字符下标）

long long f = std::stoll("9223372036854775807");
```

必须知道的三点：

1. **`pos` 是出参**，给出“转换到哪里停下”，解析 `"100px"` 这类带单位的输入很方便；
2. 一个字符都没转换（如 `"abc"`）抛 `std::invalid_argument`；超出返回类型范围抛 `std::out_of_range`。**不写 `try/catch` 就是运行时错误**，竞赛里要么保证数据合法，要么自己先判范围；
3. `stoi("2147483648")` 不会悄悄给错值，而是抛异常。数据可能超 `int` 就用 `stoll`。

### 8.2 `to_string`（C++11）

```cpp
std::to_string(123);          // "123"
std::to_string(-45);          // "-45"
std::to_string(123LL);        // "123"
std::to_string(3.14159265);   // "3.141593"  ← 只有 6 位小数（等效 printf("%f")）
std::to_string(0.1 + 0.2);    // "0.300000"  ← 不是 "0.3"
```

- 浮点版本固定 6 位小数，**不要**用它输出小数答案；小数输出用 `printf("%.2f", x)` 或 `std::cout << std::fixed << std::setprecision(2)`；
- 整数版本没有精度问题，常见的用途是把数字直接拼进结果串：`std::to_string(x) + "/" + std::to_string(y)`。

### 8.3 进制转换

正向（字符串 → 数值）直接用 `stoi` 的进制参数：

```cpp
int hex = std::stoi("1f", nullptr, 16);   // 31
int bin = std::stoi("1010", nullptr, 2);  // 10
```

反向（数值 → 字符串）在 C++11 里没有标准函数（`std::to_chars` 是 C++17），手写一个：

```cpp
#include <algorithm>   // std::reverse
#include <string>

// base 取 2 ~ 36，输出用大写字母表示 10 ~ 35
std::string fromDec(long long x, int base) {
    if (x == 0) return "0";
    bool neg = x < 0;
    // 用无符号数取绝对值，避免 x == LLONG_MIN 时 -x 溢出
    unsigned long long n = neg ? 0ULL - static_cast<unsigned long long>(x)
                               : static_cast<unsigned long long>(x);
    std::string res;
    while (n > 0) {
        int d = static_cast<int>(n % base);
        res.push_back(static_cast<char>(d < 10 ? '0' + d : 'A' + d - 10));
        n /= base;
    }
    if (neg) res.push_back('-');
    std::reverse(res.begin(), res.end());
    return res;
}
```

```text
fromDec(255, 16) = "FF"      fromDec(10, 2) = "1010"
fromDec(0, 2)    = "0"       fromDec(-10, 8) = "-12"
```

---

## 9. 字符分类与大小写

`<cctype>` 里的函数都作用于**单个字符**：

| 函数 | 作用 |
| :--- | :--- |
| `std::isdigit(c)` | 是否 `'0' ~ '9'` |
| `std::isalpha(c)` | 是否字母 |
| `std::isalnum(c)` | 字母或数字 |
| `std::isspace(c)` | 空白（空格、`'\t'`、`'\n'`、`'\r'` 等） |
| `std::isupper(c)` / `std::islower(c)` | 大写 / 小写字母 |
| `std::toupper(c)` / `std::tolower(c)` | 转大写 / 转小写（非字母原样返回） |

```cpp
std::string s = "Hello, 2026!";
int digits = 0;
for (char& c : s) {
    if (std::isdigit(static_cast<unsigned char>(c))) ++digits;
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
}
// s = "hello, 2026!"，digits = 4
```

三个必须注意的点：

- **参数要转 `unsigned char`**：`char` 在 x86 上是有符号的，把值域 128~255 的字节（例如中文 UTF-8 的字节）直接传进去是 UB；`std::tolower` 同理；
- 返回值是 `int`（0 或非 0），不是 `bool`；
- 只转换字母，`toupper('1')` 原样返回 `'1'`。确定是字母时也可以手写 `c - 'a' + 'A'`，省一次函数调用。

---

## 10. 配合算法函数

```cpp
#include <algorithm>
#include <string>

std::string s = "banana";
std::sort(s.begin(), s.end());        // "aaabnn"：按字符升序（详见 sort.md）
std::reverse(s.begin(), s.end());     // "nnbaaa"

// 去重：unique 只能去掉“相邻”的重复，必须先排序
std::sort(s.begin(), s.end());        // "aaabnn"
s.erase(std::unique(s.begin(), s.end()), s.end());   // "abn"

// 统计某个字符出现次数
std::string word = "hello";
int cntL = static_cast<int>(std::count(word.begin(), word.end(), 'l'));   // 2

// 统计每个字母（26 个小写字母用桶最快）
int bucket[26] = {0};
for (char c : word) ++bucket[c - 'a'];
```

- `std::unique` 返回去重后的新末尾，**必须配合 `erase`** 才是真删除；
- 对 `"abacbc"` 直接用 `unique` 是无效的（没有相邻重复），结果仍是 `"abacbc"`；
- 桶计数要求字符确实在 `'a' ~ 'z'`，否则下标越界。

回文判断：

```cpp
std::string s = "abcba";
std::string t = s;
std::reverse(t.begin(), t.end());
bool isPal = (t == s);

// 或者双指针，省一次拷贝
bool isPal2 = true;
for (std::size_t i = 0, j = s.size(); i + 1 < j; ++i, --j) {
    if (s[i] != s[j - 1]) { isPal2 = false; break; }
}
```

统一大小写（`std::transform`）：

```cpp
std::string s = "MiXeD";
std::transform(s.begin(), s.end(), s.begin(),
               [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
// s = "mixed"
```

区间删除字符（不用 `erase`，一次 O(n)）：

```cpp
std::string s = "a b c";
std::string out;
out.reserve(s.size());
for (char c : s) {
    if (c != ' ') out += c;
}
s.swap(out);        // 相当于“循环 erase”的线性版：s = "abc"
```

**排序是字典序，不是数值序**——这一点在字符串题里极容易翻车：

```cpp
#include <algorithm>
#include <string>
#include <vector>

std::vector<std::string> v{"9", "10", "100", "2"};
std::sort(v.begin(), v.end());          // 10 100 2 9  ← 字典序，"9" 排最后
// 要按数值排序：先比长度，长度相同再比字典序
std::sort(v.begin(), v.end(), [](const std::string& x, const std::string& y) {
    if (x.size() != y.size()) return x.size() < y.size();
    return x < y;
});                                     // 2 9 10 100
```

---

## 11. 输入输出

### 11.1 `cin >> s` 与 `getline`

```cpp
std::string s;
std::cin >> s;               // 读一个“单词”：遇到空白（空格 / 换行 / 制表）就停
std::getline(std::cin, s);   // 读一整行：包含空格，不含结尾换行符
std::getline(std::cin, s, ',');  // 读到 ',' 为止，分隔符被丢弃、不存进 s
```

- `cin >> s` **读不到空格**，题目输入是“一整行带空格的字符串”时必须用 `getline`；
- `getline` 会把行内空格原样保存，适合大模拟题按行处理；
- 读入长度以 `10^6` 计也没问题，配 `std::ios::sync_with_stdio(false)` 后足够快。

### 11.2 混用 `cin >>` 与 `getline` 的经典坑

```cpp
int n;
std::cin >> n;                 // 输入 "3\n"
std::string line;
std::getline(std::cin, line);  // line 是空串！'\n' 还留在缓冲区里
```

三种修法（三选一）：

```cpp
std::string line;

std::cin.ignore();                          // 1) 吃掉 1 个字符（这里是 '\n'）
std::cin.ignore(1000000, '\n');             // 2) 一直吃到行尾，更稳
std::getline(std::cin >> std::ws, line);    // 3) std::ws 跳过行首所有空白后再读
```

`std::ws` 会顺手把**行首空格**也吃掉。如果题目要求按原下标定位（比如统计某个词第一次出现的下标），**不能用它**，否则位置整体偏移。

### 11.3 读到文件末尾

```cpp
std::string line;
while (std::getline(std::cin, line)) { /* 处理每一行 */ }

std::string token;
while (std::cin >> token) { /* 处理每个单词 */ }
```

输入流可以直接当循环条件：遇到 EOF 时流为假，循环自然结束。题目不给行数 / 个数的输入就靠这个。

### 11.4 输出

```cpp
#include <cstdio>
#include <iostream>
#include <string>

std::string s = "hello";
std::cout << s << '\n';           // 推荐：直接输出整个 string
std::printf("%s\n", s.c_str());   // printf 只认 C 字符串
std::printf("%c\n", s[0]);        // 单个字符
std::puts(s.c_str());             // 自动补换行
```

- `printf("%s", s)` 是错的（`%s` 要 `const char*`，不是 `std::string`）。不开 `-Wall` 时编译器往往只给一条警告，错误要到运行时才露出乱码，必须写 `.c_str()`；
- `std::endl` 每次都 flush，输出量大时用 `'\n'`；
- `sync_with_stdio(false)` 之后**不要**再混用 `scanf` / `printf`，否则顺序和内容都可能乱。

### 11.5 换行符

Windows 的文本文件用 `\r\n` 换行。如果数据按原始字节读进来，`getline` 只按 `'\n'` 切分，会把 `'\r'` 留在行尾：

```cpp
std::string line;
std::getline(std::cin, line);
if (!line.empty() && line.back() == '\r') line.pop_back();   // C++11
```

按行比较、或用行尾字符做判断的题目，这一行能救命。多行读入时也可以在每行统一调用一次。

---

## 12. 分割与拼接

### 12.1 `stringstream`

```cpp
#include <sstream>
#include <string>
#include <vector>

// 1) 按空白切分，顺便累加
std::istringstream iss("10 20 30");
int sum = 0, x;
while (iss >> x) sum += x;              // 60

// 2) 按指定字符切分（空字段会保留）
std::istringstream csv("a,b,,c");
std::string tok;
while (std::getline(csv, tok, ',')) {
    // 依次得到 "a"、"b"、""、"c"，共 4 段
}

// 3) 数量未知的一行数字读进数组
std::string line = "5 1 4 1 5";
std::istringstream nums(line);
std::vector<int> v;
int t;
while (nums >> t) v.push_back(t);

// 4) 高效拼接（大模拟里比反复用 + 拼接更可控）
std::ostringstream oss;
for (int i = 1; i <= 5; ++i) oss << i << ',';
std::string out = oss.str();            // "1,2,3,4,5,"
```

- `getline(iss, tok, ',')` 与空白无关，空字段保留；而 `>>` 会自动跳过空白，空字段被吞掉；
- `stringstream` 有构造 / 析构开销，百万次级别的循环里别用；
- 复用同一个流之前要 `ss.clear(); ss.str("");`（`clear` 清状态，`str("")` 清内容）；
- `oss.str()` 返回拷贝，放在循环里反复调用是 O(n²)。

### 12.2 手写 `split`

只按一个固定字符切分、数据量不大时，`find` + `substr` 的写法更直接：

```cpp
#include <string>
#include <vector>

std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> res;
    std::size_t start = 0;
    while (true) {
        std::size_t pos = s.find(sep, start);
        if (pos == std::string::npos) {
            res.push_back(s.substr(start));
            break;
        }
        res.push_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    return res;
}
```

```text
split("a,b,,c", ',') → ["a", "b", "", "c"]   共 4 段（空字段保留）
split("no-sep", ',') → ["no-sep"]            共 1 段
```

---

## 13. 常见坑与效率

### 13.1 坑位清单

| 坑 | 现象 | 正确做法 |
| :--- | :--- | :--- |
| `s.size() - 1` 无符号下溢 | 空串时得到 `1.8e19`，循环越界 / RE | 先判 `!s.empty()`，或 `int n = static_cast<int>(s.size())` |
| 循环里 `s = s + c` | 每次都整串复制，`10^5` 就 TLE | `s += c`，均摊 O(1) |
| 循环里 `s.erase(...)` | O(n²) | 新建串 `+=`，最后 `swap` 回去 |
| 循环里 `s = s.substr(1)` | O(n²) | 用下标变量移动起点，不真的删 |
| `s[i]` 越界 | 不报错，读到垃圾值，部分测试点莫名 WA | 用 `s.at(i)` 调试，或检查边界 |
| 空串上 `front()` / `back()` / `pop_back()` | UB | 先判 `!s.empty()` |
| `printf("%s", s)` | 不开 `-Wall` 时只有一条警告，运行时输出乱码 | `s.c_str()` |
| `"a" + "b"` | 两个指针相加，编译错误 | `std::string("a") + "b"` |
| `std::string s = 'a';` | 编译错误（无隐式转换） | `std::string(1, 'a')` |
| `find` 匹配空串 | 死循环 | 先判 `pat.empty()` |
| `stoi` 溢出 / 非法 | 未捕获异常 → RE | 先判长度范围，或 `try/catch` |
| `find` 的返回值存进 `int` | `npos` 截断成 `-1`，靠实现行为 | 用 `std::size_t` 接收，与 `npos` 比较 |
| 缓存 `c_str()` 指针 | 字符串修改后指针悬空 | 每次输出时现取 |
| 字符串排序当数值排序 | `"9" > "10"`，顺序错误 | 先比长度，再比字典序（见 10 节） |
| `resize(n)` 后 `printf("%s")` | 在 `'\0'` 处截断 | 用 `resize(n, ' ')`，或直接 `cout << s` |
| `cin >> n` 后直接 `getline` | 读到空行 | `cin.ignore()` 或两次 `getline`（见 11.2） |

### 13.2 效率

- `+=` 均摊 O(1)；`operator+` 每次新建对象，链式 `a + b + c` 会产生多个临时串；
- 大模拟里确定长度上界就 `reserve`，避免反复扩容；
- `substr`、`erase`、`insert`、`replace` 在**中间位置**都是 O(n)；只有首尾操作才便宜；
- `size()` 是 O(1)，不用“缓存”它来省时间（除了避免 `int` / `size_t` 比较警告）；
- 输出整串用 `cout << s`，不要逐字符 `cout << s[i]`（每个字符都有格式化的开销）；
- `std::string` 对象约 32 字节（libstdc++），15 个字符以内走 SSO 不分配堆，所以小串频繁拷贝问题不大；一旦超过就要堆分配，这时才需要关心拷贝次数。

---

## 14. 用法速查表

### 14.1 成员函数总表

| 分类 | 函数 | 作用 |
| :--- | :--- | :--- |
| 构造 | `string()`、`string(n, c)`、`string(s, pos, len)`、`string(first, last)` | 空串 / n 个 c / 子串 / 迭代器区间 |
| 长度 | `size()`、`length()`、`empty()` | 字符个数、是否为空 |
| 容量 | `capacity()`、`reserve(n)`、`resize(n, c)`、`clear()`、`shrink_to_fit()` | 预分配、改长度、清空 |
| 访问 | `operator[]`、`at(i)`、`front()`、`back()`、`data()`、`c_str()` | 下标 / 带检查访问 / 首尾 / C 字符串 |
| 修改 | `+=`、`append`、`push_back`、`pop_back`、`insert`、`erase`、`replace`、`assign`、`swap` | 追加、插入、删除、替换、赋值、交换 |
| 查找 | `find`、`rfind`、`find_first_of`、`find_last_of`、`find_first_not_of`、`find_last_not_of` | 子串 / 字符集合查找 |
| 子串 | `substr(pos, len)` | 取一段拷贝 |
| 比较 | `compare`、`==`、`!=`、`<`、`<=`、`>`、`>=` | 字典序比较 |
| 迭代器 | `begin` / `end`、`rbegin` / `rend`、`cbegin` / `cend` | 配合算法函数 |
| 转换 | `std::stoi` 家族、`std::to_string`、`std::getline`、`std::hash` | 数值互转、读入、哈希 |

### 14.2 场景速查

| 需求 | 写法 |
| :--- | :--- |
| 读一整行（含空格） | `std::getline(std::cin, s);` |
| 读一个单词 | `std::cin >> s;` |
| 全部转小写 | 范围 for + `std::tolower`（见 9 节） |
| 判断包含子串 | `s.find(t) != std::string::npos` |
| 判断前缀 | `s.compare(0, p.size(), p) == 0` |
| 判断后缀 | `s.size() >= p.size() && s.compare(s.size() - p.size(), p.size(), p) == 0` |
| 统计子串出现次数 | `find` 循环 + `pos += pat.size()` |
| 替换全部出现 | `find` + `replace` 循环，`pos += 替换后长度` |
| 删除所有某字符 | 新建串 `+=`，再 `swap` |
| 取子串 | `s.substr(pos, len)` |
| 数字转字符串 | `std::to_string(x)` |
| 字符串转数字 | `std::stoi(s)` / `std::stoll(s)` / `std::stod(s)` |
| 任意进制转十进制 | `std::stoi(s, nullptr, base)` |
| 十进制转任意进制 | 手写 `fromDec`（见 8.3） |
| 按空白切分 | `istringstream` + `>>` |
| 按单字符切分 | `getline(iss, tok, sep)` 或手写 `split` |
| 字符排序 | `std::sort(s.begin(), s.end());` |
| 字符去重 | 先 `sort`，再 `unique` + `erase` |
| 反转 | `std::reverse(s.begin(), s.end());` |
| 判断回文 | 反转后比较，或双指针 |
| 统计某个字符 | `std::count(s.begin(), s.end(), c)` 或 26 桶 |
| 输出到 `printf` | `std::printf("%s", s.c_str());` |

---

## 15. 完整示例

```cpp
#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

using std::string;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // 1. 构造
    string s = "Hello World";
    string rep(5, 'a');                       // 5 个 'a'
    string part(s, 6, 5);                     // 从下标 6 起取 5 个
    string viaIt(s.begin() + 6, s.end());     // 迭代器区间
    std::cout << "构造: " << s << '|' << rep << '|' << part << '|' << viaIt << '\n';

    // 2. 容量与访问
    std::cout << "容量: " << s.size() << ' ' << s.length() << ' ' << s.empty()
              << " front=" << s.front() << " back=" << s.back()
              << " s[0]=" << s[0] << " 哨兵=" << int(s[s.size()]) << '\n';

    // 3. 查找
    std::cout << "查找: find=" << s.find("World")
              << " find_o=" << s.find('o')
              << " rfind_o=" << s.rfind('o')
              << " first_of=" << s.find_first_of("aeiou")
              << " last_of=" << s.find_last_of("aeiou")
              << " 找不到=" << (s.find("xyz") == string::npos) << '\n';

    // 4. 子串与比较
    std::cout << "子串: " << s.substr(0, 5) << ' ' << s.substr(6)
              << " compare=" << s.compare("Hello World")
              << " 小于=" << (s < "Hello Zorld") << '\n';

    // 5. 修改
    string m = s;
    m.insert(5, ",");           // Hello, World
    m.insert(0, 1, '*');        // *Hello, World
    m.replace(0, 1, "#");       // #Hello, World
    m.erase(0, 1);              // Hello, World
    m.append("!");
    m.push_back('?');
    m.pop_back();
    std::cout << "修改: " << m << '\n';

    // 6. 大小写转换
    string w = "Hello";
    for (char& c : w) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    std::cout << "小写: " << w << '\n';

    // 7. 排序、去重、反转
    string d = "banana";
    std::sort(d.begin(), d.end());
    std::cout << "排序: " << d;
    d.erase(std::unique(d.begin(), d.end()), d.end());
    std::cout << " 去重: " << d;
    std::reverse(d.begin(), d.end());
    std::cout << " 反转: " << d << '\n';

    // 8. 数值互转
    int x = std::stoi("123abc");
    long long y = std::stoll("9000000000");
    std::cout << "互转: " << x << ' ' << y << ' '
              << std::to_string(x) + "/" + std::to_string(y) << ' '
              << std::to_string(3.14159265) << '\n';

    // 9. stringstream 分割
    std::istringstream iss("10 20 30");
    int sum = 0, v;
    while (iss >> v) sum += v;
    std::cout << "空白分隔: sum=" << sum;

    std::istringstream csv("a,b,,c");
    string tok;
    std::cout << " 逗号分隔:";
    while (std::getline(csv, tok, ',')) std::cout << '[' << tok << ']';
    std::cout << '\n';

    // 10. 统计子串出现次数与前缀/后缀
    string text = "abcabcabcab";
    int cnt = 0;
    std::size_t pos = 0;
    while ((pos = text.find("abc", pos)) != string::npos) {
        ++cnt;
        pos += 3;                      // 不重叠；要统计重叠改成 pos += 1
    }
    bool prefix = text.compare(0, 3, "abc") == 0;
    bool suffix = text.size() >= 2 && text.compare(text.size() - 2, 2, "ab") == 0;
    std::cout << "计数: " << cnt << " 前缀=" << prefix << " 后缀=" << suffix << '\n';

    return 0;
}
```

输出：

```text
构造: Hello World|aaaaa|World|World
容量: 11 11 0 front=H back=d s[0]=H 哨兵=0
查找: find=6 find_o=4 rfind_o=7 first_of=1 last_of=7 找不到=1
子串: Hello World compare=0 小于=1
修改: Hello, World!
小写: hello
排序: aaabnn 去重: abn 反转: nba
互转: 123 9000000000 123/9000000000 3.141593
空白分隔: sum=60 逗号分隔:[a][b][][c]
计数: 3 前缀=1 后缀=1
```

几点对照说明：

- `find_first_of("aeiou")` 得 1（`'e'`），`find_last_of("aeiou")` 得 7（`'o'`），和 `find('o')` 得 4 是两个不同的东西；
- `s[s.size()]` 是合法的 `'\0'`，输出成 `0`；
- `std::to_string(3.14159265)` 只有 6 位小数，印证了 8.2 的提醒；
- 逗号切分里 `a,b,,c` 得到 4 段，中间的 `[]` 是空字段，空字段被保留。

---

## 16. 赛点提醒：C++11 之后才有的东西

赛点编译器是 Dev-C++ 5.11 / CodeBlocks 20.03，标准到 **C++11**。下面这些写法在本机能过、在考场编译失败：

| 写法 | 引入版本 | 替代方案 |
| :--- | :--- | :--- |
| `std::string_view` | C++17 | 传 `const std::string&`，或 `const char*` + 长度 |
| `"abc"s` 字面量 | C++14 | `std::string("abc")` |
| `s.starts_with(p)` / `s.ends_with(p)` | C++20 | `s.compare(0, p.size(), p) == 0` / 后缀 `compare` |
| `s.contains(t)` | C++23 | `s.find(t) != std::string::npos` |
| `std::quoted(s)` | C++14 | 手写转义 |
| `std::to_chars` / `std::from_chars` | C++17 | `std::to_string` / `std::stoi` |
| `auto [a, b] = ...`（结构化绑定） | C++17 | 分开声明两个变量 |
| `char* p = s.data();` | C++17 | C++11 里 `data()` 返回 `const char*`，要可写用 `&s[0]` |

怎么确认当前标准：

```cpp
std::cout << __cplusplus << '\n';   // C++11 是 201103L，C++17 是 201703L
```

本仓库的建议：把 `.vscode/tasks.json` 的编译参数改成 `-std=c++11 -O2 -Wall -Wextra`，让本机编译器提前拦住越界写法；比赛前再用 Dev-C++ 5.11 完整编译一遍。

---

## 17. 小结

- **默认用 `std::string`**，不要手写 `strlen` / `strcpy`；长度用 `size()`，失败标记用 `npos`，“没找到”必须和 `npos` 比；
- **读输入先分清三件事**：读单词用 `>>`、读整行用 `getline`、两者混用要先清缓冲区；CRLF 数据记得去掉行尾 `'\r'`；
- **查找只有六个函数**：`find` / `rfind` 找子串，四个 `*_of` 找字符集合；循环 `find` 时 `pos` 必须前进；
- **拼接用 `+=`**，中间位置的 `insert` / `erase` / `replace` 都是 O(n)，循环里做这些操作就是 O(n²)；
- **字符串比较是字典序**，`"9" > "10"`；按数值比要先比长度；
- **`find_first_of` ≠ `find`**，**`size()` 是无符号**，**`stoi` 溢出会抛异常**——这三条是最常见的 WA / RE 来源。

## 18. 参考

- [cppreference：`std::basic_string`](https://en.cppreference.com/w/cpp/string/basic_string)
- [cppreference：`basic_string::find`](https://en.cppreference.com/w/cpp/string/basic_string/find)
- [cppreference：`basic_string::substr`](https://en.cppreference.com/w/cpp/string/basic_string/substr)
- [cppreference：`basic_string::compare`](https://en.cppreference.com/w/cpp/string/basic_string/compare)
- [cppreference：`std::stoi` 家族](https://en.cppreference.com/w/cpp/string/basic_string/stol)
- [cppreference：`std::to_string`](https://en.cppreference.com/w/cpp/string/basic_string/to_string)
- [cppreference：`std::getline`](https://en.cppreference.com/w/cpp/string/basic_string/getline)
- [cppreference：`<cctype>`](https://en.cppreference.com/w/cpp/header/cctype)
- [cppreference：`std::basic_stringstream`](https://en.cppreference.com/w/cpp/io/basic_stringstream)
