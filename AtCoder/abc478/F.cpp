#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
const ll MOD = 998244353;
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll N;
    cin >> N;
    vector<ll> Q(N + 1);
    for (ll i = 1; i <= N; i++)
        cin >> Q[i];

    // find the nearest previous position having Q[p] > Q[i]
    vector<ll> st;
    ll ans = 1;
    for (ll i = 1; i <= N; i++)
    {
        while (!st.empty() && Q[st.back()] < Q[i])
            st.pop_back();
        if (i >= 2)
        {
            ll L;
            if (st.empty())
                L = 0;
            else
                L = st.back();
            ll c = i - max(1LL, L);
            if (c <= 0)
            {
                cout << 0 << endl;
                return 0;
            }
            ans = (ans * c) % MOD;
        }
        st.push_back(i);
    }
    cout << ans << endl;
    return 0;
}