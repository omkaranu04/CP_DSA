#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
ll N, M;
vector<string> S;
ll cnt(ll mask)
{
    vector<ll> key(N);
    for (ll i = 0; i < N; i++)
    {
        ll cd = 0;
        for (ll p = 0; p < M; p++)
        {
            ll c = (mask >> p & 1) ? 26 : (S[i][p] - 'a');
            cd = cd * 27 + c;
        }
        key[i] = cd;
    }
    sort(key.begin(), key.end());
    ll ret = 0;
    for (ll i = 0; i < N;)
    {
        ll j = i;
        while (j < N && key[j] == key[i])
            j++;
        ll g = j - i;
        ret += g * (g - 1) / 2;
        i = j;
    }
    return ret;
}
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    cin >> N >> M;
    S.resize(N);
    for (auto &s : S)
        cin >> s;
    ll E0 = 0, E1 = 0, E2 = 0;
    for (ll mask = 0; mask < (1 << M); mask++)
    {
        ll bits = __builtin_popcount(mask);
        if (bits > 2)
            continue;
        ll v = cnt(mask);
        if (bits == 0)
            E0 += v;
        else if (bits == 1)
            E1 += v;
        else
            E2 += v;
    }
    ll mast = M * (M - 1) / 2;
    ll c0 = E0;
    ll c1 = E1 - M * c0;
    ll c2 = E2 - mast * c0 - (M - 1) * c1;
    ll ans = c1 + c2 + c0;
    cout << ans << endl;
    return 0;
}