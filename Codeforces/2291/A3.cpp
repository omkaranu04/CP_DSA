#pragma GCC optimize("O3,unroll-loops")
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <time.h>
#endif
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static double TIME_LIMIT = 4.70;
static double WALL_CAP = 9.00;

static chrono::steady_clock::time_point T_START;
static inline double wallSeconds() { return chrono::duration<double>(chrono::steady_clock::now() - T_START).count(); }
static inline double cpuSeconds()
{
#ifdef _WIN32
    FILETIME c, e, k, u;
    if (GetProcessTimes(GetCurrentProcess(), &c, &e, &k, &u))
    {
        ULARGE_INTEGER kk, uu;
        kk.LowPart = k.dwLowDateTime;
        kk.HighPart = k.dwHighDateTime;
        uu.LowPart = u.dwLowDateTime;
        uu.HighPart = u.dwHighDateTime;
        return (double)(kk.QuadPart + uu.QuadPart) * 1e-7;
    }
    return wallSeconds();
#else
    timespec ts;
    if (clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts) == 0)
        return (double)ts.tv_sec + ts.tv_nsec * 1e-9;
    return wallSeconds();
#endif
}

static inline double elapsed() { return max(cpuSeconds(), wallSeconds() * (TIME_LIMIT / WALL_CAP)); }
static uint64_t rng_state = 88172645463325252ULL;
static inline uint64_t rng()
{
    rng_state ^= rng_state << 7;
    rng_state ^= rng_state >> 9;
    return rng_state;
}
static inline int rnd(int n) { return (int)(((rng() >> 32) * (uint64_t)(uint32_t)n) >> 32); }
static inline double rnd01() { return (rng() >> 11) * (1.0 / 9007199254740992.0); }
static double LNU[1 << 16];
static inline double lnU() { return LNU[rng() >> 48]; }

static vector<char> IB;
static size_t ip = 0;
static inline void skipWS()
{
    while (ip < IB.size() && isspace((unsigned char)IB[ip]))
        ++ip;
}
static ll readInt()
{
    skipWS();
    ll v = 0;
    while (ip < IB.size() && isdigit((unsigned char)IB[ip]))
        v = v * 10 + (IB[ip++] - '0');
    return v;
}
static double readReal()
{
    skipWS();
    ll ipart = 0;
    while (ip < IB.size() && isdigit((unsigned char)IB[ip]))
        ipart = ipart * 10 + (IB[ip++] - '0');
    double v = (double)ipart;
    if (ip < IB.size() && IB[ip] == '.')
    {
        ++ip;
        double sc = 0.1;
        while (ip < IB.size() && isdigit((unsigned char)IB[ip]))
        {
            v += (IB[ip++] - '0') * sc;
            sc *= 0.1;
        }
    }
    return v;
}

static int N, W1;
static ll L0, B;
struct SR
{
    float s, r;
};
static vector<SR> MX;
static vector<ll> O, Pin, Pout;
static vector<int> Lo, Hi;
static vector<vector<int>> succ, pred;
static double Qsum, invB;
static inline float sS(int a, int b) { return MX[a * W1 + b].s; }
static inline float sR(int a, int b) { return MX[a * W1 + b].r; }

static vector<int> ord, pos;
static ll curC;
static double curG, curE;
static bool HAS_PREC = false;
static inline int at(int i) { return (i >= 0 && i < N) ? ord[i] : N; }

static vector<ll> PO, PP;
static int SZ;
static vector<int> mnL, mnR;
static void refreshRange(int lo, int hi)
{
    for (int i = lo; i <= hi; ++i)
    {
        int v = ord[i];
        pos[v] = i;
        PO[i + 1] = PO[i] + O[v];
        PP[i + 1] = PP[i] + Pin[v];
        mnL[SZ + i] = i - Lo[v];
        mnR[SZ + i] = Hi[v] - i;
    }

    int l = (SZ + lo) >> 1, r = (SZ + hi) >> 1;
    while (l >= 1)
    {
        for (int k = l; k <= r; ++k)
        {
            mnL[k] = min(mnL[2 * k], mnL[2 * k + 1]);
            mnR[k] = min(mnR[2 * k], mnR[2 * k + 1]);
        }
        l >>= 1;
        r >>= 1;
    }
}
static void refreshAll()
{
    SZ = 1;
    while (SZ < N)
        SZ <<= 1;
    mnL.assign(2 * SZ, INT_MAX / 2);
    mnR.assign(2 * SZ, INT_MAX / 2);
    PO.assign(N + 1, 0);
    PP.assign(N + 1, 0);
    refreshRange(0, N - 1);
}
static inline int minL(int l, int r)
{
    int res = INT_MAX;
    for (l += SZ, r += SZ + 1; l < r; l >>= 1, r >>= 1)
    {
        if (l & 1)
            res = min(res, mnL[l++]);
        if (r & 1)
            res = min(res, mnL[--r]);
    }
    return res;
}
static inline int minR(int l, int r)
{
    int res = INT_MAX;
    for (l += SZ, r += SZ + 1; l < r; l >>= 1, r >>= 1)
    {
        if (l & 1)
            res = min(res, mnR[l++]);
        if (r & 1)
            res = min(res, mnR[--r]);
    }
    return res;
}

static void evalFull(ll &c, double &g, double &e)
{
    refreshAll();
    ll ctx = L0;
    c = 0;
    g = 0;
    e = 0;
    for (int k = 0; k < N; ++k)
    {
        int a = ord[k];
        c += Pin[a] * ctx + Pout[a] * O[a];
        ctx += O[a];
        if (k + 1 < N)
        {
            g += sS(a, ord[k + 1]);
            e += sR(a, ord[k + 1]);
        }
    }
}
static inline double logScore(ll c, double g, double e)
{
    double qg = max(Qsum + g, 1e-12);
    return log(qg) - (double)c * invB - 0.002 * e;
}

