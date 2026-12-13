#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 100006;
int P[MAXN];
long long diff[MAXN];

int main()
{
    int N, M;
    freopen("../Datain/P3406.datain", "r", stdin);
    cin >> N >> M;
    for (int i = 1; i <= M; i++)
        cin >> P[i];

    // 差分+前缀和，求区间访问次数。
    for (int i = 1; i < M; i++)
    {
        int l = min(P[i], P[i + 1]);
        int r = max(P[i], P[i + 1]) - 1;
        diff[l] += 1;
        diff[r + 1] -= 1;
    }

    long long total_cost = 0, current_cnt = 0;

    for (int i = 1; i < N; i++)
    {
        long long A, B, C;
        cin >> A >> B >> C;
        current_cnt += diff[i];
        total_cost += min(A * current_cnt, C + B * current_cnt);
    }
    cout << total_cost << "\n";
    return 0;
}