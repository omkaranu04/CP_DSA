#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll B, R;
    cin >> B >> R;
    ll ans = (30 - R) * (30 - B);
    cout << ans << endl;
    return 0;
}