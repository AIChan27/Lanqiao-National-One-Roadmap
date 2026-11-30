#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

const int MAXN = 5;
int a[MAXN];

int main()
{
    int me = 0, it = 0;
    string str;
    bool flag = true;
    freopen("../Datain/P1042.datain", "r", stdin);
    while ((cin >> str) && flag)
    {
        for (int i = 0; i < str.length(); i++)
        {
            if (str[i] == 'W')
            {
                me++;
                a[0]++;
            }
            else if (str[i] == 'L')
            {
                it++;
                a[1]++;
            }
            else
            {
                flag = false;
                break;
            }
            if ((me == 11) || (it == 11))
            {
                cout << me << ":" << it << endl;
                if (me == 11)
                    me = 0;
                else
                    it = 0;
            }
        }
    }
    cout << me << ":" << it << "\n";
    cout<<"\n";
    int me_21 = a[0] / 21;
    int it_21 = a[1] / 21;
    int length_21 = max(me_21, it_21);
    for (int i = 0; i < length_21; i++)
    {
        if (a[0] >= 21)
        {
            me_21 = 21;
            a[0] -= 21;
        }
        else if (a[0] > 0)
        {
            me_21 = a[0];
            a[0] = 0;
        }
        else
            a[0] = me_21 = 0;

        if (a[1] >= 21)
        {
            it = 21;
            a[1] -= 21;
        }
        else if (a[1] > 0)
        {
            it_21 = a[1];
            a[1] = 0;
        }
        else
            a[1] = me_21 = 0;
        cout << me_21 << ":" << it_21 << "\n";
    }
    cout << a[0] << ":" << a[1] << "\n";
    return 0;
}