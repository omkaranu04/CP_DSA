#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define i128 __int128_t
#define endl "\n"
struct Point
{
    ll x, y;
    bool operator<(const Point &other) const
    {
        if (x != other.x)
            return x < other.x;
        return y < other.y;
    }
    bool operator==(const Point &other) const
    {
        return x == other.x && y == other.y;
    }
};
Point operator+(const Point &a, const Point &b)
{
    return {a.x + b.x, a.y + b.y};
}
Point operator-(const Point &a, const Point &b)
{
    return {a.x - b.x, a.y - b.y};
}
Point operator*(const Point &a, ll k)
{
    return {a.x * k, a.y * k};
}

i128 cross_(const Point &a, const Point &b, const Point &c)
{
    i128 t1 = (i128)(b.x - a.x) * (c.y - a.y);
    i128 t2 = (i128)(b.y - a.y) * (c.x - a.x);
    return t1 - t2;
}

vector<Point> convexHull(vector<Point> pts)
{
    if (pts.size() <= 1)
        return pts;
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() <= 2)
        return pts;
    vector<Point> lo, hi;
    for (ll i = 0; i < pts.size(); i++)
    {
        const auto &p = pts[i];
        while (lo.size() >= 2 && cross_(lo[lo.size() - 2], lo[lo.size() - 1], p) <= 0)
            lo.pop_back();
        lo.push_back(p);
    }
    for (ll i = pts.size() - 1; i >= 0; i--)
    {
        const auto &p = pts[i];
        while (hi.size() >= 2 && cross_(hi[hi.size() - 2], hi[hi.size() - 1], p) <= 0)
            hi.pop_back();
        hi.push_back(p);
    }
    lo.pop_back();
    hi.pop_back();
    lo.insert(lo.end(), hi.begin(), hi.end());
    return lo;
}
vector<Point> rotateLowest(const vector<Point> &poly)
{
    ll n = poly.size(), st = 0;
    for (ll i = 1; i < n; i++)
    {
        if (poly[i].y < poly[st].y || (poly[i].y == poly[st].y && poly[i].x < poly[st].x))
            st = i;
    }
    vector<Point> res;
    res.reserve(n);
    for (ll i = 0; i < n; i++)
        res.push_back(poly[(st + i) % n]);
    return res;
}

vector<Point> minkowskiSum(const vector<Point> &A, const vector<Point> &B)
{
    if (A.empty() || B.empty())
        return {};
    if (A.size() == 1)
    {
        vector<Point> res;
        res.reserve(B.size());
        for (const auto &b : B)
            res.push_back(A[0] + b);
        return convexHull(res);
    }
    if (B.size() == 1)
    {
        vector<Point> res;
        res.reserve(A.size());
        for (const auto &a : A)
            res.push_back(a + B[0]);
        return convexHull(res);
    }

    if (A.size() == 2 || B.size() == 2)
    {
        vector<Point> cand;
        if (A.size() == 2)
        {
            cand.reserve(2 * B.size());
            for (const auto &b : B)
            {
                cand.push_back(A[0] + b);
                cand.push_back(A[1] + b);
            }
        }
        else
        {
            cand.reserve(2 * A.size());
            for (const auto &a : A)
            {
                cand.push_back(a + B[0]);
                cand.push_back(a + B[1]);
            }
        }
        return convexHull(cand);
    }

    vector<Point> a = rotateLowest(A), b = rotateLowest(B);
    ll n = a.size(), m = b.size();
    vector<Point> ea(n), eb(m);
    for (ll i = 0; i < n; i++)
        ea[i] = a[(i + 1) % n] - a[i];
    for (ll i = 0; i < m; i++)
        eb[i] = b[(i + 1) % m] - b[i];
    vector<Point> res;
    res.reserve(n + m);
    Point curr = a[0] + b[0];
    res.push_back(curr);
    ll i = 0, j = 0;
    while (i < n || j < m)
    {
        Point step;
        if (i == n)
            step = eb[j++];
        else if (j == m)
            step = ea[i++];
        else
        {
            i128 cr = (i128)ea[i].x * eb[j].y - (i128)ea[i].y * eb[j].x;
            if (cr > 0)
                step = ea[i++];
            else if (cr < 0)
                step = eb[j++];
            else
            {
                step = ea[i] + eb[j];
                i++;
                j++;
            }
        }
        curr = curr + step;
        res.push_back(curr);
    }
    if (!res.empty() && res.front() == res.back())
        res.pop_back();
    return convexHull(res);
}

struct NodeResult
{
    vector<Point> pHull, qHull;
};
ll p, q;
vector<Point> P;
NodeResult solve(ll l, ll r)
{
    if (r - l == 1)
        return {{P[l]}, {}};
    ll m = (l + r) / 2;
    NodeResult L = solve(l, m);
    NodeResult R = solve(m, r);

    vector<Point> leftScaled;
    leftScaled.reserve(L.pHull.size());
    for (const auto &x : L.pHull)
        leftScaled.push_back(x * q);

    vector<Point> rightScaled;
    rightScaled.reserve(R.pHull.size());
    for (const auto &x : R.pHull)
        rightScaled.push_back(x * p);

    vector<Point> crossHull = minkowskiSum(leftScaled, rightScaled);
    vector<Point> allQ;
    allQ.reserve(L.qHull.size() + R.qHull.size() + crossHull.size());
    allQ.insert(allQ.end(), L.qHull.begin(), L.qHull.end());
    allQ.insert(allQ.end(), R.qHull.begin(), R.qHull.end());
    allQ.insert(allQ.end(), crossHull.begin(), crossHull.end());
    vector<Point> qHull = convexHull(allQ);

    vector<Point> allP;
    allP.reserve(L.pHull.size() + R.pHull.size());
    allP.insert(allP.end(), L.pHull.begin(), L.pHull.end());
    allP.insert(allP.end(), R.pHull.begin(), R.pHull.end());
    vector<Point> pHull = convexHull(allP);

    return {move(pHull), move(qHull)};
}

string toString(i128 x)
{
    if (x == 0)
        return "0";
    bool neg = x < 0;
    if (x < 0)
        x = -x;
    string s;
    while (x > 0)
    {
        s.push_back(char('0' + x % 10));
        x /= 10;
    }
    if (neg)
        s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}
i128 gcd128(i128 a, i128 b)
{
    if (b == 0)
        return a;
    return gcd128(b, a % b);
}

int main(int argc, char const *argv[])
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll N;
    cin >> N >> p >> q;
    P.resize(N);
    for (ll i = 0; i < N; i++)
        cin >> P[i].x >> P[i].y;
    NodeResult result = solve(0, N);
    const vector<Point> &H = result.qHull;
    if (H.size() < 3)
    {
        cout << "0 1\n";
        return 0;
    }
    i128 D = 0;
    ll n = H.size();
    for (ll i = 0; i < n; i++)
    {
        ll j = (i + 1) % n;
        D += (i128)H[i].x * H[j].y - (i128)H[i].y * H[j].x;
    }
    if (D < 0)
        D = -D;
    i128 S = (i128)p + q, num = D, den = 2 * S * S;
    i128 g = gcd128(num, den);
    num /= g;
    den /= g;
    cout << toString(num) << " " << toString(den) << endl;
    return 0;
}