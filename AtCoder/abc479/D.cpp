#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll n, q;
    cin >> n >> q;
    vector<ll> L(n + 2), R(n + 2);
    for (ll i = 2; i <= n; i++)
        cin >> L[i];
    for (ll i = 1; i <= n - 1; i++)
        cin >> R[i];
    vector<ll> ssl(n + 2, LLONG_MAX), psr(n + 2, LLONG_MAX);
    for (ll i = 1; i <= n; i++)
        psr[i] = min(psr[i - 1], R[i]);
    for (ll i = n; i >= 1; i--)
        ssl[i] = min(ssl[i + 1], L[i]);

    while (q--)
    {
        ll s, t;
        cin >> s >> t;
        ll ans = LLONG_MAX;
        if (s < t)
        {
            ans = min(ans, R[s]);
            if (s > 1)
                ans = min(ans, L[s] + psr[s - 1]);
        }
        else
        {
            ans = min(ans, L[s]);
            if (s < n)
                ans = min(ans, R[s] + ssl[s + 1]);
        }
        cout << ans << endl;
    }
    return 0;
}