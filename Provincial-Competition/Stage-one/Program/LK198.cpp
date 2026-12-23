#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 105;
int a[MAXN], dp[MAXN];

int main()
{
    int n;
    freopen("../Datain/LK198.datain", "r", stdin);
    cin >> n;
    for (int i = 0; i < n; i++)
        cin >> a[i];

    if (n == 1)
        return max(0, a[0]);
    else if (n == 2)
    {
        dp[0] = max(0, a[0]);
        dp[1] = max(dp[0], a[1]);
        return dp[1];
    }
    else
    {
        dp[0] = max(0, a[0]);
        dp[1] = max(dp[0], a[1]);
        for (int i = 2; i < n; i++)
            dp[i] = max(dp[i - 1], dp[i - 2] + a[i]);

        cout << dp[n - 1] << "\n";
        return 0;
    }
}