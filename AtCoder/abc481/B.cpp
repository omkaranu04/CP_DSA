#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll N, Y;
    cin >> N >> Y;
    vector<ll> A(N);
    for (auto &x : A)
        cin >> x;
    ll ans = 0;
    for (ll i = 0; i < N - 1; i++)
    {
        if (A[i] == Y)
            ans++;
        else if ((A[i] < Y && A[i + 1] > Y) || (A[i] > Y && A[i + 1] < Y))
            ans++;
    }
    if (A[N - 1] == Y)
        ans++;
    cout << ans << endl;
    return 0;
}