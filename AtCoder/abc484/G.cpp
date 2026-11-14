#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
const ll MOD = 998244353;
inline ll xbit(ll j) { return j + 1; }
inline ll ybit(ll j, ll lx) { return lx + j; }
bool match(char p, char c) { return p == '?' || p == c; }
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    string S, X, Y;
    cin >> S >> X >> Y;
    ll lx = X.length(), ly = Y.length();
    ll N = lx + ly;
    ll poss_states = (1LL << N);
    vector<array<ll, 2>> reach(N, {0, 0});

    for (ll ci = 0; ci < 2; ci++)
    {
        char c = '0' + ci;

        ll stX = 0, stY = 0;
        if (match(X[0], c))
            stX = (lx == 1) ? 1 : (1LL << xbit(1));
        if (match(Y[0], c))
            stY = (ly == 1) ? 2 : (1LL << ybit(1, lx));

        reach[0][ci] = stY | stX;
        reach[1][ci] = stX;

        for (ll j = 1; j < lx; j++)
        {
            ll r = 0;
            if (match(X[j], c))
                r = (j + 1 == lx) ? 1 : (1LL << xbit(j + 1));
            reach[xbit(j)][ci] = r;
        }

        for (ll j = 1; j < ly; j++)
        {
            ll r = 0;
            if (match(Y[j], c))
                r = (j + 1 == ly) ? 2 : (1LL << ybit(j + 1, lx));
            reach[ybit(j, lx)][ci] = r;
        }
    }

    vector<array<ll, 2>> trans(poss_states, {0, 0});
    for (ll m = 1; m < poss_states; m++)
    {
        ll lo = __builtin_ctz(m);
        ll rem = m & (m - 1);
        for (ll ci = 0; ci < 2; ci++)
            trans[m][ci] = trans[rem][ci] | reach[lo][ci];
    }

    vector<ll> dp(poss_states, 0), ndp(poss_states, 0);
    dp[1] = 1;
    for (auto sc : S)
    {
        fill(ndp.begin(), ndp.end(), 0);
        for (ll m = 1; m < poss_states; m++)
        {
            if (!dp[m])
                continue;
            for (ll ci = 0; ci < 2; ci++)
            {
                if (sc != '?' && sc != '0' + ci)
                    continue;
                if (!trans[m][ci])
                    continue;
                ndp[trans[m][ci]] = (ndp[trans[m][ci]] + dp[m]) % MOD;
            }
        }
        swap(dp, ndp);
    }
    ll ans = 0;
    for (ll m = 1; m < poss_states; m++)
        if (m & 3)
            ans = (ans + dp[m]) % MOD;
    cout << ans << endl;
    return 0;
}