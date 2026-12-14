#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
ll N, M;
vector<vector<pair<ll, ll>>> g;
ll ans = LLONG_MAX;
void bfs()
{
    queue<tuple<ll, ll, ll>> q;
    vector<unordered_set<ll>> vis(N + 1);
    vector<ll> ft(N + 1, -1), sc(N + 1, -1);
    for (auto &[v, c] : g[1])
    {
        if (vis[v].insert(c).second)
            q.push({v, c, 1});
    }
    while (!q.empty())
    {
        auto [u, last_col, sz] = q.front();
        q.pop();
        if (u == N)
        {
            ans = sz;
            return;
        }
        if (ft[u] == -1)
        {
            ft[u] = last_col;
            for (auto &[v, c] : g[u])
            {
                if (c == last_col)
                    continue;
                if (vis[v].insert(c).second)
                    q.push({v, c, sz + 1});
            }
        }
        else if (last_col != ft[u] && sc[u] == -1)
        {
            sc[u] = 1;
            for (auto &[v, c] : g[u])
            {
                if (c != ft[u])
                    continue;
                if (vis[v].insert(c).second)
                    q.push({v, c, sz + 1});
            }
        }
    }
    return;
}
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    cin >> N >> M;
    g.resize(N + 1);
    for (ll i = 1; i <= M; i++)
    {
        ll u, v, c;
        cin >> u >> v >> c;
        g[u].push_back({v, c});
    }
    bfs();
    if (ans == LLONG_MAX)
        cout << -1 << endl;
    else
        cout << ans << endl;
    return 0;
}