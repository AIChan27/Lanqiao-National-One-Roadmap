#include <iostream>
#include <algorithm>

using namespace std;

const int MAXN = 1000006;
const int MAXM = 2005;
int a[MAXN], cnt[MAXM];

int main()
{
    int n, m;
    freopen("../Datain/P1638.datain", "r", stdin);
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    int left = 1, right = 1;
    int types = 0;
    int min_len = 0x3f3f3f3f;
    int ans_left = 0, ans_right = 0;

    while (right <= n)
    {
        int right_a = a[right];
        // 右指针无脑吃
        if (cnt[right_a] == 0)
            types++;
        cnt[right_a]++;
        // 检测到找到所有画家了，左指针开始无脑吐
        while (types == m)
        {
            // 判断是否是最优解
            if(right-left+1<min_len){
                ans_left=left;
                ans_right=right;
                min_len=right-left+1;
            }

            int left_a = a[left];
            cnt[left_a]--;
            if (cnt[left_a] == 0)
                types--;
            left+=1;


        }
        right++;
    }
    cout<<ans_left<<" "<<ans_right<<"\n";
    return 0;
}