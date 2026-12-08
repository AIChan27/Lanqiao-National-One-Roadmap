#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 5000006;
int a[MAXN], diff[MAXN];

int main()
{
    int n, p;

    freopen("../Datain/P2367.datain", "r", stdin);
    cin >> n >> p;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        diff[i] = a[i] - a[i - 1];
    }
    for (int i = 0; i < p; i++)
    {
        int left, right, grade;
        cin >> left >> right >> grade;
        diff[left] += grade;
        diff[right + 1] -= grade;
    }
    int min_grade = 0x3f3f3f3f;
    for (int i = 1; i <= n; i++)
    {
        a[i] = a[i - 1] + diff[i];
        min_grade = min(min_grade, a[i]);
    }
    cout << min_grade << "\n";
    return 0;
}