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
    if (N % 2 == 1)
        cout << N / 2 + 1 << endl;
    else
        cout << N / 2;
    return 0;
}