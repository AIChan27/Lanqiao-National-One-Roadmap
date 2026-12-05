#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

const int MAXN = 26;

int a[MAXN], n, r;

void dfs(int dep, int start)
{
    if (dep == r + 1)
    {
        for (int i = 1; i <= r; i++)
            cout << setw(3) << a[i];
        cout << "\n";
        return;
    }
    // if (剪枝条件) return;

    // 终极优化：起点是 start + 1，终点是带剪枝的上界
    for (int i = start + 1; i <= n - (r - dep); i++)
    {
        a[dep] = i;
        dfs(dep + 1, i); // 下一层的 start 就是当前选的 i
    }
}

int main()
{
    freopen("../Datain/P1157.datain", "r", stdin);
    cin >> n >> r;
    dfs(1, 0);
    return 0;
}