#include <iostream>
#include <queue>
#include <cstring>
#include <algorithm>

using namespace std;

const int MAXN = 205;
int a[MAXN], dis[MAXN];

int main()
{
    int N, A, B;
    queue<int> qu;

    freopen("../Datain/P1135.datain", "r", stdin);
    cin >> N >> A >> B;
    for (int i = 1; i <= N; i++)
        cin >> a[i];

    if (A == B)
        cout << 0 << "\n";
    else
    {
        memset(dis, -1, sizeof(dis));
        dis[A] = 0;
        qu.push(A);
        while (!qu.empty())
        {
            int elevator = qu.front();
            qu.pop();

            if (elevator==B)
                break;

            int up = elevator + a[elevator], down = elevator - a[elevator];
            if (up > 0 && up <= N && dis[up] == -1)
            {
                dis[up]=dis[elevator]+1;
                qu.push(up);
            }
            if (down > 0 && down <= N && dis[down] == -1)
            {
                dis[down]=dis[elevator]+1;
                qu.push(down);
            }
        }
        cout << dis[B] << "\n";
    }

    return 0;
}