static inline double dval(int mode, ll dC, double dG, double dE)
{
    if (mode == 1)
        return -(double)dC * invB;
    double qg0 = max(Qsum + curG, 1e-12), qg1 = max(Qsum + curG + dG, 1e-12);
    return log(qg1 / qg0) - (double)dC * invB - 0.002 * dE;
}

struct Move
{
    int type = -1, p = 0, q = 0, len = 0;
    ll dC = 0;
    double dG = 0, dE = 0;
};

static const int SHORT_D = 48;
static bool evalBlock(int p, int len, int q, Move &mv)
{
    const int e = p + len - 1;
    if (q > e)
    {
        const int sh = q - e;
        if (sh + len <= SHORT_D)
        {
            ll bO = 0, bP = 0, sO = 0, sP = 0;
            for (int i = p; i <= e; ++i)
            {
                int x = ord[i];
                if (i + sh > Hi[x])
                    return false;
                bO += O[x];
                bP += Pin[x];
            }
            for (int i = e + 1; i <= q; ++i)
            {
                int y = ord[i];
                if (i - len < Lo[y])
                    return false;
                sO += O[y];
                sP += Pin[y];
            }
            if (HAS_PREC)
                for (int i = p; i <= e; ++i)
                    for (int v : succ[ord[i]])
                    {
                        int pv = pos[v];
                        if (pv > e && pv <= q)
                            return false;
                    }
            mv.dC = bP * sO - bO * sP;
        }
        else
        {
            if (minR(p, e) < sh || minL(e + 1, q) < len)
                return false;
            if (HAS_PREC)
                for (int i = p; i <= e; ++i)
                    for (int v : succ[ord[i]])
                    {
                        int pv = pos[v];
                        if (pv > e && pv <= q)
                            return false;
                    }
            const ll bO = PO[e + 1] - PO[p], bP = PP[e + 1] - PP[p];
            const ll sO = PO[q + 1] - PO[e + 1], sP = PP[q + 1] - PP[e + 1];
            mv.dC = bP * sO - bO * sP;
        }
    }
    else
    {
        const int sh = p - q;
        if (sh + len <= SHORT_D)
        {
            ll bO = 0, bP = 0, sO = 0, sP = 0;
            for (int i = p; i <= e; ++i)
            {
                int x = ord[i];
                if (i - sh < Lo[x])
                    return false;
                bO += O[x];
                bP += Pin[x];
            }
            for (int i = q; i < p; ++i)
            {
                int y = ord[i];
                if (i + len > Hi[y])
                    return false;
                sO += O[y];
                sP += Pin[y];
            }
            if (HAS_PREC)
                for (int i = p; i <= e; ++i)
                    for (int u : pred[ord[i]])
                    {
                        int pu = pos[u];
                        if (pu >= q && pu < p)
                            return false;
                    }
            mv.dC = bO * sP - bP * sO;
        }
        else
        {
            if (minL(p, e) < sh || minR(q, p - 1) < len)
                return false;
            if (HAS_PREC)
                for (int i = p; i <= e; ++i)
                    for (int u : pred[ord[i]])
                    {
                        int pu = pos[u];
                        if (pu >= q && pu < p)
                            return false;
                    }
            const ll bO = PO[e + 1] - PO[p], bP = PP[e + 1] - PP[p];
            const ll sO = PO[p] - PO[q], sP = PP[p] - PP[q];
            mv.dC = bO * sP - bP * sO;
        }
    }
    int x0 = ord[p], x1 = ord[e], a = at(p - 1), b = at(e + 1), c, d;
    if (q > e)
    {
        c = ord[q];
        d = at(q + 1);
    }
    else
    {
        c = at(q - 1);
        d = ord[q];
    }
    mv.dG = (double)-sS(a, x0) - sS(x1, b) - sS(c, d) + sS(a, b) + sS(c, x0) + sS(x1, d);
    mv.dE = (double)-sR(a, x0) - sR(x1, b) - sR(c, d) + sR(a, b) + sR(c, x0) + sR(x1, d);
    mv.type = 0;
    mv.p = p;
    mv.q = q;
    mv.len = len;
    return true;
}
static void applyBlock(int p, int len, int q)
{
    int e = p + len - 1, lo, hi;
    if (q > e)
    {
        rotate(ord.begin() + p, ord.begin() + e + 1, ord.begin() + q + 1);
        lo = p;
        hi = q;
    }
    else
    {
        rotate(ord.begin() + q, ord.begin() + p, ord.begin() + e + 1);
        lo = q;
        hi = e;
    }
    refreshRange(lo, hi);
}
static bool evalSwap(int p, int q, Move &mv)
{
    int x = ord[p], y = ord[q];
    if (q < Lo[x] || q > Hi[x] || p < Lo[y] || p > Hi[y])
        return false;
    for (int v : succ[x])
        if (pos[v] <= q)
            return false;
    for (int u : pred[y])
        if (pos[u] >= p)
            return false;
    const ll sO = PO[q] - PO[p + 1], sP = PP[q] - PP[p + 1];
    mv.dC = (Pin[x] - Pin[y]) * sO + (O[y] - O[x]) * sP + O[y] * Pin[x] - O[x] * Pin[y];
    int a = at(p - 1), b = at(q + 1);
    if (q == p + 1)
    {
        mv.dG = (double)-sS(a, x) - sS(x, y) - sS(y, b) + sS(a, y) + sS(y, x) + sS(x, b);
        mv.dE = (double)-sR(a, x) - sR(x, y) - sR(y, b) + sR(a, y) + sR(y, x) + sR(x, b);
    }
    else
    {
        int c = ord[p + 1], d = ord[q - 1];
        mv.dG = (double)-sS(a, x) - sS(x, c) - sS(d, y) - sS(y, b) + sS(a, y) + sS(y, c) + sS(d, x) + sS(x, b);
        mv.dE = (double)-sR(a, x) - sR(x, c) - sR(d, y) - sR(y, b) + sR(a, y) + sR(y, c) + sR(d, x) + sR(x, b);
    }
    mv.type = 1;
    mv.p = p;
    mv.q = q;
    return true;
}
static void applySwap(int p, int q)
{
    swap(ord[p], ord[q]);
    refreshRange(p, q);
}
static void applyDrag();
static inline void applyMove(const Move &mv)
{
    if (mv.type == 0)
        applyBlock(mv.p, mv.len, mv.q);
    else if (mv.type == 1)
        applySwap(mv.p, mv.q);
    else
        applyDrag();
    curC += mv.dC;
    curG += mv.dG;
    curE += mv.dE;
}

