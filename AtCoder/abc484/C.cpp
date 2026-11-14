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
    vector<ll> A(N), B(N);
    for (auto &x : A)
        cin >> x;
    for (auto &x : B)
        cin >> x;
    ll l = 0, r = N - 1;
    while (l < N && A[l] == B[l])
        l++;
    if (l == N)
    {
        cout << "Yes\n";
        return 0;
    }
    while (r >= 0 && A[r] == B[r])
        r--;

    bool poss = (A[l] == B[r]);
    for (ll i = l; poss && i < r; i++)
        if (A[i + 1] != B[i])
            poss = false;
    if (poss)
    {
        cout << "Yes\n";
        return 0;
    }
    poss = (A[r] == B[l]);
    for (ll i = l; poss && i < r; i++)
        if (A[i] != B[i + 1])
            poss = false;
    if (poss)
    {
        cout << "Yes\n";
        return 0;
    }
    cout << "No\n";
    return 0;
}