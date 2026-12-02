#include <iostream>
#include <stack>
#include <algorithm>

using namespace std;

const int MAXN = 10;
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};
int a[MAXN][MAXN];
bool vit[MAXN][MAXN];

int N, M, FX, FY, ans = 0;

void DFS(int x, int y)
{
    // 判终点,方案数+1，并且不再往下走
    if (x == FX && y == FY)
    {
        ans++;
        return;
    }
    for (int i = 0; i < 4; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];
        // 判边界
        if (nx < 1 || ny < 1 || nx > N || ny > M)
            continue;
        // 判访问+障碍
        if (vit[nx][ny] || a[nx][ny] == 1)
            continue;
        vit[nx][ny] = true;
        DFS(nx, ny);
        vit[nx][ny] = false;
    }
}

int main()
{

    int T, obstacle_x, obstacle_y, SX, SY;

    freopen("../Datain/P1605.datain", "r", stdin);
    cin >> N >> M >> T >> SX >> SY >> FX >> FY;
    for (int i = 0; i < T; i++)
    {
        cin >> obstacle_x >> obstacle_y;
        a[obstacle_x][obstacle_y] = 1;
    }

    vit[SX][SY] = true;
    DFS(SX, SY);

    cout << ans << "\n";

    return 0;
}