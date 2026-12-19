#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 1000006;
struct Order
{
    int d, s, t;
} order[MAXN];
int a[MAXN];
long long diff[MAXN];

bool check(int mid, int n)
{
    int previous = a[0];
    bool judge = false;
    for (int i = 1; i <= n; i++)
        diff[i] = a[i] - a[i - 1];
    for (int i = 1; i <= mid; i++)
    {
        diff[order[i].s] -= order[i].d;
        diff[order[i].t + 1] += order[i].d;
    }
    for (int i = 1; i <= n; i++)
    {
        int val;
        val = previous + diff[i];
        previous = val;
        if (val < 0 && !judge)
            judge = true;
    }
    return judge;
}

int main()
{
    int n, m;
    freopen("../Datain/P1083.datain", "r", stdin);
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= m; i++)
        cin >> order[i].d >> order[i].s >> order[i].t;

    // 全部订单合法
    if (!check(m, n))
        cout << 0 << "\n";
    else
    {
        int left = 0, right = m;
        while (left < right)
        {
            int mid = left + (right - left) / 2;
            if (check(mid, n))
                right = mid;
            else
                left = mid + 1;
        }
        cout << -1 << "\n"
             << left << "\n";
    }
    return 0;
}