#include <iostream>
#include <algorithm>
#include <climits>

using namespace std;

const int MAXN = 126;
int a[MAXN][MAXN], col_prime_sum[MAXN][MAXN];

int main()
{
    int n, max_ans = INT_MIN;

    freopen("../Datain/P1719.datain", "r", stdin);
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            cin >> a[i][j];
            // 构建列前缀和
            col_prime_sum[i][j] = col_prime_sum[i - 1][j] + a[i][j];
        }
    }

    // 从i行到j行
    for (int i = 1; i <= n; i++)
    {
        for (int j = i; j <= n; j++)
        {
            int current_sum = 0;
            // 从1列到第k列
            for (int k = 1; k <= n; k++)
            {
                int val = col_prime_sum[j][k] - col_prime_sum[i - 1][k];

                // 贪心算法
                current_sum+=val;
                max_ans=max(current_sum,max_ans);
                if (current_sum < 0)
                    current_sum = 0;
            }
        }
    }
    cout<<max_ans<<"\n";

    return 0;
}