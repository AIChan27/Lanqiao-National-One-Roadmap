#include <iostream>
#include <algorithm>
#include <climits>

using namespace std;

int main()
{
    int n;
    long long max_ans = INT_MIN, current_sum = 0;
    freopen("../Datain/P1115.datain", "r", stdin);
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        current_sum += x;

        max_ans=max(max_ans,current_sum);

        //贪心丢掉
        if (current_sum < 0)
            current_sum = 0;
    }
    cout<<max_ans<<"\n";
    return 0;
}