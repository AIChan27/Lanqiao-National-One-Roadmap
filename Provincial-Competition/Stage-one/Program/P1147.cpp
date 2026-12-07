#include <iostream>
#include <algorithm>

using namespace std;

int main()
{
    int M;

    freopen("../Datain/P1147.datain", "r", stdin);
    cin >> M;

    int left = 1, right = 1;
    int sum = 0;

    while (right < M)
    {
        sum += right;

        while (sum >= M)
        {
            if (sum == M)
                cout << left << " " << right << "\n";
            sum -= left;
            left++;
        }

        right++;
    }
    return 0;
}