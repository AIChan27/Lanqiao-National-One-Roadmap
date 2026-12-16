#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 50010;
int a[MAXN];

bool check(int mid, int n, int m)
{
    int num = 0;
    for (int i = 0; i <= n; i++)
    {
        if (a[i] < mid)
        {
            while (a[i] <= mid && i <= n)
            {
                i++;
                num++;
            }
            if (num > m)
                return false;
        }
    }
    return true;
}

int main()
{
    int L, N, M, previous = 0;
    freopen("../Datain/P2678.datain", "r", stdin);
    cin >> L >> N >> M;
    for (int i = 0; i < N; i++)
    {
        int val;
        cin >> val;
        a[i] = val - previous;
        previous = val;
    }
    a[N] = L - previous;
    int left = 0, right = L;
    while (left < right)
    {
        int mid = left + (right - left + 1) / 2;
        if (check(mid, N, M))
            left = mid;
        else
            right = mid - 1;
    }
    cout<<left<<"\n";
    return 0;
}