static vector<int> dragBuf, mark;
static int stampV = 1;
static vector<int> stk;
static int dragLo, dragHi;
static bool evalDrag(int x, int q, Move &mv)
{
    int p = pos[x];
    if (q == p)
        return false;
    ++stampV;
    stk.clear();
    stk.push_back(x);
    mark[x] = stampV;
    if (q < p)
    {
        while (!stk.empty())
        {
            int v = stk.back();
            stk.pop_back();
            for (int u : pred[v])
                if (pos[u] >= q && mark[u] != stampV)
                {
                    mark[u] = stampV;
                    stk.push_back(u);
                }
        }
        dragLo = q;
        dragHi = p;
    }
    else
    {
        while (!stk.empty())
        {
            int v = stk.back();
            stk.pop_back();
            for (int w : succ[v])
                if (pos[w] <= q && mark[w] != stampV)
                {
                    mark[w] = stampV;
                    stk.push_back(w);
                }
        }
        dragLo = p;
        dragHi = q;
    }
    int len = dragHi - dragLo + 1;
    dragBuf.resize(len);

    ll dC = 0, yO = 0, yP = 0, dO = 0, dP = 0;
    int k = 0;
    if (q < p)
    {
        for (int i = dragLo; i <= dragHi; ++i)
        {
            int v = ord[i];
            if (mark[v] == stampV)
            {
                dC += O[v] * yP - Pin[v] * yO;
                dragBuf[k++] = v;
            }
            else
            {
                yO += O[v];
                yP += Pin[v];
            }
        }
        for (int i = dragLo; i <= dragHi; ++i)
        {
            int v = ord[i];
            if (mark[v] != stampV)
                dragBuf[k++] = v;
        }
    }
    else
    {
        for (int i = dragLo; i <= dragHi; ++i)
        {
            int v = ord[i];
            if (mark[v] == stampV)
            {
                dO += O[v];
                dP += Pin[v];
            }
            else
            {
                dC += O[v] * dP - Pin[v] * dO;
                dragBuf[k++] = v;
            }
        }
        for (int i = dragLo; i <= dragHi; ++i)
        {
            int v = ord[i];
            if (mark[v] == stampV)
                dragBuf[k++] = v;
        }
    }
    double g0 = 0, e0 = 0, g1 = 0, e1 = 0;
    int prv = at(dragLo - 1), nxt = at(dragHi + 1);
    for (int i = 0; i < len; ++i)
    {
        int v = dragBuf[i];
        int np = dragLo + i;
        if (np < Lo[v] || np > Hi[v])
            return false;
    }
    {
        int a = prv;
        for (int i = dragLo; i <= dragHi; ++i)
        {
            g0 += sS(a, ord[i]);
            e0 += sR(a, ord[i]);
            a = ord[i];
        }
        g0 += sS(a, nxt);
        e0 += sR(a, nxt);
    }
    {
        int a = prv;
        for (int i = 0; i < len; ++i)
        {
            g1 += sS(a, dragBuf[i]);
            e1 += sR(a, dragBuf[i]);
            a = dragBuf[i];
        }
        g1 += sS(a, nxt);
        e1 += sR(a, nxt);
    }
    mv.type = 2;
    mv.dC = dC;
    mv.dG = g1 - g0;
    mv.dE = e1 - e0;
    return true;
}
static void applyDrag()
{
    for (int i = dragLo; i <= dragHi; ++i)
        ord[i] = dragBuf[i - dragLo];
    refreshRange(dragLo, dragHi);
}

