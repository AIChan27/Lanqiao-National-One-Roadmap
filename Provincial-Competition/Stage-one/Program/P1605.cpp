#include <iostream>
#include <stack>
#include <algorithm>

using namespace std;

const int MAXN = 10;
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};
int a[MAXN][MAXN];
bool vit[MAXN][MAXN];

int main()
{
    int N, M, T, obstacle_x, obstacle_y, SX, SY, FX, FY, count = 0;
    stack<pair<int, int>> st;

    freopen("../Datain/P1605.datain", "r", stdin);
    cin >> N >> M >> T >> SX >> SY >> FX >> FY;
    for (int i = 0; i < T; i++)
    {
        cin >> obstacle_x >> obstacle_y;
        a[obstacle_x][obstacle_y] = 1;
    }

    // for (int i = 0; i < N; i++)
    //     for (int j = 0; j < M; j++)
    //         cout << vit[i][j] << "\n";

    st.push({SX, SY});
    vit[SX][SY] = true;

    while (!st.empty())
    {
        auto p = st.top();
        st.pop();
        for (int i = 0; i < 4; i++)
        {
            int nx = p.first + dx[i];
            int ny = p.second + dy[i];
            // 判终点
            if (nx == FX && ny == FY)
                count++;
            // 判边界
            if (nx == 0 || ny == 0 || nx > N || ny > M)
                continue;
            // 判访问+障碍
            if (vit[nx][ny] || a[nx][ny] == 1)
                continue;
            vit[nx][ny] = true;
            st.push({nx, ny});
        }
    }
    cout << count << "\n";
    return 0;
}