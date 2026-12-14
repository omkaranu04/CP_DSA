#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define endl "\n"
int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll N, M;
    cin >> N >> M;
    vector<string> S(N);
    for (auto &s : S)
        cin >> s;
    vector<ll> fau(N, 0), dr(M, 0);
    for (ll i = 0; i < N; i++)
    {
        for (ll j = 0; j < M; j++)
        {
            if (S[i][j] == 'x')
            {
                fau[i]++;
                dr[j]++;
            }
        }
    }

    for (ll i = 0; i < N; i++)
    {
        if (fau[i] == M)
        {
            cout << "Faucet " << i + 1 << endl;
            return 0;
        }
    }
    for (ll i = 0; i < M; i++)
    {
        if (dr[i] == N)
        {
            cout << "Drain " << i + 1 << endl;
            return 0;
        }
    }
    return 0;
}