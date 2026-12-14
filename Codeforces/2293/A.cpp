#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
void solve()
{
    ll n;
    string s;
    cin >> n >> s;
    ll cnt = 0;
    ll m = s.size(), i = 0;
    while (i < m)
    {
        ll j = i;
        while (j < m && s[j] == s[i])
            j++;
        if (j - i > 1)
            cnt++;
        i = j;
    }
    cout << cnt << endl;
}
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll t;
    cin >> t;
    while (t--)
    {
        solve();
    }
    return 0;
}