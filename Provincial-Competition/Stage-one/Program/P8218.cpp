#include <iostream>

using namespace std;

const int MAXN = 100006;
int a[MAXN], sum[MAXN];

int main()
{
    int n, m;

    freopen("../Datain/P8218.datain", "r", stdin);
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        sum[i] = sum[i - 1] + a[i];
    }
    cin >> m;
    for (int i = 0; i < m; i++)
    {
        int left, right;
        cin >> left >> right;
        cout << sum[right] - sum[left-1]<<"\n";
    }
    return 0;
}