#include <iostream>
#include <cstring>
#include <algorithm>

using namespace std;

const int MAXN = 35;
int a[MAXN][MAXN];
bool vit[MAXN][MAXN];

// 逆时针旋转：北，西，南，东
const int dx[4] = {-1, 0, +1, 0};
const int dy[4] = {0, -1, 0, +1};

int index_x, index_y;
int n;
bool judge_eage;

void DFS(int x, int y)
{
    for (int i = 0; i < 4; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];
        // 判边界
        if (nx < 0 || ny < 0 || nx > n || ny > n)
        {
            if (a[nx][ny] == 0)
                judge_eage = false;
            continue;
        }
        // 判访问+障碍
        if (vit[nx][ny] || a[nx][ny] == 1)
            continue;
        vit[nx][ny] = true;
        DFS(nx, ny);
    }
}

void DFS_paint(int x, int y)
{
    if (a[x][y] == 0)
        a[x][y] = 2;

    for (int i = 0; i < 4; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];
        // 判访问+障碍
        if (vit[nx][ny] || a[nx][ny] == 1)
            continue;

        vit[nx][ny] = true;
        DFS_paint(nx, ny);
    }
}

int main()
{
    freopen("../Datain/P1162.datain", "r", stdin);
    cin >> n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> a[i][j];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (a[i][j] == 0 && !vit[i][j])
            {
                judge_eage = true;
                vit[i][j] = true;
                DFS(i, j);
                if (judge_eage)
                {
                    index_x = i;
                    index_y = j;
                }
            }
    memset(vit, 0, sizeof(vit));
    vit[index_x][index_y] = true;
    DFS_paint(index_x, index_y);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << a[i][j] << " ";
        cout << "\n";
    }

    return 0;
}