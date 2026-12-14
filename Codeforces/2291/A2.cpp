#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static double TIME_LIMIT = 4.70;

static chrono::steady_clock::time_point T_START;
static inline double elapsed()
{
    return chrono::duration<double>(chrono::steady_clock::now() - T_START).count();
}
static uint64_t rng_state = 88172645463325252ULL;
static inline uint64_t rng()
{
    rng_state ^= rng_state << 7;
    rng_state ^= rng_state >> 9;
    return rng_state;
}
static inline int rnd(int n) { return (int)(((rng() >> 32) * (uint64_t)(uint32_t)n) >> 32); }
static inline double rnd01() { return (rng() >> 11) * (1.0 / 9007199254740992.0); }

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

static int N;
static ll L0, B;
static vector<double> Qv, S, R;
struct SR
{
    float s, r;
};
static vector<SR> MX;
static int W1;
static vector<ll> O, Pin, Pout;
static vector<int> Lo, Hi;
static vector<vector<int>> succ, pred;
static double Qsum;

static inline double sS(int a, int b)
{
    if (a < 0)
        a = N;
    if (b < 0)
        b = N;
    return MX[a * W1 + b].s;
}
static inline double sR(int a, int b)
{
    if (a < 0)
        a = N;
    if (b < 0)
        b = N;
    return MX[a * W1 + b].r;
}

static vector<int> ord, pos;
static ll curC;
static double curG, curE;

static void evalFull(const vector<int> &o, ll &c, double &g, double &e)
{
    ll ctx = L0;
    c = 0;
    g = 0;
    e = 0;
    for (int k = 0; k < N; ++k)
    {
        int a = o[k];
        c += Pin[a] * ctx + Pout[a] * O[a];
        ctx += O[a];
        if (k + 1 < N)
        {
            g += sS(a, o[k + 1]);
            e += sR(a, o[k + 1]);
        }
    }
}
static inline double logScore(ll c, double g, double e)
{
    double qg = Qsum + g;
    if (qg < 1e-12)
        qg = 1e-12;
    return log(qg) - (double)c / (double)B - 0.002 * e;
}
static inline int minSuccPos(int x)
{
    int m = INT_MAX;
    for (int v : succ[x])
        m = min(m, pos[v]);
    return m;
}
static inline int maxPredPos(int x)
{
    int m = -1;
    for (int u : pred[x])
        m = max(m, pos[u]);
    return m;
}

struct Move
{
    int type, p, q, len;
    ll dC;
    double dG, dE;
};

