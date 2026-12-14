#include <iostream>
#include <algorithm>
#include <climits>

using namespace std;

const int MAXN = 126;
int a[MAXN][MAXN];

int main()
{
    int n, max_ans = INT_MIN;

    freopen("../Datain/P1719.datain", "r", stdin);
    cin >> n;
    for (int i = 1; i <= n; i++){
        for (int j = 1; j <= n; j++){
            cin >> a[i][j];
            //构建列前缀和
        }
    }

    for (int i = 1; i <= n; i++)
    {
        for (int j = i; j <= n; j++)
        {
            int current_sum=0;
        }
    }

    return 0;
}