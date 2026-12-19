#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

// 象棋棋盘-马走步
const int dx[8] = {-1, -2, -2, -1, +1, +2, +2, +1};
const int dy[8] = {-2, -1, +1, +2, +2, +1, -1, -2};
const int MAXN = 406;
int dist[MAXN][MAXN];

int main()
{
    int n, m, x, y;
    queue<pair<int, int>> qu;

    freopen("../Datain/P1443.datain", "r", stdin);
    cin >> n >> m >> x >> y;

    // 构造数组
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dist[i][j] = -1;

    // bfs
    dist[x][y] = 0;
    qu.push(make_pair(x, y));
    while (!qu.empty())
    {
        int sx = qu.front().first;
        int sy = qu.front().second;
        qu.pop();
        for (int i = 0; i < 8; i++)
        {
            int nx = sx + dx[i];
            int ny = sy + dy[i];
            if (nx <= 0 || nx > n || ny <= 0 || ny > m)
                continue;
            if (dist[nx][ny] != -1)
                continue;
            dist[nx][ny] = dist[sx][sy] + 1;
            qu.push(make_pair(nx, ny));
        }
    }

    // 输出数组
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
            cout << dist[i][j] << " ";
        cout << "\n";
    }
    return 0;
}