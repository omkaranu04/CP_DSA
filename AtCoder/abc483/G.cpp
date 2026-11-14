#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
const ll MOD = 998244353;
const ll MAXN = 1000005;
ll fact[MAXN], ifact[MAXN], inum[MAXN];
ll modpow(ll a, ll b)
{
    if (b == 0)
        return 1;
    ll tmp = modpow(a, b / 2);
    tmp = (tmp * tmp) % MOD;
    if (b % 2)
        return (tmp * a) % MOD;
    else
        return tmp;
}
ll nCr(ll n, ll r)
{
    if (r < 0 || n < 0 || r > n)
        return 0;
    return fact[n] * ifact[r] % MOD * ifact[n - r] % MOD;
}
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    fact[0] = 1;
    for (ll i = 1; i < MAXN; i++)
        fact[i] = (fact[i - 1] * i) % MOD;
    ifact[MAXN - 1] = modpow(fact[MAXN - 1], MOD - 2);
    for (ll i = MAXN - 1; i >= 1; i--)
        ifact[i - 1] = (ifact[i] * i) % MOD;
    for (ll i = 1; i < MAXN; i++)
        inum[i] = (ifact[i] * fact[i - 1]) % MOD;

    ll T;
    cin >> T;
    while (T--)
    {
        ll N, K;
        cin >> N >> K;
        ll D = N - 2 * K;
        ll sum = 0;
        if (D)
        {
            for (ll c = 1; c <= K; c++)
            {
                ll ways = (nCr(K, c) * nCr(N - K, K - c)) % MOD;
                if (ways == 0)
                    continue;
                ll term = ways * (c % MOD) % MOD * (D % MOD) % MOD * inum[D + c] % MOD;
                sum = (sum + term) % MOD;
            }
        }
        ll ans = fact[N] * fact[K] % MOD * fact[N - K] % MOD * sum % MOD;
        cout << ans << endl;
    }
    return 0;
}