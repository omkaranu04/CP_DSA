#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    cin >> N;
    vector<int> C(N);
    for (auto &c : C)
        cin >> c;

    const int INF = 1e9;
    vector<int> ans(N, INF);

    int last = -1;
    for (int i = 0; i < N; i++)
    {
        if (i > 0 && C[i] != C[i - 1])
            last = i - 1;
        if (last != -1)
            ans[i] = min(ans[i], i - last);
    }

    last = -1;
    for (int i = N - 1; i >= 0; i--)
    {
        if (i < N - 1 && C[i] != C[i + 1])
            last = i + 1;
        if (last != -1)
            ans[i] = min(ans[i], last - i);
    }

    for (int i = 0; i < N; i++)
        cout << ans[i] << " ";
    return 0;
}