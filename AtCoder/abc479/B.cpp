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
    string S;
    cin >> S;
    ll ans = 0, curr = 0;
    for (ll i = 0; i < N; i++)
    {
        if (S[i] == 'R')
        {
            curr++;
            ans = max(ans, curr);
        }
        else
        {
            curr = 0;
        }
    }
    cout << ans << endl;
    return 0;
}