static double scanBlock(int p, int len, int mode, Move &best)
{
    const int e = p + len - 1;
    ll bO = 0, bP = 0;
    int maxF = N, maxBk = N, succLim = N, predLim = -1;
    for (int i = p; i <= e; ++i)
    {
        int x = ord[i];
        bO += O[x];
        bP += Pin[x];
        maxF = min(maxF, Hi[x] - i);
        maxBk = min(maxBk, i - Lo[x]);
        for (int v : succ[x])
        {
            int pv = pos[v];
            if (pv > e && pv < succLim)
                succLim = pv;
        }
        for (int u : pred[x])
        {
            int pu = pos[u];
            if (pu < p && pu > predLim)
                predLim = pu;
        }
    }
    const int x0 = ord[p], x1 = ord[e], a = at(p - 1), b = at(e + 1);
    const double baseG = (double)sS(a, b) - sS(a, x0) - sS(x1, b);
    const double baseE = (double)sR(a, b) - sR(a, x0) - sR(x1, b);
    const double qg0 = max(Qsum + curG, 1e-12), inv = 1.0 / qg0;
    double bestV = -1e300;
    best.type = -1;
    ll sO = 0, sP = 0;
    const int qmax = min({N - 1, e + maxF, succLim - 1});
    for (int q = e + 1; q <= qmax; ++q)
    {
        int y = ord[q];
        if (q - len < Lo[y])
            break;
        sO += O[y];
        sP += Pin[y];
        ll dC = bP * sO - bO * sP;
        int d = at(q + 1);
        double v;
        if (mode == 1)
            v = -(double)dC * invB;
        else
        {
            if (curC + dC > B)
                continue;
            double dG = baseG - sS(y, d) + sS(y, x0) + sS(x1, d);
            double dE = baseE - sR(y, d) + sR(y, x0) + sR(x1, d);
            v = log1p(dG * inv) - (double)dC * invB - 0.002 * dE;
            if (v > bestV)
            {
                bestV = v;
                best.type = 0;
                best.p = p;
                best.len = len;
                best.q = q;
                best.dC = dC;
                best.dG = dG;
                best.dE = dE;
            }
            continue;
        }
        if (v > bestV)
        {
            bestV = v;
            best.type = 0;
            best.p = p;
            best.len = len;
            best.q = q;
            best.dC = dC;
        }
    }
    sO = 0;
    sP = 0;
    const int qmin = max({0, p - maxBk, predLim + 1});
    for (int q = p - 1; q >= qmin; --q)
    {
        int y = ord[q];
        if (q + len > Hi[y])
            break;
        sO += O[y];
        sP += Pin[y];
        ll dC = bO * sP - bP * sO;
        int c = at(q - 1);
        double v;
        if (mode == 1)
            v = -(double)dC * invB;
        else
        {
            if (curC + dC > B)
                continue;
            double dG = baseG - sS(c, y) + sS(c, x0) + sS(x1, y);
            double dE = baseE - sR(c, y) + sR(c, x0) + sR(x1, y);
            v = log1p(dG * inv) - (double)dC * invB - 0.002 * dE;
            if (v > bestV)
            {
                bestV = v;
                best.type = 0;
                best.p = p;
                best.len = len;
                best.q = q;
                best.dC = dC;
                best.dG = dG;
                best.dE = dE;
            }
            continue;
        }
        if (v > bestV)
        {
            bestV = v;
            best.type = 0;
            best.p = p;
            best.len = len;
            best.q = q;
            best.dC = dC;
        }
    }
    if (mode == 1 && best.type == 0)
    {
        Move tmp;
        evalBlock(best.p, best.len, best.q, tmp);
        best.dG = tmp.dG;
        best.dE = tmp.dE;
    }
    return bestV;
}

