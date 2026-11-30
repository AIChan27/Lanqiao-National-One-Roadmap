#include <iostream>
#include <string>
#include <cctype>

using namespace std;

void fromBigtoSmall(string &str)
{
    // for (int i = 0; i < str.length(); i++)
    //     str[i] = static_cast<char>(tolower(static_cast<unsigned char>(str[i])));
    for (char &c : str)
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
}

int main()
{
    int count = 0, first_pos = -1;
    string word, essay;

    freopen("../Datain/P1308.datain", "r", stdin);
    cin >> word;
    cin.ignore(1000000, '\n');
    getline(cin, essay);
    // getline(cin >> ws, essay);

    fromBigtoSmall(word);
    fromBigtoSmall(essay);

    const size_t wlen = word.length();
    const size_t elen = essay.length();

    if (!word.empty())
    {
        size_t pos = essay.find(word);
        while (pos != string::npos)
        {
            int first = (pos == 0) ? -1 : static_cast<int>(pos) - 1;
            int end = static_cast<int>(pos + wlen);
            // 考虑左边
            bool leftOK = (pos == 0) || (essay[first] == ' ');
            // 考虑右边
            bool rightOK = (end == elen) || (essay[end] == ' ');
            if (leftOK && rightOK)
            {
                if (first_pos == -1)
                    first_pos = static_cast<int>(pos);
                count++;
            }
            pos = essay.find(word, end);
        }
    }

    if (count == 0)
        cout << -1 << "\n";
    else
        cout << count << " " << first_pos << "\n";
    return 0;
}

// while (pos != string::npos)
// {
//     int first = (pos == 0) ? -1 : static_cast<int>(pos) - 1;
//     int end = static_cast<int>(pos + word.length());

//     // 考虑essay是不是只有这一个单词-是
//     if (essay.length() == word.size())
//     {
//         pos = string::npos;
//         count = 1;
//         first_pos = 0;
//     }
//     // 考虑essay是不是只有这一个单词-不是
//     else
//     {
//         // 句子开头
//         if (first == -1)
//         {
//             if (essay[end] == ' ')
//             {
//                 if (count == 0)
//                     first_pos = pos;
//                 count++;
//             }
//         }
//         // 句子末尾
//         else if (end == essay.length())
//         {
//             if (essay[first] == ' ')
//             {
//                 if (count == 0)
//                     first_pos = pos;
//                 count++;
//             }
//         }
//         // 都不是，即是在句中
//         else
//         {
//             if (essay[first] == ' ' && essay[end] == ' ')
//             {
//                 if (count == 0)
//                     first_pos = pos;
//                 count++;
//             }
//         }
//     }
//     pos = essay.find(word, end);
// }