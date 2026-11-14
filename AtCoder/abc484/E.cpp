#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
struct SegTree
{
    ll n;
    vector<ll> a, st;
    SegTree(ll _n, vector<ll> &_a)
    {
        n = _n;
        a = _a;
        st.resize(4 * n + 10);
        build(1, 0, n - 1);
    }
    void build(ll id, ll l, ll r)
    {
        if (l == r)
        {
            st[id] = a[l];
            return;
        }
        ll m = (l + r) / 2;
        build(2 * id, l, m);
        build(2 * id + 1, m + 1, r);
        st[id] = st[2 * id] + st[2 * id + 1];
    }
    void update(ll id, ll l, ll r, ll pos, ll val)
    {
        if (l == r)
        {
            st[id] = val;
            return;
        }
        ll m = (l + r) / 2;
        if (pos <= m)
            update(2 * id, l, m, pos, val);
        else
            update(2 * id + 1, m + 1, r, pos, val);
        st[id] = st[2 * id] + st[2 * id + 1];
    }
    void update(ll pos, ll val)
    {
        update(1, 0, n - 1, pos, val);
    }
    ll query(ll id, ll l, ll r, ll ql, ll qr)
    {
        if (l > qr || r < ql)
            return 0;
        if (l >= ql && r <= qr)
            return st[id];
        ll m = (l + r) / 2;
        return query(2 * id, l, m, ql, qr) + query(2 * id + 1, m + 1, r, ql, qr);
    }
    ll query(ll l, ll r)
    {
        return query(1, 0, n - 1, l, r);
    }
};
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll N, L, R;
    cin >> N >> L >> R;
    vector<ll> A(N), P(N + 1, 0);
    for (auto &a : A)
        cin >> a;
    for (ll i = 1; i <= N; i++)
        P[i] = P[i - 1] + A[i - 1];

    vector<ll> vals(P.begin(), P.end());
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    ll n = vals.size();
    vector<ll> cnt(n, 0);
    SegTree st(n, cnt);

    ll ans = 0;
    for (ll j = 0; j <= N; j++)
    {
        ll lo = lower_bound(vals.begin(), vals.end(), P[j] - R) - vals.begin();
        ll hi = upper_bound(vals.begin(), vals.end(), P[j] - L) - vals.begin() - 1;
        if (lo <= hi)
            ans += st.query(lo, hi);
        ll k = lower_bound(vals.begin(), vals.end(), P[j]) - vals.begin();
        cnt[k]++;
        st.update(k, cnt[k]);
    }
    cout << ans << endl;
    return 0;
}