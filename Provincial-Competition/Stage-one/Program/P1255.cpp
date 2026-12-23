#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

const int MAXN = 5005;
string dp[MAXN];

string getADD(string a, string b)
{
    string sum;
    int a_len = a.length() - 1, b_len = b.length() - 1;
    int carry = 0;
    while (a_len >= 0 && b_len >= 0)
    {
        // 取最后一位
        int a_t = a[a_len] - '0', b_t = b[b_len] - '0';
        a_len--, b_len--;
        // 加法运算
        int sum_t = a_t + b_t + carry;
        // 处理结果并得到下一位是否需要进位。
        if (sum_t > 9)
        {
            sum_t = sum_t % 10;
            carry = 1;
        }
        else
            carry = 0;
        // 把结果放到新的字符串中
        sum += to_string(sum_t);
    }
    // 把剩下的放到字符串中
    a_len = a.length(), b_len = b.length();
    if (a_len > b_len)
    {
        for (int i = a_len - b_len - 1; i >= 0; i--)
        {
            int temp = a[i] - '0' + carry;
            if (temp > 9)
            {
                temp = temp % 10;
                carry = 1;
            }
            else
                carry = 0;
            sum += to_string(temp);
        }
    }
    else if (a_len < b_len)
    {
        for (int i = b_len - a_len - 1; i >= 0; i--)
        {
            int temp = b[i] - '0' + carry;
            if (temp > 9)
            {
                temp = temp % 10;
                carry = 1;
            }
            else
                carry = 0;
            sum += to_string(temp);
        }
    }
    if (carry)
        sum += '1';
    // 字符串翻转
    reverse(sum.begin(), sum.end());
    return sum;
}

int main()
{
    int N;
    dp[1] = "1", dp[2] = "2";
    freopen("../Datain/P1255.datain", "r", stdin);
    cin >> N;

    for (int i = 3; i <= N; i++)
        dp[i] = getADD(dp[i - 1], dp[i - 2]);
    cout << dp[N] << "\n";

    return 0;
}