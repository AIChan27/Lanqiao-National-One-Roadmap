// ============================================================
// 模板：排序 + 自定义比较（sort_cmp）
// 模板题：P1093 奖学金 / P1104 生日 / P1012 拼数
// 用途：多关键字排序、结构体排序、字符串拼接排序
//
// 模板 = 核心写法 + 自测数据 + 3 个坑；不是题解，考场上只取核心那一段。
// 约定：测试输出的标签一律用英文（避免 Windows 控制台 UTF-8 / GBK 乱码），
//       中文只写在注释里，不影响程序输出。
//
// 3 个坑：
//   1) cmp 必须严格弱序：相等必须 return false，不能写 <= / >=
//   2) 多关键字：先比第一关键字，相等再比下一关键字，最后兜底
//   3) sort 不稳定：要求相等元素保持原序，用 stable_sort
//
// 自测：g++ -std=c++11 -O2 sort_cmp.cpp -o sort_cmp && ./sort_cmp
// 期望输出见文件末尾注释
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Student
{
    string name;
    int score;
    int id;

    // 写法 A：成员 operator<（sort 默认调用它）

    bool operator<(const Student &O) const
    {
        // 分数降序
        if (score != O.score)
            return score > O.score;
        // id 升序
        if (id != O.id)
            return id < O.id;
        // 姓名升序
        return name < O.name;
    }
};

// 写法 B：独立 cmp 函数（多关键字通用；参数用 const& 避免拷贝）
bool cmpStudent(const Student &a, const Student &b)
{
    // 分数降序
    if (a.score != b.score)
        return a.score > b.score;
    // id 升序
    if (a.id != b.id)
        return a.id < b.id;
    // 姓名升序
    return a.name < b.name;
}

// 写法 C：字符串拼接比较（拼成最大数：a+b > b+a）
bool cmpConcat(const string &a,const string &b)
{
    return a+b>b+a;
}

void printStudents(const vector<Student> &v)
{
    for (const auto &s : v)
        cout << s.name << ' ' << s.score << ' ' << s.id << '\n';
}

int main()
{
    // 1) 基本升序 / 降序
    vector<int> v{3, 1, 4, 1, 5};
    sort(v.begin(), v.end());
    cout << "1) asc:";
    for (int x : v)
        cout << ' ' << x;
    cout << '\n';

    sort(v.begin(), v.end(), greater<int>());
    cout << "   desc:";
    for (int x : v)
        cout << ' ' << x;
    cout << '\n';

    // 2) 结构体 + operator<
    vector<Student> st{{"Tom", 90, 2}, {"Amy", 95, 1}, {"Bob", 90, 3}};
    sort(st.begin(), st.end());
    cout << "2) operator<:\n";
    printStudents(st);

    // 3) 结构体 + 独立 cmp
    sort(st.begin(), st.end(), cmpStudent);
    cout << "3) cmpStudent:\n";
    printStudents(st);

    // 4) 字符串拼接排序（P1012 拼数）
    vector<string> nums{"9", "10", "100", "2"};
    sort(nums.begin(), nums.end(), cmpConcat);
    cout << "4) max concat: ";
    for (const string &s : nums)
        cout << s;
    cout << '\n';

    // 5) stable_sort：分数相同时保持原顺序
    vector<Student> st2{{"A", 90, 1}, {"B", 90, 2}, {"C", 95, 3}};
    stable_sort(st2.begin(), st2.end(),
                [](const Student &a, const Student &b)
                { return a.score > b.score; });
    cout << "5) stable_sort:\n";
    printStudents(st2);

    return 0;
}

// ============================================================
// 期望输出：
// 1) asc: 1 1 3 4 5
//    desc: 5 4 3 1 1
// 2) operator<:
// Amy 95 1
// Tom 90 2
// Bob 90 3
// 3) cmpStudent:
// Amy 95 1
// Tom 90 2
// Bob 90 3
// 4) max concat: 9210100
// 5) stable_sort:
// C 95 3
// A 90 1
// B 90 2
// ============================================================
