#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 1000005;
int a[MAXN];

int main()
{
    int n, m, num;
    bool firstOut = true;
    freopen("../Datain/P2249.datain", "r", stdin);
    cin >> n >> m;
    for (int i = 0; i < n; i++)
        cin >> a[i];
    for (int i = 0; i < m; i++)
    {
        cin >> num;
        int get_n = lower_bound(a, a + n, num) - a;
        if (!firstOut)
            cout << " ";
        if (num == a[get_n])
            cout << get_n+1;
        else
            cout << -1;
        firstOut = false;
    }
    return 0;
}