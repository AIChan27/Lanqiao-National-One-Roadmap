#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 1006;
int a[MAXN][MAXN], dp[MAXN][MAXN];

int main()
{
    int n;
    freopen("../Datain/P1216.datain", "r", stdin);
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= i; j++)
        {
            int val;
            cin >> val;
            a[i][j] = val;
        }
    }
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= i; j++)
            dp[i][j] = a[i][j] + max(dp[i - 1][j - 1], dp[i - 1][j]);
    }
    int sum=dp[1][1];
    for (int i = 0; i <= n; i++)
        sum=max(sum,dp[n][i]);
    cout << sum << "\n";
    return 0;
}