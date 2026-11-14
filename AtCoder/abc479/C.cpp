#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
ll N, W, ans;
vector<ll> A, B;
void rec(ll i, ll w, ll d)
{
    if (w > W)
        return;
    if (i >= N)
    {
        ans = max(ans, d);
        return;
    }
    rec(i + 1, w + B[i], d + A[i]);
    rec(i + 1, w, d);
}
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    cin >> N >> W;
    A.resize(N);
    B.resize(N);
    for (ll i = 0; i < N; i++)
        cin >> A[i] >> B[i];
    ans = LLONG_MIN;
    rec(0, 0, 0);
    cout << ans << endl;
    return 0;
}