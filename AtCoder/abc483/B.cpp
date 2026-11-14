#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll N, Q;
    cin >> N >> Q;
    vector<ll> a(N);
    for (ll i = 0; i < N; i++)
        a[i] = i + 1;
    while (Q--)
    {
        ll K;
        cin >> K;
        reverse(a.begin(), a.begin() + K);
        for (ll i = 0; i < K; i++)
            a[i] = -a[i];
    }
    for (ll i = 0; i < N; i++)
        cout << a[i] << endl;
    return 0;
}