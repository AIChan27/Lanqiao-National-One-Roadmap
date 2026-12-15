#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 10000005;
int a[MAXN];

bool check(int mid) {}

int main()
{
    int L, N, K, previous = 0;
    freopen("../Datain/P3853.datain", "r", stdin);
    cin >> L >> N >> K;
    for (int i = 0; i < N; i++)
    {
        int val;
        cin >> val;
        a[i] = val - previous;
        previous = val;
    }

    int left = 0, right = L;
    while (left < right)
    {
        int mid = 1 + (right - left + 1) / 2;
    }

    // cout << a[left] << "\n";
    return 0;
}