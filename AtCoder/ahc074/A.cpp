#include <bits/stdc++.h>
using namespace std;

const int H = 14;          // number of handle windows (tunable: try 10..18)

int N, K, P, R, M;         // M = number of machinery windows = N - H
vector<string> A, S;       // item barcodes, sheet designs
vector<int> handleCols;    // window of each handle stack
vector<int> machCols;      // machinery windows; black single for machCols[i] is sheet 1+i
vector<int> sheetOfItem;   // pool sheet of each item, or -1
vector<int> stackOf;       // handle stack of each pool sheet, or -1

// Sheet layout: 0 = W (white on machinery windows), 1..M = black singles, M+1.. = pool
bool isPool(int k) { return k > M; }

struct State {
    vector<int> o;   // sheet order, top to bottom
    int active;      // pool sheet currently lifted to the top, or -1
};
typedef vector<pair<int,int>> Ops;

int idxOf(const vector<int>& o, int k) {
    for (int i = 0; i < (int)o.size(); i++) if (o[i] == k) return i;
    return -1;
}
int poolStart(const vector<int>& o) {
    for (int i = 0; i < (int)o.size(); i++) if (isPool(o[i])) return i;
    return o.size();
}

// Move sheet k: to the top, right after sheet `anchor`, or right before the first pool sheet.
enum { TOP, AFTER, BEFORE_POOL };
void mv(State& s, Ops& ops, int k, int type, int anchor = -1) {
    s.o.erase(find(s.o.begin(), s.o.end(), k));
    int d;
    if (type == TOP) d = 0;
    else if (type == AFTER) d = idxOf(s.o, anchor) + 1;
    else d = poolStart(s.o);
    s.o.insert(s.o.begin() + d, k);
    ops.push_back({k, d});
}

// Pool sheets of stack h, top to bottom.
vector<int> members(const vector<int>& o, int h) {
    vector<int> r;
    for (int k : o) if (isPool(k) && stackOf[k] == h) r.push_back(k);
    return r;
}

// Make handle window of stack h show color `need`.
bool fixHandle(State& s, Ops& ops, int h, char need) {
    int col = handleCols[h];
    while (true) {
        vector<int> mem = members(s.o, h);
        if (mem.empty()) return false;
        if (S[mem[0]][col] == need) return true;
        int good = -1;
        for (int k : mem) if (S[k][col] == need) { good = k; break; }
        if (good < 0) return false;
        mv(s, ops, mem[0], AFTER, good);   // wrong top goes right below a correct sheet
    }
}

// Put the lifted sheet back into the pool (below the machinery).
void returnActive(State& s, Ops& ops, int t, int targetSheet) {
    if (s.active < 0) return;
    int y = s.active;
    s.active = -1;
    int h = stackOf[y], col = handleCols[h];
    if (targetSheet >= 0 && stackOf[targetSheet] == h) {   // same stack as target: stay out of the way
        mv(s, ops, y, AFTER, targetSheet);
        return;
    }
    if (S[y][col] == A[t][col]) {                            // its color is what we need: put on top of stack
        mv(s, ops, y, BEFORE_POOL);
        return;
    }
    int curTop = -1;                                         // otherwise keep the current stack top on top
    for (int k : s.o) if (k != y && isPool(k) && stackOf[k] == h) { curTop = k; break; }
    if (curTop < 0) mv(s, ops, y, BEFORE_POOL);
    else mv(s, ops, y, AFTER, curTop);
}

// Option 1: lift the item's own sheet to the top.
bool planSheet(State s, int t, Ops& ops, State& out) {
    int x = sheetOfItem[t];
    if (x < 0) return false;
    returnActive(s, ops, t, x);
    int h = stackOf[x];
    while (true) {                                           // dig x free in its stack
        vector<int> mem = members(s.o, h);
        if (mem[0] == x) break;
        mv(s, ops, mem[0], AFTER, x);
    }
    mv(s, ops, x, TOP);
    s.active = x;
    for (int g = 0; g < H; g++)
        if (g != h && !fixHandle(s, ops, g, A[t][handleCols[g]])) return false;
    out = s;
    return true;
}