static vector<ll> dpC;
static vector<double> dpF;
static vector<int> dpPar;
static vector<ll> mskO;
static int WDP_W1 = 14, WDP_W2 = 9, WDP_STRIDE = 1;
static bool windowDP(int l, int w, int mode)
{
    if (w < 2)
        return false;
    int el[20], pm[20];
    for (int j = 0; j < w; ++j)
        el[j] = ord[l + j];
    for (int j = 0; j < w; ++j)
    {
        pm[j] = 0;
        for (int u : pred[el[j]])
        {
            int pu = pos[u];
            if (pu >= l && pu < l + w)
                pm[j] |= 1 << (pu - l);
        }
    }
    const int FULL = (1 << w) - 1;
    mskO.resize(1 << w);
    mskO[0] = 0;
    for (int m = 1; m <= FULL; ++m)
    {
        int j = __builtin_ctz(m);
        mskO[m] = mskO[m & (m - 1)] + O[el[j]];
    }
    if (mode == 1)
    {
        dpC.assign(1 << w, LLONG_MAX);
        dpPar.assign(1 << w, -1);
        dpC[0] = 0;
        for (int m = 0; m < FULL; ++m)
        {
            if (dpC[m] == LLONG_MAX)
                continue;
            int k = __builtin_popcount(m), ab = l + k;
            for (int j = 0; j < w; ++j)
            {
                if (m >> j & 1)
                    continue;
                if (pm[j] & ~m)
                    continue;
                int v = el[j];
                if (ab < Lo[v] || ab > Hi[v])
                    continue;
                ll val = dpC[m] + Pin[v] * mskO[m];
                int nm = m | 1 << j;
                if (val < dpC[nm])
                {
                    dpC[nm] = val;
                    dpPar[nm] = j;
                }
            }
        }

        ll cur = 0, acc = 0;
        for (int j = 0; j < w; ++j)
        {
            cur += Pin[el[j]] * acc;
            acc += O[el[j]];
        }
        if (dpC[FULL] >= cur)
            return false;
        int m = FULL, seq[20];
        for (int k = w - 1; k >= 0; --k)
        {
            int j = dpPar[m];
            seq[k] = el[j];
            m ^= 1 << j;
        }
        for (int k = 0; k < w; ++k)
            ord[l + k] = seq[k];
        refreshRange(l, l + w - 1);
        curC -= cur - dpC[FULL];
        double g0 = 0, e0 = 0, g1 = 0, e1 = 0;
        {
            int a = at(l - 1);
            for (int k = 0; k < w; ++k)
            {
                g1 += sS(a, ord[l + k]);
                e1 += sR(a, ord[l + k]);
                a = ord[l + k];
            }
            g1 += sS(a, at(l + w));
            e1 += sR(a, at(l + w));
        }
        {
            int a = at(l - 1);
            for (int k = 0; k < w; ++k)
            {
                g0 += sS(a, el[k]);
                e0 += sR(a, el[k]);
                a = el[k];
            }
            g0 += sS(a, at(l + w));
            e0 += sR(a, at(l + w));
        }
        curG += g1 - g0;
        curE += e1 - e0;
        return true;
    }

    const double qg = max(Qsum + curG, 1e-12), ig = 1.0 / qg;
    auto ev = [&](int a, int b)
    { return (double)sS(a, b) * ig - 0.002 * sR(a, b); };
    const int A = at(l - 1), Bn = at(l + w);
    const size_t SZD = (size_t)(1 << w) * w;
    dpF.assign(SZD, -1e300);
    dpPar.assign(SZD, -1);
    for (int j = 0; j < w; ++j)
    {
        if (pm[j])
            continue;
        int v = el[j];
        if (l < Lo[v] || l > Hi[v])
            continue;
        dpF[(size_t)(1 << j) * w + j] = ev(A, v);
    }
    for (int m = 1; m < FULL; ++m)
    {
        int k = __builtin_popcount(m), ab = l + k;
        double costBase = (double)mskO[m] * invB;
        for (int last = 0; last < w; ++last)
        {
            double cv = dpF[(size_t)m * w + last];
            if (cv < -1e299)
                continue;
            int lv = el[last];
            for (int j = 0; j < w; ++j)
            {
                if (m >> j & 1)
                    continue;
                if (pm[j] & ~m)
                    continue;
                int v = el[j];
                if (ab < Lo[v] || ab > Hi[v])
                    continue;
                double val = cv + ev(lv, v) - (double)Pin[v] * costBase;
                size_t id = (size_t)(m | 1 << j) * w + j;
                if (val > dpF[id])
                {
                    dpF[id] = val;
                    dpPar[id] = last;
                }
            }
        }
    }
    double best = -1e300;
    int bl = -1;
    for (int last = 0; last < w; ++last)
    {
        double cv = dpF[(size_t)FULL * w + last];
        if (cv < -1e299)
            continue;
        cv += ev(el[last], Bn);
        if (cv > best)
        {
            best = cv;
            bl = last;
        }
    }

    double cur = ev(A, el[0]);
    ll acc = 0;
    for (int j = 0; j < w; ++j)
    {
        if (j)
            cur += ev(el[j - 1], el[j]);
        cur -= (double)Pin[el[j]] * acc * invB;
        acc += O[el[j]];
    }
    cur += ev(el[w - 1], Bn);
    if (bl < 0 || best <= cur + 1e-12)
        return false;
    int seq[20], m = FULL, last = bl;
    for (int k = w - 1; k >= 0; --k)
    {
        seq[k] = el[last];
        int pl = dpPar[(size_t)m * w + last];
        m ^= 1 << last;
        last = pl;
    }

    ll oldC = curC;
    double oldG = curG, oldE = curE, oldF = logScore(curC, curG, curE);
    ll c0 = 0, c1 = 0, a0 = 0, a1 = 0;
    double g0 = 0, e0 = 0, g1 = 0, e1 = 0;
    {
        int a = A;
        for (int k = 0; k < w; ++k)
        {
            c0 += Pin[el[k]] * a0;
            a0 += O[el[k]];
            g0 += sS(a, el[k]);
            e0 += sR(a, el[k]);
            a = el[k];
        }
        g0 += sS(a, Bn);
        e0 += sR(a, Bn);
    }
    {
        int a = A;
        for (int k = 0; k < w; ++k)
        {
            c1 += Pin[seq[k]] * a1;
            a1 += O[seq[k]];
            g1 += sS(a, seq[k]);
            e1 += sR(a, seq[k]);
            a = seq[k];
        }
        g1 += sS(a, Bn);
        e1 += sR(a, Bn);
    }
    ll nC = oldC + (c1 - c0);
    double nG = oldG + (g1 - g0), nE = oldE + (e1 - e0);
    if (nC > B || logScore(nC, nG, nE) <= oldF + 1e-13)
        return false;
    for (int k = 0; k < w; ++k)
        ord[l + k] = seq[k];
    refreshRange(l, l + w - 1);
    curC = nC;
    curG = nG;
    curE = nE;
    return true;
}

static int windowSweep(int mode, int w, double tEnd)
{
    w = min(w, N);
    int imp = 0;
    for (int rep = 0; rep < 20; ++rep)
    {
        bool any = false;
        int stride = WDP_STRIDE > 0 ? WDP_STRIDE : max(1, w / 2);
        for (int l = 0; l + w <= N; l += stride)
        {
            if (windowDP(l, w, mode))
            {
                any = true;
                ++imp;
                if (mode == 1 && curC <= B)
                    return imp;
            }
            if ((l & 7) == 0 && elapsed() > tEnd)
                return imp;
        }
        if (N - w > 0 && windowDP(N - w, w, mode))
        {
            any = true;
            ++imp;
        }
        if (!any)
            break;
    }
    return imp;
}

static int descent(int mode, int Kmax, double tEnd)
{
    int moves = 0;
    vector<int> order;
    while (elapsed() < tEnd)
    {
        bool improved = false;
        for (int len = 1; len <= Kmax && len < N; ++len)
        {
            order.resize(N - len + 1);
            iota(order.begin(), order.end(), 0);
            for (int i = (int)order.size() - 1; i > 0; --i)
                swap(order[i], order[rnd(i + 1)]);
            for (int p : order)
            {
                if (p + len > N)
                    continue;
                Move mv;
                double v = scanBlock(p, len, mode, mv);
                bool good = (mode == 1) ? (mv.type == 0 && mv.dC < 0) : (mv.type == 0 && v > 1e-13);
                if (good)
                {
                    applyMove(mv);
                    ++moves;
                    improved = true;
                }
                if (mode == 1 && curC <= B)
                    return moves;
            }
            if (elapsed() > tEnd)
                return moves;
        }
        if (!improved)
            break;
    }
    return moves;
}

