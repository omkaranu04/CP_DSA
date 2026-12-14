#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
void solve()
{
    ll n, k;
    cin >> n >> k;
    if (k > n + 1)
    {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
    cout << k << endl;
    vector<ll> ans;
    ll fst = n + 1 - k;
    ans.push_back((1LL << fst));
    for (ll i = 2; i <= k; i++)
        ans.push_back(3LL * (1LL << (fst + i - 2)));
    for (auto x : ans)
        cout << x << " ";
    cout << endl;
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