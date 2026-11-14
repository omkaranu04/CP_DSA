#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
struct SegTree
{
    ll n;
    vector<ll> a, st;
    SegTree(const ll _n, const vector<ll> &_a)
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
            a[pos] = val;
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
    ll findFirst(ll id, ll l, ll r, ll ql, ll t, ll &sum)
    {
        if (r < ql)
            return -1;
        if (ql <= l && sum + st[id] < t)
        {
            sum += st[id];
            return -1;
        }
        if (l == r)
            return l;
        ll m = (l + r) / 2;
        ll ans = findFirst(2 * id, l, m, ql, t, sum);
        if (ans != -1)
            return ans;
        return findFirst(2 * id + 1, m + 1, r, ql, t, sum);
    }
    ll findFirst(ll l, ll t)
    {
        ll sum = 0;
        ll ans = findFirst(1, 0, n - 1, l, t, sum);
        if (ans == -1)
            return n;
        return ans;
    }
    ll findLast(ll id, ll l, ll r, ll qr, ll t, ll &sum)
    {
        if (l > qr)
            return -1;
        if (r <= qr && sum + st[id] < t)
        {
            sum += st[id];
            return -1;
        }
        if (l == r)
            return l;
        ll m = (l + r) / 2;
        ll ans = findLast(2 * id + 1, m + 1, r, qr, t, sum);
        if (ans != -1)
            return ans;
        return findLast(2 * id, l, m, qr, t, sum);
    }
    ll findLast(ll r, ll t)
    {
        ll sum = 0;
        ll ans = findLast(1, 0, n - 1, r, t, sum);
        if (ans == -1)
            return 0;
        return ans + 1;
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
        ll t;
        cin >> t;
        if (t == 1)
        {
            ll i, x;
            cin >> i >> x;
            seg.update(i - 1, x);
        }
        else if (t == 2)
        {
            ll l, t;
            cin >> l >> t;
            cout << seg.findFirst(l - 1, t) + 1 << endl;
        }
        else
        {
            ll r, t;
            cin >> r >> t;
            cout << seg.findLast(r - 1, t) << endl;
        }
    }
    return 0;
}