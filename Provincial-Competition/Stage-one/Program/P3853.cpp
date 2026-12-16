#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
int a[MAXN];

bool check(int mid, int N, int K)
{
    int num = 0;
    for (int i = 0; i <= N; i++)
    {
        if (a[i] > mid)
        {
            num += (a[i] - 1) / mid;
            if (num > K)
                return false;
        }
    }
    return true;
}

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
    a[N] = L - previous;
    int left = 1, right = L;
    while (left < right)
    {
        int mid = left + (right - left) / 2;
        if (check(mid, N, K))
            right = mid;
        else
            left = mid + 1;
    }

    cout << left << "\n";
    return 0;
}