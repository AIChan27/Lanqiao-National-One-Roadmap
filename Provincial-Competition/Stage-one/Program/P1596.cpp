#include <iostream>
#include <stack>
#include <algorithm>

using namespace std;

const int MAXN = 105;
char a[MAXN][MAXN];
bool vit[MAXN][MAXN];

// 逆时针旋转：北，西北，西，西南，南，东南，东，东北
const int dx[8] = {-1, -1, 0, +1, +1, +1, 0, -1};
const int dy[8] = {0, -1, -1, -1, 0, +1, +1, +1};

int main()
{
    int N, M, ans = 0;
    stack<pair<int, int>> st;

    freopen("../Datain/P1596.datain", "r", stdin);
    cin >> N >> M;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            cin >> a[i][j];

    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            if (a[i][j] == 'W' && !vit[i][j])
            {
                ans++;
                st.push({i, j});
                while (!st.empty())
                {
                    auto p = st.top();
                    st.pop();
                    for (int k = 0; k < 8; k++)
                    {
                        int nx = p.first + dx[k];
                        int ny = p.second + dy[k];

                        // 判边界
                        if (nx < 0 || ny < 0 || nx >= N || ny >= M)
                            continue;
                        // 判访问+障碍
                        if (vit[nx][ny] || a[nx][ny] == '.')
                            continue;
                        vit[nx][ny] = true;
                        st.push({nx, ny});
                    }
                }
            }
    cout<<ans<<"\n";
    return 0;
}