static double P_BIGLEN = 0.2, P_DRAG2 = 0.0, P_DRAG = 0.3, P_BLOCK = 0.6, P_LOCAL = 0.7, P_LEN1 = 0.3, P_GUIDE = 0.5, T0M = 1.0, T1R = 1e-2;
static int W_LOCAL = 12, L_MAX = 30, KC = 8, KDESC = 10;
static vector<int> candPred, candSucc;
static int P1SINGLE = 1;
static int LEN_MODE = 0, L_BIG = 0;
static double P1SPAN = 0.2;
static inline int randLen()
{
    int len = 1;
    if (rnd01() >= P_LEN1)
    {
        if (LEN_MODE == 1 && rnd01() < P_BIGLEN)
            len = 2 + (int)exp(rnd01() * log((double)max(2, L_BIG)));
        else
            len = 2 + rnd(max(1, min(L_MAX, N - 1) - 1));
    }
    return min(len, N - 1);
}
static bool guidedMove(Move &mv)
{
    int len = randLen();
    if (rnd01() < 0.5)
    {
        int p = rnd(N - len + 1), e = p + len - 1, x = ord[p];
        int y = candPred[x * KC + rnd(KC)], py = pos[y];
        if (py > e)
            return evalBlock(p, len, py, mv);
        if (py + 1 < p)
            return evalBlock(p, len, py + 1, mv);
        return false;
    }
    else
    {
        int e = len - 1 + rnd(N - len + 1), p = e - len + 1, x = ord[e];
        int z = candSucc[x * KC + rnd(KC)], pz = pos[z];
        if (pz - 1 > e)
            return evalBlock(p, len, pz - 1, mv);
        if (pz < p)
            return evalBlock(p, len, pz, mv);
        return false;
    }
}
static bool evalDrag(int x, int q, Move &mv);
static bool randomMove(Move &mv, bool allowGuide)
{
    if (HAS_PREC && rnd01() < P_DRAG)
    {
        int x = rnd(N), p = pos[x], q;
        if (rnd01() < P_LOCAL)
        {
            int dl = 1 + rnd(min(N - 1, W_LOCAL));
            q = rnd01() < 0.5 ? p + dl : p - dl;
        }
        else
            q = rnd(N);
        if (q < 0 || q >= N || q == p)
            return false;
        return evalDrag(x, q, mv);
    }
    if (allowGuide && rnd01() < P_GUIDE)
        return guidedMove(mv);
    if (rnd01() < P_BLOCK)
    {
        int len = randLen();
        int p = rnd(N - len + 1), e = p + len - 1, q;
        if (rnd01() < P_LOCAL)
        {
            int dl = 1 + rnd(min(N - 1, W_LOCAL));
            q = rnd01() < 0.5 ? e + dl : p - dl;
        }
        else
        {
            q = rnd(N);
            if (q >= p && q <= e)
                return false;
        }
        if (q < 0 || q >= N)
            return false;
        return evalBlock(p, len, q, mv);
    }
    int p = rnd(N), x = ord[p], q;
    if (rnd01() < P_LOCAL)
    {
        int W = min(N - 1, W_LOCAL);
        q = p + rnd(2 * W + 1) - W;
    }
    else
        q = Lo[x] + rnd(Hi[x] - Lo[x] + 1);
    if (q < 0 || q >= N || q == p)
        return false;
    if (p > q)
        swap(p, q);
    return evalSwap(p, q, mv);
}
static double calibrate(int mode)
{
    double sum = 0;
    int cnt = 0;
    for (int it = 0; it < 6000 && cnt < 2000; ++it)
    {
        Move mv;
        if (!randomMove(mv, mode == 2))
            continue;
        double d = fabs(dval(mode, mv.dC, mv.dG, mv.dE));
        if (d > 0)
        {
            sum += d;
            ++cnt;
        }
    }
    return cnt ? sum / cnt : 1e-9;
}

