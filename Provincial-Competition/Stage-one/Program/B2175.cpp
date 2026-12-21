#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 5006;
int dp[MAXN][MAXN], a[MAXN], b[MAXN];

int main()
{
    int n, m;
    freopen("../Datain/B2175.datain", "r", stdin);
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= m; i++)
        cin >> b[i];

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            if (a[i] == b[j])
                dp[i][j] = 1 + dp[i - 1][j - 1];
            else
                dp[i][j] = max(dp[i][j - 1], dp[i - 1][j]);
        }
    }
    cout<<dp[n][m]<<"\n";
    return 0;
}