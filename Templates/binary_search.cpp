// ============================================================
// 模板：二分查找族（binary_search）
// 模板题：P2249 查找（裸模板题，只考 lower_bound）
// 用途：有序数组里找 第一个 >= x / 第一个 > x / 最后一个 <= x / 数出现次数
//
// 说明：P2249 只用到其中一种写法。模板文件覆盖整族，
//       考场上按题目需要取一段，不是把 P2249 的 AC 代码抄一遍。
//
// 3 个坑：
//   1) mid 写 l + (r - l) / 2，防 l + r 溢出
//   2) 区间定义要统一：闭区间 [l, r] 配 while (l <= r)；
//      左闭右开 [l, r) 配 while (l < r)
//   3) 找不到时返回 n（或 -1），调用处必须先判越界再取值
//
// 自测：g++ -std=c++11 -O2 binary_search.cpp -o binary_search && ./binary_search
// 期望输出见文件末尾注释
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 写法 1：库函数（返回迭代器，减 begin 得下标；找不到返回 end()）
//   lower_bound(begin, end, x)：第一个 >= x
//   upper_bound(begin, end, x)：第一个 > x

// 写法 2：手写 lower_bound，左闭右开 [l, r)，返回第一个 >= x 的下标，找不到返回 n
int lowerBound(const vector<int> &a, int x)
{
    int left = 0, right = (int)a.size();
    while (left < right)
    {
        int mid = left + (right - left) / 2;
        if (a[mid] < x)
            left = mid + 1;
        else
            right = mid;
    }
    return left;
}

// 写法 3：手写 upper_bound，返回第一个 > x 的下标
int upperBound(const vector<int> &a, int x)
{
    int left = 0, right = (int)a.size();
    while (left < right)
    {
        int mid = left + (right - left) / 2;
        if (a[mid] <= x)
            left = mid + 1;
        else
            right = mid;
    }
    return left;
}

// 写法 4：闭区间版本 [l, r]，找第一个 >= x；找不到返回 n
int lowerBoundClosed(const vector<int> &a, int x)
{
    int left = 0, right = (int)a.size() - 1, ans = (int)a.size();
    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        if (a[mid] >= x)
        {
            ans = mid;
            right = mid - 1; 
        }
        else
        {
            left = mid + 1;
        }
    }
    return ans;
}

// 写法 5：最后一个 <= x 的下标；找不到返回 -1
int lastLe(const vector<int> &a, int x)
{
    int left = 0, right = (int)a.size() - 1, ans = -1;
    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        if (a[mid] <= x)
        {
            ans = mid;
            left = mid + 1; 
        }
        else
        {
            right = mid - 1;
        }
    }
    return ans;
}

int main()
{
    vector<int> a{1, 3, 3, 3, 5, 7}; // 故意放重复元素

    // 1) 库函数
    int p1 = (int)(lower_bound(a.begin(), a.end(), 3) - a.begin());
    int p2 = (int)(upper_bound(a.begin(), a.end(), 3) - a.begin());
    cout << "1) std: lower=" << p1 << " upper=" << p2 << " count=" << p2 - p1 << '\n';

    // 2) 手写 lower / upper
    cout << "2) hand: lower=" << lowerBound(a, 3) << " upper=" << upperBound(a, 3)
         << " count=" << upperBound(a, 3) - lowerBound(a, 3) << '\n';

    // 3) 闭区间版本
    cout << "3) closed: lowerBound(4)=" << lowerBoundClosed(a, 4)
         << " lowerBound(9)=" << lowerBoundClosed(a, 9) << " (n=6)\n";

    // 4) 最后一个 <= x
    cout << "4) lastLe(4)=" << lastLe(a, 4) << " lastLe(0)=" << lastLe(a, 0) << '\n';

    // 5) 找不到的处理：返回 n，取值前必须判越界
    int pos = lowerBound(a, 9);
    if (pos != (int)a.size())
        cout << "5) pos=" << pos << " value=" << a[pos] << '\n';
    else
        cout << "5) pos=" << pos << " out of range, do not read a[pos]\n";

    return 0;
}

// ============================================================
// 期望输出：
// 1) std: lower=1 upper=4 count=3
// 2) hand: lower=1 upper=4 count=3
// 3) closed: lowerBound(4)=4 lowerBound(9)=6 (n=6)
// 4) lastLe(4)=3 lastLe(0)=-1
// 5) pos=6 out of range, do not read a[pos]
// ============================================================