static bool evalBlock(int p, int len, int q, Move &mv)
{
    const int e = p + len - 1;
    ll bO = 0, bP = 0, sO = 0, sP = 0;
    if (q > e)
    {
        const int sh = q - e;
        for (int i = p; i <= e; ++i)
        {
            int x = ord[i];
            if (i + sh > Hi[x])
                return false;
            for (int v : succ[x])
            {
                int pv = pos[v];
                if (pv > e && pv <= q)
                    return false;
            }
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
        mv.dC = bP * sO - bO * sP;
    }
    else
    {
        const int sh = p - q;
        for (int i = p; i <= e; ++i)
        {
            int x = ord[i];
            if (i - sh < Lo[x])
                return false;
            for (int u : pred[x])
            {
                int pu = pos[u];
                if (pu >= q && pu < p)
                    return false;
            }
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
        mv.dC = bO * sP - bP * sO;
    }
    int x0 = ord[p], x1 = ord[e];
    int a = p > 0 ? ord[p - 1] : -1, b = e + 1 < N ? ord[e + 1] : -1, c, d;
    if (q > e)
    {
        c = ord[q];
        d = q + 1 < N ? ord[q + 1] : -1;
    }
    else
    {
        c = q > 0 ? ord[q - 1] : -1;
        d = ord[q];
    }
    mv.dG = -sS(a, x0) - sS(x1, b) - sS(c, d) + sS(a, b) + sS(c, x0) + sS(x1, d);
    mv.dE = -sR(a, x0) - sR(x1, b) - sR(c, d) + sR(a, b) + sR(c, x0) + sR(x1, d);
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
    for (int i = lo; i <= hi; ++i)
        pos[ord[i]] = i;
}

static bool evalSwap(int p, int q, Move &mv)
{
    int x = ord[p], y = ord[q];
    if (q < Lo[x] || q > Hi[x] || p < Lo[y] || p > Hi[y])
        return false;
    if (minSuccPos(x) <= q || maxPredPos(y) >= p)
        return false;
    ll sO = 0, sP = 0;
    for (int i = p + 1; i < q; ++i)
    {
        sO += O[ord[i]];
        sP += Pin[ord[i]];
    }
    mv.dC = (Pin[x] - Pin[y]) * sO + (O[y] - O[x]) * sP + O[y] * Pin[x] - O[x] * Pin[y];
    int idx[4] = {p - 1, p, q - 1, q}, cnt = 0, uniq[4];
    for (int t = 0; t < 4; ++t)
    {
        int e = idx[t];
        if (e < 0 || e > N - 2)
            continue;
        bool dup = false;
        for (int s = 0; s < cnt; ++s)
            if (uniq[s] == e)
                dup = true;
        if (!dup)
            uniq[cnt++] = e;
    }
    double g0 = 0, e0 = 0, g1 = 0, e1 = 0;
    for (int s = 0; s < cnt; ++s)
    {
        g0 += sS(ord[uniq[s]], ord[uniq[s] + 1]);
        e0 += sR(ord[uniq[s]], ord[uniq[s] + 1]);
    }
    swap(ord[p], ord[q]);
    for (int s = 0; s < cnt; ++s)
    {
        g1 += sS(ord[uniq[s]], ord[uniq[s] + 1]);
        e1 += sR(ord[uniq[s]], ord[uniq[s] + 1]);
    }
    swap(ord[p], ord[q]);
    mv.dG = g1 - g0;
    mv.dE = e1 - e0;
    mv.type = 1;
    mv.p = p;
    mv.q = q;
    return true;
}
static void applySwap(int p, int q)
{
    swap(ord[p], ord[q]);
    pos[ord[p]] = p;
    pos[ord[q]] = q;
}

static double T0M = 1.0, T1R = 1e-2, P_GUIDE = 0.5;
static int KC = 8;
static vector<int> candPred, candSucc;
static double P_BLOCK = 0.6, P_LOCAL = 0.7, P_LEN1 = 0.3;
static int W_LOCAL = 12, L_MAX = 30;
static bool guidedMove(Move &mv)
{
    int len = 1;
    if (rnd01() >= P_LEN1)
        len = 2 + rnd(max(1, min(L_MAX, N - 1) - 1));
    if (len >= N)
        len = N - 1;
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
static bool randomMove(Move &mv)
{
    if (rnd01() < P_GUIDE)
        return guidedMove(mv);
    if (rnd01() < P_BLOCK)
    {
        int len = 1;
        if (rnd01() >= P_LEN1)
            len = 2 + rnd(max(1, min(L_MAX, N - 1) - 1));
        if (len >= N)
            len = N - 1;
        int p = rnd(N - len + 1), e = p + len - 1, q;
        if (rnd01() < P_LOCAL)
        {
            int W = min(N - 1, W_LOCAL);
            int dlt = 1 + rnd(W);
            q = rnd01() < 0.5 ? e + dlt : p - dlt;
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
    {
        q = Lo[x] + rnd(Hi[x] - Lo[x] + 1);
    }
    if (q < 0 || q >= N || q == p)
        return false;
    if (p > q)
        swap(p, q);
    return evalSwap(p, q, mv);
}
static inline void applyMove(const Move &mv)
{
    if (mv.type == 0)
        applyBlock(mv.p, mv.len, mv.q);
    else
        applySwap(mv.p, mv.q);
    curC += mv.dC;
    curG += mv.dG;
    curE += mv.dE;
}

static inline double deltaObj(int phase, const Move &mv)
{
    if (phase == 1)
        return -(double)mv.dC / (double)B;
    double qg0 = max(Qsum + curG, 1e-12), qg1 = max(Qsum + curG + mv.dG, 1e-12);
    return log(qg1 / qg0) - (double)mv.dC / (double)B - 0.002 * mv.dE;
}

static double calibrate(int phase)
{
    double sum = 0;
    int cnt = 0;
    for (int it = 0; it < 4000 && cnt < 1500; ++it)
    {
        Move mv;
        if (!randomMove(mv))
            continue;
        double d = fabs(deltaObj(phase, mv));
        if (d > 0)
        {
            sum += d;
            ++cnt;
        }
    }
    return cnt ? sum / cnt : 1e-6;
}

int main()
{
    T_START = chrono::steady_clock::now();
    {
        const size_t CH = 1 << 16;
        char tmp[CH];
        size_t r;
        while ((r = fread(tmp, 1, CH, stdin)) > 0)
            IB.insert(IB.end(), tmp, tmp + r);
    }
    N = (int)readInt();
    L0 = readInt();
    B = readInt();
    Qv.resize(N);
    O.resize(N);
    Pin.resize(N);
    Pout.resize(N);
    Qsum = 0;
    for (int i = 0; i < N; ++i)
    {
        Qv[i] = readReal();
        O[i] = readInt();
        Pin[i] = readInt();
        Pout[i] = readInt();
        Qsum += Qv[i];
    }
    S.assign((size_t)N * N, 0);
    R.assign((size_t)N * N, 0);
    for (size_t i = 0; i < (size_t)N * N; ++i)
        S[i] = readReal();
    for (size_t i = 0; i < (size_t)N * N; ++i)
        R[i] = readReal();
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
    W1 = N + 1;
    MX.assign((size_t)W1 * W1, SR{0.f, 0.f});
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
        {
            MX[i * W1 + j].s = (float)S[(size_t)i * N + j];
            MX[i * W1 + j].r = (float)R[(size_t)i * N + j];
        }
    vector<double>().swap(S);
    vector<double>().swap(R);
    vector<char>().swap(IB);
    if (N > 1)
    {
        KC = max(1, min(KC, N - 1));
        double qgEst = Qsum + 50.0 * (N - 1);
        if (qgEst < 1)
            qgEst = 1;
        candPred.assign((size_t)N * KC, 0);
        candSucc.assign((size_t)N * KC, 0);
        vector<pair<double, int>> tmp;
        tmp.reserve(N);
        for (int x = 0; x < N; ++x)
        {
            tmp.clear();
            for (int y = 0; y < N; ++y)
                if (y != x)
                    tmp.push_back({-(MX[y * W1 + x].s / qgEst - 0.002 * MX[y * W1 + x].r), y});
            partial_sort(tmp.begin(), tmp.begin() + KC, tmp.end());
            for (int k = 0; k < KC; ++k)
                candPred[x * KC + k] = tmp[k].second;
            tmp.clear();
            for (int y = 0; y < N; ++y)
                if (y != x)
                    tmp.push_back({-(MX[x * W1 + y].s / qgEst - 0.002 * MX[x * W1 + y].r), y});
            partial_sort(tmp.begin(), tmp.begin() + KC, tmp.end());
            for (int k = 0; k < KC; ++k)
                candSucc[x * KC + k] = tmp[k].second;
        }
    }

    if (N == 1)
    {
        puts("1");
        return 0;
    }

    vector<int> topo, indeg(N);
    for (int v = 0; v < N; ++v)
        indeg[v] = (int)pred[v].size();
    {
        vector<int> st;
        for (int v = 0; v < N; ++v)
            if (!indeg[v])
                st.push_back(v);
        vector<int> d = indeg;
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
        for (auto &b : bucket)
            b.clear();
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
            auto [d, v] = pq.top();
            pq.pop();
            if (d < t)
                return false;
            for (int w : succ[v])
                if (--remC[w] == 0)
                {
                    int r = max(rel[w], t + 1);
                    bucket[min(r, N)].push_back(w);
                }
        }
        return true;
    };
    bool built = false;
    {
        vector<int> rem = indeg;
        vector<char> done(N, 0);
        bool ok = true;
        for (int k = 0; k < N && ok; ++k)
        {
            vector<int> cand;
            for (int v = 0; v < N; ++v)
                if (!done[v] && !rem[v] && rel[v] <= k)
                    cand.push_back(v);
            sort(cand.begin(), cand.end(), smithLess);
            int pick = -1;
            for (int v : cand)
            {
                if (dl[v] < k)
                    continue;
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
                ok = false;
                break;
            }
            ord[k] = pick;
            pos[pick] = k;
        }
        built = ok;
    }
    if (!built)
    {
        vector<int> rem = indeg;
        vector<char> done(N, 0);
        for (int k = 0; k < N; ++k)
        {
            int best = -1;
            for (int v = 0; v < N; ++v)
            {
                if (done[v] || rem[v] || rel[v] > k)
                    continue;
                if (best < 0 || dl[v] < dl[best] || (dl[v] == dl[best] && smithLess(v, best)))
                    best = v;
            }
            if (best < 0)
                for (int v = 0; v < N; ++v)
                    if (!done[v] && !rem[v])
                    {
                        best = v;
                        break;
                    }
            if (best < 0)
                for (int v = 0; v < N; ++v)
                    if (!done[v])
                    {
                        best = v;
                        break;
                    }
            done[best] = 1;
            ord[k] = best;
            pos[best] = k;
            for (int v : succ[best])
                --rem[v];
        }
    }
    evalFull(ord, curC, curG, curE);

    vector<int> bestOrd = ord;
    bool haveValid = (curC <= B);
    double bestScore = haveValid ? logScore(curC, curG, curE) : -1e300;
    if (!haveValid)
    {
        vector<int> p1Best = ord;
        ll p1BestC = curC;
        while (curC > B && elapsed() < TIME_LIMIT * 0.85)
        {
            double t0 = calibrate(1) * 0.5, t1 = t0 * 1e-4;
            double start = elapsed(), span = TIME_LIMIT * 0.3;
            double T = t0;
            ll it = 0;
            while (true)
            {
                if ((it++ & 255) == 0)
                {
                    double fr = (elapsed() - start) / span;
                    if (fr >= 1.0 || elapsed() > TIME_LIMIT * 0.85)
                        break;
                    T = t0 * pow(t1 / t0, fr);
                }
                Move mv;
                if (!randomMove(mv))
                    continue;
                double d = deltaObj(1, mv);
                if (d >= 0 || rnd01() < exp(d / T))
                {
                    applyMove(mv);
                    if (curC < p1BestC)
                    {
                        p1BestC = curC;
                        p1Best = ord;
                    }
                    if (curC <= B)
                        break;
                }
            }
            if (curC > B)
            {
                ord = p1Best;
                for (int k = 0; k < N; ++k)
                    pos[ord[k]] = k;
                evalFull(ord, curC, curG, curE);
            }
        }
        if (curC <= B)
        {
            haveValid = true;
            bestOrd = ord;
            bestScore = logScore(curC, curG, curE);
        }
        else
            bestOrd = ord;
    }

    if (haveValid)
    {
        double t0 = calibrate(2) * T0M, t1 = t0 * T1R;
        double start = elapsed(), span = TIME_LIMIT - start;
        double T = t0;
        ll it = 0;
        double cur = logScore(curC, curG, curE);
        while (true)
        {
            if ((it++ & 255) == 0)
            {
                double fr = (elapsed() - start) / span;
                if (fr >= 1.0)
                    break;
                T = t0 * pow(t1 / t0, fr);
            }
            Move mv;
            if (!randomMove(mv))
                continue;
            if (curC + mv.dC > B)
                continue;
            double d = deltaObj(2, mv);
            if (d >= 0 || rnd01() < exp(d / T))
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