// Option 2: build the barcode with the machinery.
bool planMach(State s, int t, Ops& ops, State& out) {
    returnActive(s, ops, t, -1);
    for (int i = 0; i < M; i++) {                            // turn off unwanted blacks
        int b = 1 + i;
        bool on = idxOf(s.o, b) < idxOf(s.o, 0);
        if (on && A[t][machCols[i]] == '0') mv(s, ops, b, BEFORE_POOL);
    }
    int w = idxOf(s.o, 0), ps = poolStart(s.o), last = -1;
    for (int i = w + 1; i < ps; i++) {                       // deepest wanted black below W
        int b = s.o[i];
        if (A[t][machCols[b - 1]] == '1') last = b;
    }
    if (last >= 0) {
        mv(s, ops, 0, AFTER, last);                          // slide W down: everything passed turns black
        int w2 = idxOf(s.o, 0);
        vector<int> above(s.o.begin(), s.o.begin() + w2);
        for (int b : above)                                  // turn the unwanted ones back off
            if (A[t][machCols[b - 1]] == '0') mv(s, ops, b, BEFORE_POOL);
    }
    for (int g = 0; g < H; g++)
        if (!fixHandle(s, ops, g, A[t][handleCols[g]])) return false;
    out = s;
    return true;
}

// ---------- exact simulator used to double-check every plan ----------
bool visible(const vector<int>& o, int k) {
    for (int j = 0; j < N; j++) {
        if (S[k][j] == '.') continue;
        for (int x : o) if (S[x][j] != '.') { if (x == k) return true; break; }
    }
    return false;
}
string display(const vector<int>& o) {
    string r(N, '0');
    for (int j = 0; j < N; j++)
        for (int x : o) if (S[x][j] != '.') { r[j] = S[x][j]; break; }
    return r;
}
bool verify(vector<int> o, const Ops& ops, const string& target) {
    if ((int)ops.size() > 2 * K) return false;
    for (auto [k, d] : ops) {
        if (d < 0 || d >= K || !visible(o, k)) return false;
        o.erase(find(o.begin(), o.end(), k));
        o.insert(o.begin() + d, k);
    }
    return display(o) == target;
}

int main() {
    cin >> N >> K >> P >> R;
    A.resize(P);
    for (auto& s : A) cin >> s;

    // ---------- design ----------
    M = N - H;
    vector<int> isHandle(N, -1);
    for (int i = 0; i < H; i++) { handleCols.push_back(i); isHandle[i] = i; }
    for (int j = H; j < N; j++) machCols.push_back(j);

    S.assign(K, string(N, '.'));
    stackOf.assign(K, -1);
    sheetOfItem.assign(P, -1);
    for (int j : machCols) S[0][j] = '0';
    for (int i = 0; i < M; i++) S[1 + i][machCols[i]] = '1';

    int poolCount = min(K - M - 1, P);
    vector<int> cnt(H, 0), ones(H, 0);
    for (int item = 0; item < poolCount; item++) {
        int k = M + 1 + item;
        int best = 0, bestScore = INT_MAX;
        for (int g = 0; g < H; g++) {        // balance stack sizes, mix both colors in each stack
            bool one = A[item][handleCols[g]] == '1';
            int same = one ? ones[g] : cnt[g] - ones[g];
            int score = cnt[g] * 2 + (same > cnt[g] - same ? 1 : 0);
            if (score < bestScore) { bestScore = score; best = g; }
        }
        stackOf[k] = best;
        cnt[best]++;
        if (A[item][handleCols[best]] == '1') ones[best]++;
        sheetOfItem[item] = k;
        for (int j = 0; j < N; j++)
            if (isHandle[j] < 0 || isHandle[j] == best) S[k][j] = A[item][j];
    }
    for (int k = 0; k < K; k++) cout << S[k] << '\n';
    cout.flush();

    // ---------- orders ----------
    State st;
    st.o.resize(K);
    iota(st.o.begin(), st.o.end(), 0);
    st.active = -1;

    for (int r = 0; r < R; r++) {
        int t;
        if (!(cin >> t) || t < 0) return 0;

        vector<pair<Ops, State>> cands;
        { Ops ops; State out; if (planSheet(st, t, ops, out)) cands.push_back({ops, out}); }
        { Ops ops; State out; if (planMach(st, t, ops, out)) cands.push_back({ops, out}); }
        sort(cands.begin(), cands.end(),
             [](auto& a, auto& b) { return a.first.size() < b.first.size(); });

        Ops chosen;
        for (auto& c : cands)
            if (verify(st.o, c.first, A[t])) { chosen = c.first; st = c.second; break; }

        string buf = to_string(chosen.size()) + "\n";
        for (auto [k, d] : chosen) buf += to_string(k) + " " + to_string(d) + "\n";
        cout << buf;
        cout.flush();
    }
    return 0;
}