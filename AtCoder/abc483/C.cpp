#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
ll sz;
vector<ll> val, idx;
void pull(ll p)
{
    ll l = 2 * p, r = 2 * p + 1;
    if (val[l] > val[r] || (val[l] == val[r] && idx[l] < idx[r]))
    {
        val[p] = val[l];
        idx[p] = idx[l];
    }
    else
    {
        val[p] = val[r];
        idx[p] = idx[r];
    }
}
void update(ll pos, ll v)
{
    ll p = pos + sz;
    val[p] = v;
    for (p >>= 1; p >= 1; p >>= 1)
        pull(p);
}
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll N, M;
    cin >> N >> M;
    vector<ll> cnt(N + 1, 0);
    vector<vector<ll>> g(N + 1);
    for (ll i = 1; i <= M; i++)
    {
        ll a, b;
        cin >> a >> b;
        cnt[a]++;
        g[a].push_back(b);
    }

    sz = 1;
    while (sz < N + 1)
        sz <<= 1;
    val.resize(2 * sz + 1, LLONG_MIN);
    idx.resize(2 * sz + 1, LLONG_MAX);
    for (ll c = 1; c <= N; c++)
    {
        val[sz + c] = cnt[c];
        idx[sz + c] = c;
    }
    for (ll p = sz - 1; p >= 1; p--)
        pull(p);
    for (ll k = 1; k <= N; k++)
    {
        update(k, LLONG_MIN);
        for (auto b : g[k])
        {
            if (b == k)
                continue;
            cnt[b]++;
            update(b, cnt[b]);
        }
        cout << idx[1] << endl;
        for (auto b : g[k])
        {
            if (b == k)
                continue;
            cnt[b]--;
            update(b, cnt[b]);
        }
        update(k, cnt[k]);
    }
    return 0;
}