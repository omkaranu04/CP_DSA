#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
const ll INF = 1e18;
struct SegTree
{
    ll n;
    vector<ll> a, mx, mn;
    SegTree(ll _n, vector<ll> &_a)
    {
        n = _n;
        a = _a;
        mx.resize(4 * n + 10);
        mn.resize(4 * n + 10);
        build(1, 0, n - 1);
    }
    void build(ll id, ll l, ll r)
    {
        if (l == r)
        {
            mx[id] = a[l];
            mn[id] = (a[l] == -1) ? INF : a[l];
            return;
        }
        ll m = (l + r) / 2;
        build(2 * id, l, m);
        build(2 * id + 1, m + 1, r);
        mx[id] = max(mx[2 * id], mx[2 * id + 1]);
        mn[id] = min(mn[2 * id], mn[2 * id + 1]);
    }
    void update(ll id, ll l, ll r, ll pos, ll val)
    {
        if (l == r)
        {
            mx[id] = val;
            mn[id] = (val == -1) ? INF : val;
            return;
        }
        ll m = (l + r) / 2;
        if (pos <= m)
            update(2 * id, l, m, pos, val);
        else
            update(2 * id + 1, m + 1, r, pos, val);
        mx[id] = max(mx[2 * id], mx[2 * id + 1]);
        mn[id] = min(mn[2 * id], mn[2 * id + 1]);
    }
    void update(ll pos, ll val)
    {
        update(1, 0, n - 1, pos, val);
    }
    pair<ll, ll> query(ll id, ll l, ll r, ll ql, ll qr)
    {
        if (l > qr || r < ql)
            return {-INF, INF};
        if (l >= ql && r <= qr)
            return {mx[id], mn[id]};
        ll m = (l + r) / 2;
        auto p1 = query(2 * id, l, m, ql, qr);
        auto p2 = query(2 * id + 1, m + 1, r, ql, qr);
        return {max(p1.first, p2.first), min(p1.second, p2.second)};
    }
    pair<ll, ll> query(ll l, ll r)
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
    for (auto &a : A)
        cin >> a;
    SegTree st(N, A);
    while (Q--)
    {
        ll t;
        cin >> t;
        if (t == 1)
        {
            ll i, x;
            cin >> i >> x;
            i--;
            st.update(i, x);
        }
        else
        {
            ll l, r;
            cin >> l >> r;
            l--, r--;
            auto [mxv, mnv] = st.query(l, r);
            if (mxv == -1 || mxv == mnv)
                cout << "Yes" << endl;
            else
                cout << "No" << endl;
        }
    }
    return 0;
}