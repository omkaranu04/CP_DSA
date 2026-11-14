#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
struct LazySegTree
{
    ll n;
    vector<ll> a, st, lazy;
    LazySegTree(const ll _n, const vector<ll> &_a)
    {
        n = _n;
        a = _a;
        st.resize(4 * n + 10);
        lazy.resize(4 * n + 10, 0);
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
        st[id] = min(st[2 * id], st[2 * id + 1]);
    }
    void propagate(ll id, ll l, ll r)
    {
        if (lazy[id] == 0)
            return;
        st[id] += lazy[id];
        if (l != r)
        {
            lazy[2 * id] += lazy[id];
            lazy[2 * id + 1] += lazy[id];
        }
        lazy[id] = 0;
    }
    void update(ll id, ll l, ll r, ll ql, ll qr, ll val)
    {
        propagate(id, l, r);
        if (ql > r || qr < l)
            return;
        if (ql <= l && qr >= r)
        {
            lazy[id] += val;
            propagate(id, l, r);
            return;
        }
        ll m = (l + r) / 2;
        update(2 * id, l, m, ql, qr, val);
        update(2 * id + 1, m + 1, r, ql, qr, val);
        st[id] = min(st[2 * id], st[2 * id + 1]);
    }
    void update(ll l, ll r, ll val)
    {
        update(1, 0, n - 1, l, r, val);
    }
    ll query(ll id, ll l, ll r, ll ql, ll qr)
    {
        propagate(id, l, r);
        if (ql > r || qr < l)
            return LLONG_MAX;
        if (ql <= l && qr >= r)
            return st[id];
        ll m = (l + r) / 2;
        return min(query(2 * id, l, m, ql, qr), query(2 * id + 1, m + 1, r, ql, qr));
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
    ll N, Q;
    cin >> N >> Q;
    vector<ll> A(N);
    for (auto &x : A)
        cin >> x;

    LazySegTree seg(N, A);
    while (Q--)
    {
        ll t, l, r;
        cin >> t >> l >> r;
        if (t == 1)
        {
            ll x;
            cin >> x;
            seg.update(l - 1, r - 1, x);
        }
        else
            cout << seg.query(l - 1, r - 1) << endl;
    }
    return 0;
}