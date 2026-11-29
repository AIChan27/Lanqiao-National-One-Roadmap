#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 1000005;
int a[MAXN];

bool check(int mid, int N, int M)
{
    long long sum = 0;
    for (int i = 0; i < N; i++)
    {
        if (a[i] > mid)
            sum += a[i] - mid;
    }
    return sum >= M;
}

int main()
{
    int N, M, max_h = 0;
    freopen("../Datain/P1873.datain", "r", stdin);
    cin >> N >> M;
    for (int i = 0; i < N; i++)
    {
        cin >> a[i];
        max_h = max(max_h, a[i]);
    }
    int L = 1, R = max_h;
    while (L < R)
    {
        // 向上取整，防止 L 和 R 相邻时死循环
        int mid = L + (R - L + 1) / 2;
        if (check(mid, N, M))
            L = mid;
        else
            R = mid - 1;
    }
    cout << L << endl;
    return 0;
}