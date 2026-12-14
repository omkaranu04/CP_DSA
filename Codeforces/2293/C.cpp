#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
void solve()
{
    ll n;
    cin >> n;
    vector<ll> a(n);
    for (auto &x : a)
        cin >> x;
    map<ll, ll> mp;
    ll l = 0, ans = 0;
    for (ll j = 0; j < n; j++)
    {
        if (mp.count(a[j]) && mp[a[j]])
            ans++;
        if (l > 0 && a[l - 1] == a[j])
            ans++;
        mp[a[j]]++;
        while (mp[a[j]] > 1)
        {
            mp[a[l]]--;
            l++;
        }
    }
    cout << ans << endl;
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