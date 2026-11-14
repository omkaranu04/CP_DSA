#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll N;
    cin >> N;
    vector<ll> A(N);
    for (auto &x : A)
        cin >> x;
    vector<ll> cnt(N + 1, 0);
    ll ans = 1;
    for (ll i = 0; i < N; i++)
    {
        if (i > 0 && A[i - 1] != A[i])
            ans += i - cnt[A[i]];
        cnt[A[i]]++;
    }
    cout << ans << endl;
    return 0;
}