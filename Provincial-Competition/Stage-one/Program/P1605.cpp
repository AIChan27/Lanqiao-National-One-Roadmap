#include <iostream>
#include <stack>
#include <algorithm>

using namespace std;

const int MAXN = 10;
const int dx[4] = {0, 0, -1, 1};
const int dy[4] = {1, -1, 0, 0};
int a[MAXN][MAXN];
bool vit[MAXN][MAXN];

int main()
{
    int N, M, T, obstacle_x, obstacle_y, SX, SY, FX, FY, count = 0;
    stack<pair<int, int>> sk;

    freopen("../Datain/P1605.datain", "r", stdin);
    cin >> N >> M >> T >> SX >> SY >> FX >> FY;
    while (cin >> obstacle_x >> obstacle_y)
        a[obstacle_x][obstacle_y] = 1;
    
    sk.push({SX,SY});
    return 0;
}