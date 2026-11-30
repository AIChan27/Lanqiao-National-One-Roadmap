#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

void fromBigtoSmall(string &str)
{
    for (int i = 0; i < str.length(); i++)
        if (isupper(str[i]))
            str[i] += 32;
}

int main()
{
    string word, essay;
    freopen("../Datain/P1308.datain", "r", stdin);
    cin>>word;
    getline(cin,essay);
    cout<<"word="<<word<<"\n";
    cout<<"essay="<<essay<<"\n";
    fromBigtoSmall(word);
    fromBigtoSmall(essay);
    cout<<"word="<<word<<"\n";
    cout<<"essay="<<essay<<"\n";
    return 0;
}