int main()
{
    T_START = chrono::steady_clock::now();
    for (int i = 0; i < (1 << 16); ++i)
        LNU[i] = log((i + 0.5) / 65536.0);
    {
        const size_t CH = 1 << 16;
        static char tmp[1 << 16];
        size_t r;
        while ((r = fread(tmp, 1, CH, stdin)) > 0)
            IB.insert(IB.end(), tmp, tmp + r);
    }
    N = (int)readInt();
    L0 = readInt();
    B = readInt();
    invB = 1.0 / (double)B;
    O.resize(N);
    Pin.resize(N);
    Pout.resize(N);
    Qsum = 0;
    for (int i = 0; i < N; ++i)
    {
        Qsum += readReal();
        O[i] = readInt();
        Pin[i] = readInt();
        Pout[i] = readInt();
    }
    W1 = N + 1;
    MX.assign((size_t)W1 * W1, SR{0.f, 0.f});
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            MX[i * W1 + j].s = (float)readReal();
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            MX[i * W1 + j].r = (float)readReal();
    int M = (int)readInt();
    succ.assign(N, {});
    pred.assign(N, {});
    for (int i = 0; i < M; ++i)
    {
        int u = (int)readInt() - 1, v = (int)readInt() - 1;
        succ[u].push_back(v);
        pred[v].push_back(u);
    }
    Lo.resize(N);
    Hi.resize(N);
    for (int i = 0; i < N; ++i)
    {
        Lo[i] = (int)readInt() - 1;
        Hi[i] = (int)readInt() - 1;
    }
    vector<char>().swap(IB);
    HAS_PREC = M > 0;
    mark.assign(N, 0);
    dragBuf.reserve(N);
    L_BIG = max(2, N / 2);
    if (N == 1)
    {
        puts("1");
        return 0;
    }

    KC = max(1, min(KC, N - 1));
    {
        double qgEst = max(1.0, Qsum + 50.0 * (N - 1));
        candPred.assign((size_t)N * KC, 0);
        candSucc.assign((size_t)N * KC, 0);
        vector<pair<double, int>> tmp;
        tmp.reserve(N);
        for (int x = 0; x < N; ++x)
        {
            tmp.clear();
            for (int y = 0; y < N; ++y)
                if (y != x)
                    tmp.push_back({-(sS(y, x) / qgEst - 0.002 * sR(y, x)), y});
            partial_sort(tmp.begin(), tmp.begin() + KC, tmp.end());
            for (int k = 0; k < KC; ++k)
                candPred[x * KC + k] = tmp[k].second;
            tmp.clear();
            for (int y = 0; y < N; ++y)
                if (y != x)
                    tmp.push_back({-(sS(x, y) / qgEst - 0.002 * sR(x, y)), y});
            partial_sort(tmp.begin(), tmp.begin() + KC, tmp.end());
            for (int k = 0; k < KC; ++k)
                candSucc[x * KC + k] = tmp[k].second;
        }
    }

    vector<int> topo, indeg(N);
    for (int v = 0; v < N; ++v)
        indeg[v] = (int)pred[v].size();
    {
        vector<int> st, d = indeg;
        for (int v = 0; v < N; ++v)
            if (!d[v])
                st.push_back(v);
        while (!st.empty())
        {
            int u = st.back();
            st.pop_back();
            topo.push_back(u);
            for (int v : succ[u])
                if (--d[v] == 0)
                    st.push_back(v);
        }
    }
    vector<int> rel = Lo, dl = Hi;
    for (int u : topo)
        for (int v : succ[u])
            rel[v] = max(rel[v], rel[u] + 1);
    for (int k = N - 1; k >= 0; --k)
    {
        int u = topo[k];
        for (int v : succ[u])
            dl[u] = min(dl[u], dl[v] - 1);
    }
    ord.assign(N, 0);
    pos.assign(N, 0);
    auto smithLess = [&](int a, int b)
    { return O[a] * Pin[b] < O[b] * Pin[a]; };
    vector<int> remC(N);
    vector<vector<int>> bucket(N + 1);
    auto edfFeasible = [&](int k, const vector<int> &rem, const vector<char> &done) -> bool
    {
        for (auto &bk : bucket)
            bk.clear();
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        for (int v = 0; v < N; ++v)
        {
            remC[v] = rem[v];
            if (!done[v] && !rem[v])
            {
                if (rel[v] <= k)
                    pq.push({dl[v], v});
                else
                    bucket[rel[v]].push_back(v);
            }
        }
        for (int t = k; t < N; ++t)
        {
            for (int v : bucket[t])
                pq.push({dl[v], v});
            if (pq.empty())
                return false;
            auto [dd, v] = pq.top();
            pq.pop();
            if (dd < t)
                return false;
            for (int w : succ[v])
                if (--remC[w] == 0)
                    bucket[min(max(rel[w], t + 1), N)].push_back(w);
        }
        return true;
    };
    bool built = true;
    {
        vector<int> rem = indeg;
        vector<char> done(N, 0);
        for (int k = 0; k < N && built; ++k)
        {
            vector<int> cand;
            for (int v = 0; v < N; ++v)
                if (!done[v] && !rem[v] && rel[v] <= k && dl[v] >= k)
                    cand.push_back(v);
            sort(cand.begin(), cand.end(), smithLess);
            int pick = -1;
            for (int v : cand)
            {
                done[v] = 1;
                for (int w : succ[v])
                    --rem[w];
                if (edfFeasible(k + 1, rem, done))
                {
                    pick = v;
                    break;
                }
                done[v] = 0;
                for (int w : succ[v])
                    ++rem[w];
            }
            if (pick < 0)
            {
                built = false;
                break;
            }
            ord[k] = pick;
        }
    }
    if (!built)
    {
        vector<int> rem = indeg;
        vector<char> done(N, 0);
        for (int k = 0; k < N; ++k)
        {
            int bst = -1;
            for (int v = 0; v < N; ++v)
            {
                if (done[v] || rem[v] || rel[v] > k)
                    continue;
                if (bst < 0 || dl[v] < dl[bst] || (dl[v] == dl[bst] && smithLess(v, bst)))
                    bst = v;
            }
            if (bst < 0)
                for (int v = 0; v < N; ++v)
                    if (!done[v] && !rem[v])
                    {
                        bst = v;
                        break;
                    }
            if (bst < 0)
                for (int v = 0; v < N; ++v)
                    if (!done[v])
                    {
                        bst = v;
                        break;
                    }
            done[bst] = 1;
            ord[k] = bst;
            for (int v : succ[bst])
                --rem[v];
        }
    }
    for (int k = 0; k < N; ++k)
        pos[ord[k]] = k;
    evalFull(curC, curG, curE);

    if (curC > B)
    {
        vector<int> bestO = ord;
        ll bestC = curC;
        vector<int> initO;
        descent(1, min(N - 1, 20), TIME_LIMIT * 0.9);
        if (curC > B)
        {
            windowSweep(1, WDP_W1, TIME_LIMIT * 0.9);
            descent(1, min(N - 1, 20), TIME_LIMIT * 0.9);
        }
        if (curC < bestC)
        {
            bestC = curC;
            bestO = ord;
        }
        initO = ord;
        int round = 0;
        while (curC > B && elapsed() < TIME_LIMIT * 0.9)
        {
            double t0 = calibrate(1) * 0.5, t1 = t0 * 1e-4;
            double start = elapsed(), span = max(0.02, P1SINGLE == 1 ? TIME_LIMIT * 0.88 - start : min(TIME_LIMIT * (P1SINGLE == 2 ? P1SPAN : 0.3), TIME_LIMIT * 0.9 - start));
            double T = t0;
            ll it = 0;
            int qi = 0;
            static const double QFR[4] = {0.5, 0.65, 0.8, 0.9};
            while (true)
            {
                if ((it++ & 1023) == 0)
                {
                    double now = elapsed(), fr = (now - start) / span;
                    if (fr >= 1.0 || now > TIME_LIMIT * 0.9)
                        break;
                    T = t0 * pow(t1 / t0, fr);
                    if (qi < 4 && fr >= QFR[qi])
                    {
                        ++qi;
                        vector<int> keepO = ord;
                        ll kC = curC;
                        double kG = curG, kE = curE;
                        double qEnd = min(TIME_LIMIT * 0.9, elapsed() + 0.04 * TIME_LIMIT);
                        for (int rep = 0; rep < 3 && curC > B; ++rep)
                        {
                            ll before = curC;
                            descent(1, min(N - 1, 20), qEnd);
                            if (curC > B)
                                windowSweep(1, WDP_W1, qEnd);
                            if (curC >= before)
                                break;
                        }
                        if (curC < bestC)
                        {
                            bestC = curC;
                            bestO = ord;
                        }
                        if (curC <= B)
                            break;
                        ord = keepO;
                        refreshAll();
                        curC = kC;
                        curG = kG;
                        curE = kE;
                    }
                }
                Move mv;
                if (!randomMove(mv, false))
                    continue;
                double d = -(double)mv.dC * invB;
                if (d >= 0 || rnd01() < exp(d / T))
                {
                    applyMove(mv);
                    if (curC < bestC)
                    {
                        bestC = curC;
                        bestO = ord;
                    }
                    if (curC <= B)
                        break;
                }
            }
            if (curC > B)
            {
                for (int rep = 0; rep < 5 && curC > B; ++rep)
                {
                    ll before = curC;
                    descent(1, min(N - 1, 30), TIME_LIMIT * 0.9);
                    if (curC > B)
                        windowSweep(1, WDP_W1, TIME_LIMIT * 0.9);
                    if (curC >= before)
                        break;
                }
                if (curC < bestC)
                {
                    bestC = curC;
                    bestO = ord;
                }
                if (curC <= B)
                    break;
                ord = (P1SINGLE == 2) ? initO : bestO;
                for (int k = 0; k < N; ++k)
                    pos[ord[k]] = k;
                evalFull(curC, curG, curE);
                for (int rep = 0; rep < 5 && curC > B; ++rep)
                {
                    ll before = curC;
                    descent(1, min(N - 1, 30), TIME_LIMIT * 0.9);
                    if (curC > B)
                        windowSweep(1, WDP_W1, TIME_LIMIT * 0.9);
                    if (curC >= before)
                        break;
                }
                if (curC < bestC)
                {
                    bestC = curC;
                    bestO = ord;
                }
            }
            ++round;
        }
        if (curC > B)
        {
            ord = bestO;
            for (int k = 0; k < N; ++k)
                pos[ord[k]] = k;
            evalFull(curC, curG, curE);
        }
    }
    vector<int> bestOrd = ord;
    if (curC <= B)
    {

        P_DRAG = P_DRAG2;
        double bestScore = logScore(curC, curG, curE), cur = bestScore;
        double tPolish = TIME_LIMIT * 0.97;
        double t0 = calibrate(2) * T0M, t1 = t0 * T1R;
        double start = elapsed(), span = max(0.01, tPolish - start);
        double T = t0;
        ll it = 0;
        while (true)
        {
            if ((it++ & 1023) == 0)
            {
                double fr = (elapsed() - start) / span;
                if (fr >= 1.0)
                    break;
                T = t0 * pow(t1 / t0, fr);
            }
            Move mv;
            if (!randomMove(mv, true))
                continue;
            if (curC + mv.dC > B)
                continue;
            double d = dval(2, mv.dC, mv.dG, mv.dE);
            if (d >= T * lnU())
            {
                applyMove(mv);
                cur += d;
                if (cur > bestScore + 1e-12)
                {
                    bestScore = cur;
                    bestOrd = ord;
                }
            }
        }

        ord = bestOrd;
        for (int k = 0; k < N; ++k)
            pos[ord[k]] = k;
        evalFull(curC, curG, curE);
        int pm = 0;
        for (int rep = 0; rep < 4 && elapsed() < TIME_LIMIT; ++rep)
        {
            int a1 = descent(2, KDESC, TIME_LIMIT);
            int a2 = windowSweep(2, WDP_W2, TIME_LIMIT);
            pm += a1 + a2;
            if (a1 + a2 == 0)
                break;
        }
        if (logScore(curC, curG, curE) > bestScore && curC <= B)
            bestOrd = ord;
    }

    string out;
    out.reserve(N * 4);
    for (int k = 0; k < N; ++k)
    {
        out += to_string(bestOrd[k] + 1);
        out += (k + 1 < N ? ' ' : '\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}