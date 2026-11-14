#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll n;
    cin >> n;
    vector<ll> A(n), B(n);
    vector<vector<ll>> g(n + 1);
    for (ll i = 1; i <= n - 1; i++)
    {
        cin >> A[i] >> B[i];
        g[A[i]].push_back(B[i]);
        g[B[i]].push_back(A[i]);
    }

    vector<ll> par(n + 1, 0), order;
    stack<ll> st;
    st.push(1);
    par[1] = -1;
    while (!st.empty())
    {
        ll u = st.top();
        st.pop();
        order.push_back(u);
        for (auto v : g[u])
        {
            if (v != par[u])
            {
                par[v] = u;
                st.push(v);
            }
        }
    }
    vector<ll> sz(n + 1, 1);
    for (ll i = n - 1; i >= 1; i--)
    {
        ll u = order[i];
        sz[par[u]] += sz[u];
    }

    vector<ll> add(n + 1, 0);
    for (ll i = 1; i <= n - 1; i++)
    {
        ll c = (par[A[i]] == B[i]) ? A[i] : B[i];
        if (sz[c] > n / 2)
            add[c] += i;
        else
        {
            add[1] += i;
            add[c] -= i;
        }
    }
    for (ll i = 1; i < n; i++)
    {
        ll v = order[i];
        add[v] += add[par[v]];
    }
    for (ll i = 1; i <= n; i++)
        cout << add[i] << " ";
    return 0;
}