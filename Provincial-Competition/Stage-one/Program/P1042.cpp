#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main()
{
    int me = 0, it = 0;
    string str, pingpang = "";
    bool flag = true;
    freopen("../Datain/P1042.datain", "r", stdin);
    while ((cin >> str) && flag)
    {

        int getE = str.find('E');
        if (getE != -1)
        {
            str = str.erase(getE);
            flag = false;
        }
        pingpang += str;

        for (int i = 0; i < str.length(); i++)
        {
            if (str[i] == 'W')
                me++;
            else
                it++;
            if ((me >= 11) || (it >= 11))
            {
                if (abs(me - it) >= 2)
                {
                    cout << me << ":" << it << "\n";
                    me = it = 0;
                }
            }
        }
    }
    cout << me << ":" << it << "\n";
    cout << "\n";

    // 21分制
    me = it = 0;
    for (int i = 0; i < pingpang.length(); i++)
    {
        if (pingpang[i] == 'W')
            me++;
        else
            it++;
        if ((me >= 21) || (it >= 21))
        {
            if (abs(me - it) >= 2)
            {
                cout << me << ":" << it << "\n";
                me = it = 0;
            }
        }
    }
    cout << me << ":" << it;

    return 0;
}