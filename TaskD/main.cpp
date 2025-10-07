#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

void dfs(const string &s,
         int pos,
         unordered_set<string> &used,
         vector<string> &current,
         vector<string> &best_split)
{
    if (pos == s.length())
    {
        if (current.size() > best_split.size())
        {
            best_split = current;
        }
        return;
    }

    // Оптимизация: если даже по одному символу — не превзойдём текущий рекорд
    if (current.size() + (s.length() - pos) <= best_split.size())
    {
        return;
    }

    for (int end = pos + 1; end <= s.length(); ++end)
    {
        string substr = s.substr(pos, end - pos);

        // Запрещаем ведущие нули, кроме самого "0"
        if (substr[0] == '0' && substr.length() > 1)
        {
            continue;
        }

        if (used.count(substr))
        {
            continue;
        }

        used.insert(substr);
        current.push_back(substr);
        dfs(s, end, used, current, best_split);
        current.pop_back();
        used.erase(substr);
    }
}

int main()
{
    string s;
    cin >> s;

    unordered_set<string> used;
    vector<string> current;
    vector<string> best_split;

    dfs(s, 0, used, current, best_split);

    // Выводим через '-'
    for (int i = 0; i < best_split.size(); ++i)
    {
        if (i > 0)
            cout << '-';
        cout << best_split[i];
    }
    cout << endl;

    return 0;
}