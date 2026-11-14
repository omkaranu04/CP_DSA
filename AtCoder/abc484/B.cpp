#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll K;
    cin >> K;
    vector<ll> A(K);
    for (auto &a : A)
        cin >> a;
    bool is9 = false;
    for (auto a : A)
        if (a == 9)
            is9 = true;
    if (!is9)
    {
        cout << -1 << endl;
        return 0;
    }
    ll ans = *min_element(A.begin(), A.end());
    cout << ans << endl;
    return 0;
}