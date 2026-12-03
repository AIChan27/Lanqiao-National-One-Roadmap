#include <iostream>
#include <stack>
#include <algorithm>

using namespace std;

const int MAXN = 105;
int a[MAXN][MAXN];
bool vit[MAXN][MAXN];

// 逆时针旋转：北，西，南，东
const int dx[4] = {-1, 0, +1, 0};
const int dy[4] = {0, -1, 0, +1};

int main()
{
    int N, M, ans = 0;
    string str;
    stack<pair<int, int>> st;

    freopen("../Datain/P1451.datain", "r", stdin);
    cin >> N >> M;
    for (int i = 0; i < N; i++)
    {
        cin >> str;
        for (int j = 0; j < M; j++)
            a[i][j] = str[j] - '0';
    }

    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            if (a[i][j] != 0 && !vit[i][j])
            {
                ans++;
                st.push({i, j});
                while (!st.empty())
                {
                    auto p = st.top();
                    st.pop();
                    for (int k = 0; k < 4; k++)
                    {
                        int nx = p.first + dx[k];
                        int ny = p.second + dy[k];

                        // 判边界
                        if (nx < 0 || ny < 0 || nx >= N || ny >= M)
                            continue;
                        // 判访问+障碍
                        if (vit[nx][ny] || a[nx][ny] == 0)
                            continue;
                        vit[nx][ny] = true;
                        st.push({nx, ny});
                    }
                }
            }
    cout << ans << "\n";
    return 0;
}