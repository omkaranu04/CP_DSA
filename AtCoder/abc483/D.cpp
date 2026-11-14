#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll N;
    cin >> N;
    vector<ll> A(N + 1), ps(N + 1, 0);
    for (ll i = 1; i <= N; i++)
    {
        cin >> A[i];
        ps[i] = ps[i - 1] + A[i];
    }
    vector<ll> pmax(N + 1), pmin(N + 1);
    pmax[0] = ps[0];
    pmin[0] = ps[0];
    for (ll i = 1; i <= N; i++)
    {
        pmax[i] = max(pmax[i - 1], ps[i]);
        pmin[i] = min(pmin[i - 1], ps[i]);
    }
    vector<ll> smax(N + 1), smin(N + 1);
    smax[N] = ps[N];
    smin[N] = ps[N];
    for (ll i = N - 1; i >= 0; i--)
    {
        smax[i] = max(smax[i + 1], ps[i]);
        smin[i] = min(smin[i + 1], ps[i]);
    }
    ll ans = pmax[N] - pmin[N] + 1;
    for (ll i = 1; i <= N; i++)
    {
        ll hi = max(pmax[i - 1], smax[i] - 2 * A[i]);
        ll lo = min(pmin[i - 1], smin[i] - 2 * A[i]);
        ans = max(ans, hi - lo + 1);
    }
    cout << ans << endl;
    return 0;
}