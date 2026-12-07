#include <iostream>

using namespace std;

const int MAXN = 26;
int a[MAXN], b[MAXN], n, k, ans = 0;

int sum_array()
{
    int sum = 0;
    for (int i = 1; i <= k; i++)
        sum += b[i];
    return sum;
}

bool isPrime(int x)
{
    // 0 和 1 不是素数
    if (x <= 1)
        return false;
    // 2 是唯一的偶数素数
    if (x == 2)
        return true;
    // 排除其他偶数
    if (x % 2 == 0)
        return false;
    // 循环从 3 开始，一直到 i * i <= n（推荐写成 i <= n / i 防溢出）
    for (int i = 3; i <= x / i; i += 2)
        if (x % i == 0)
            return false;
    return true;
}

void dfs(int dep, int start)
{
    if (dep == k + 1)
    {
        int sum = sum_array();
        if (isPrime(sum))
        {
            ans++;
        }
        return;
    }
    for (int i = start + 1; i <= n - (k - dep); i++)
    {
        b[dep] = a[i];
        dfs(dep + 1, i);
    }
}

int main()
{
    freopen("../Datain/P1036.datain", "r", stdin);
    cin >> n >> k;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    dfs(1, 0);
    cout << ans << "\n";
    return 0;
}