#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

const int MAXN = 12;

int a[MAXN], n;
bool used[15];

/*
dfs(状态参数) {
    if (出口条件) { 记录答案 / 直接返回; return; }
    if (剪枝条件) return;

    for (每个候选转移) {
        if (不合法) continue;
        标记 / 修改状态;
        dfs(新状态);
        撤销 / 恢复状态;
    }
}
*/

void DFS(int x)
{
    if (x == n + 1)
    {
        for (int i = 1; i <= n; i++)
            cout << setw(5) << a[i];
        cout << "\n";
        return;
    }

    for (int i = 1; i <= n; i++)
    {
        if (used[i])
            continue;

        used[i] = true;
        a[x] = i;
        DFS(x + 1);

        used[i] = false;
    }
}

int main()
{
    freopen("../Datain/P1706.datain", "r", stdin);
    cin >> n;
    DFS(1);
    return 0;
}