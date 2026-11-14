#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
struct SegTree
{
    ll n;
    vector<ll> a, st;
    SegTree(const ll _n, const vector<ll> _a)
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
        st[id] = min(st[2 * id], st[2 * id + 1]);
    }
    void update(ll id, ll l, ll r, ll pos, ll val)
    {
        if (l == r)
        {
            st[id] = val;
            a[pos] = val;
            return;
        }
        ll m = (l + r) / 2;
        if (pos <= m)
            update(2 * id, l, m, pos, val);
        else
            update(2 * id + 1, m + 1, r, pos, val);
        st[id] = min(st[2 * id], st[2 * id + 1]);
    }
    void update(ll pos, ll val)
    {
        update(1, 0, n - 1, pos, val);
    }
    ll query(ll id, ll l, ll r, ll ql, ll qr)
    {
        if (ql > r || qr < l)
            return LLONG_MAX;
        if (ql <= l && r <= qr)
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
    SegTree seg(N, A);
    while (Q--)
    {
        ll t, x, y;
        cin >> t >> x >> y;
        if (t == 1)
            seg.update(x - 1, y);
        else
            cout << seg.query(x - 1, y - 1) << endl;
    }
    return 0;
}