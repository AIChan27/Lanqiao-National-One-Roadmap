#include <iostream>
#include <algorithm>

using namespace std;

struct record
{
    int first = -1;
    int last = -1;
};

int main()
{
    int N, len = 0, a;
    long long current_sum = 0;
    record b[8];
    freopen("../Datain/P3131.datain", "r", stdin);
    cin >> N;

    b[0].first = 0;
    b[0].last = 0;

    for (int i = 1; i <= N; i++)
    {
        cin >> a;
        current_sum = (current_sum + a) % 7;
        if (b[current_sum].first == -1)
            b[current_sum].first = i;
        b[current_sum].last = i;
    }
    for (int i = 0; i < 7; i++)
    {
        if (b[i].last != -1)
            len = max(len, (b[i].last - b[i].first));
    }

    cout << len << "\n";
    return 0;
}