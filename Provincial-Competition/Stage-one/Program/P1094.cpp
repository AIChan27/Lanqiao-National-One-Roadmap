#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 30005;
int a[MAXN];

int main()
{
    int w, n, ans = 0;
    freopen("../Datain/P1094.datain", "r", stdin);
    cin >> w >> n;
    for (int i = 0; i < n; i++)
        cin >> a[i];

    sort(a, a + n);
    int left = 0, right = n - 1;
    while (right >= left)
    {
        // 1.a[right]+a[left]<=w
        if (a[right] + a[left] <= w)
            left += 1;
        // 2.a[right]+a[left]>w
        ans++;
        right -= 1;
    }
    cout << ans << "\n";
    return 0;
}