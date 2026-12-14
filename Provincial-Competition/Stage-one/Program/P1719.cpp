#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 126;
int a[MAXN][MAXN], p[MAXN][MAXN];

void prime_sum(int n, int &maxi, int &maxj, int &maxscore)
{
    maxscore = p[1][1];
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
        {
            p[i][j] = a[i][j] + p[i - 1][j] + p[i][j - 1] - p[i - 1][j - 1];
            if (maxscore <= p[i][j])
            {
                maxi = i;
                maxj = j;
                maxscore = p[i][j];
            }
        }
}

int main()
{
    int n, maxi, maxj, maxscore;

    freopen("../Datain/P1719.datain", "r", stdin);
    cin >> n;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            cin >> a[i][j];

    prime_sum(n, maxi, maxj, maxscore);

    for (int i = 1; i <= maxi; i++)
        for (int j = 1; j <= maxj; j++)
            maxscore = max(maxscore, p[maxi][maxj] - p[i][j]);
    for (int j = 1; j <= maxj; j++)
        for (int i = 1; i <= maxi; i++)
            maxscore = max(maxscore, p[maxi][maxj] - p[i][j]);
    cout << maxscore << "\n";

    return 0;
}