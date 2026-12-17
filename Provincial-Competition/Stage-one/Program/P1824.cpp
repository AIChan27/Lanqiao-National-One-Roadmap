#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
int a[MAXN];

bool check(int mid, int n, int m)
{
    int num = 1, previous = a[0];
    for (int i = 1; i < n; i++)
    {
        int diff = a[i] - previous;
        if (diff < mid)
            continue;
        else
        {
            previous = a[i];
            num++;
        }
    }
    if (num < m)
        return false;
    else
        return true;
}

int main()
{
    int n, m;
    freopen("../Datain/P1824.datain", "r", stdin);
    cin >> n >> m;
    for (int i = 0; i < n; i++)
        cin >> a[i];

    sort(a, a + n);
    int left = a[0], right = a[n - 1];
    while (left < right)
    {
        int mid = left + (right - left + 1) / 2;
        if (check(mid, n, m))
            left = mid;
        else
            right = mid - 1;
    }
    cout << left << "\n";
    return 0;
}