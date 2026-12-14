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
    string S;
    cin >> N >> S;
    vector<ll> psA(N, 0), psB(N, 0), psC(N, 0);
    for (ll i = 0; i < N; i++)
    {
        if (S[i] == 'A')
            psA[i]++;
        if (S[i] == 'B')
            psB[i]++;
        if (S[i] == 'C')
            psC[i]++;
    }
    for (ll i = 1; i < N; i++)
    {
        psA[i] += psA[i - 1];
        psB[i] += psB[i - 1];
        psC[i] += psC[i - 1];
    }
    // for(auto &x: psA) cout<<x<<" ";
    // cout<<endl;
    // for(auto &x: psB) cout<<x<<" ";
    // cout<<endl;
    // for(auto &x: psC) cout<<x<<" ";
    // cout<<endl;

    ll L = -1, R = -1;
    for (ll i = 0; i < N; i++)
    {
        if ((psA[i]) && (psB[i]) && (psC[i]))
        {
            L = i + 1;
            break;
        }
    }
    for (ll i = N - 1; i >= 0; i--)
    {
        if ((psA[N - 1] - psA[i]) && (psB[N - 1] - psB[i]) && (psC[N - 1] - psC[i]))
        {
            R = i;
            break;
        }
    }
    // cout << L << " " << R << endl;
    ll ans = 0, r = L;
    vector<ll> cnt(3);
    for (ll l = L; l < R; l++)
    {
        while (r <= R && (*min_element(cnt.begin(), cnt.end())) == 0)
        {
            cnt[S[r] - 'A']++;
            r++;
        }
        if (*min_element(cnt.begin(), cnt.end()) > 0)
            ans += (R - r + 2);
        cnt[S[l] - 'A']--;
    }
    cout << ans << endl;
    return 0;
}