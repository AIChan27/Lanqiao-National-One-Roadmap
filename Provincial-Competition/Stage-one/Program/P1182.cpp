#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
int a[MAXN];

bool check(int mid, int n, int m)
{
    int num = 1;
    long long sum = 0;
    for (int i = 0; i < n; i++)
    {
        if (sum + a[i] <= mid)
            sum += a[i];
        else
        {
            sum = a[i];
            num++;
        }
    }
    return num <= m;
}

int main()
{
    int n, m, max_a = 0;
    freopen("../Datain/P1182.datain", "r", stdin);
    cin >> n >> m;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        max_a = max(max_a, a[i]);
    }
    int L = max_a, R = 1e9;
    while (L < R)
    {
        int mid = L + (R - L) / 2; // 向下取整
        if (check(mid, n, m))
        {
            R = mid; // mid 可行 → 答案在 [l, mid]
        }
        else
        {
            L = mid + 1; // mid 不可行 → 答案在 [mid + 1, r]
        }
    }
    cout << L << endl;
    return 0;
}