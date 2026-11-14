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
    ll ans = 0;
    for (ll i = 1; i <= N; i++)
    {
        ll x;
        cin >> x;
        if (i % 2 == 1)
            ans += x;
    }
    cout << ans << endl;
    return 0;
}