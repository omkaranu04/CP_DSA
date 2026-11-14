#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll Q;
    cin >> Q;
    ll id = 1;
    map<string, ll> mp;
    while (Q--)
    {
        string s;
        cin >> s;
        if (mp.find(s) == mp.end())
            mp[s] = id++;
        cout << mp[s] << endl;
    }
    return 0;
}