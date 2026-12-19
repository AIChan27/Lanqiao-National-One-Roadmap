#include <iostream>
#include <string>
#include <stack>
#include <iomanip>
#include <algorithm>

using namespace std;

const int MAXN = 300005;
int a[MAXN];

// 逆时针旋转：北，西，南，东
const int dx[4] = {-1, 0, +1, 0};
const int dy[4] = {0, -1, 0, +1};

// 逆时针旋转：北，西北，西，西南，南，东南，东，东北
const int dx[8] = {-1, -1, 0, +1, +1, +1, 0, -1};
const int dy[8] = {0, -1, -1, -1, 0, +1, +1, +1};

// 象棋棋盘-马走步
const int dx[8] = {-1, -2, -2, -1, +1, +2, +2, +1};
const int dy[8] = {-2, -1, +1, +2, +2, +1, -1, -2};

int main()
{
    freopen("../Datain/filename.datain", "r", stdin);
    return 0;
}