import sys, time, math, heapq, gc
from random import random, seed

TIME_LIMIT = 4.80

def main():
    t_start = time.perf_counter()
    seed(20261208)
    buf = sys.stdin.buffer.read()

    def tokens():
        n = len(buf); i = 0; CH = 1 << 18
        while i < n:
            j = i + CH
            if j >= n:
                j = n
            else:
                while j < n and buf[j] not in b" \t\r\n\x0b\x0c": j += 1
            for t in buf[i:j].split(): yield t
            i = j
            gc.collect()

    tok = tokens(); nx = tok.__next__
    N = int(nx()); L0 = int(nx()); B = int(nx())
    O = [0] * N; Pin = [0] * N; Pout = [0] * N
    Qsum = 0.0
    for i in range(N):
        Qsum += float(nx()); O[i] = int(nx()); Pin[i] = int(nx()); Pout[i] = int(nx())
    W = N + 1
    S = [0.0] * (W * W); R = [0.0] * (W * W)
    for i in range(N):
        base = i * W
        for j in range(N): S[base + j] = float(nx())
    for i in range(N):
        base = i * W
        for j in range(N): R[base + j] = float(nx())
    M = int(nx())
    succ = [[] for _ in range(N)]; pred = [[] for _ in range(N)]
    for _ in range(M):
        u = int(nx()) - 1; v = int(nx()) - 1
        succ[u].append(v); pred[v].append(u)
    Lo = [0] * N; Hi = [0] * N
    for i in range(N):
        Lo[i] = int(nx()) - 1; Hi[i] = int(nx()) - 1
    del tok, nx, buf
    gc.collect()

    if N == 1:
        sys.stdout.write("1\n"); return

    def elapsed():
        return time.perf_counter() - t_start

    indeg = [len(pred[v]) for v in range(N)]
    topo = []
    d = indeg[:]; st = [v for v in range(N) if d[v] == 0]
    while st:
        u = st.pop(); topo.append(u)
        for v in succ[u]:
            d[v] -= 1
            if d[v] == 0: st.append(v)
    rel = Lo[:]; dl = Hi[:]
    for u in topo:
        for v in succ[u]:
            if rel[u] + 1 > rel[v]: rel[v] = rel[u] + 1
    for u in reversed(topo):
        for v in succ[u]:
            if dl[v] - 1 < dl[u]: dl[u] = dl[v] - 1

    ratio = [O[v] / Pin[v] for v in range(N)] 

    remC = [0] * N
    bucket = [[] for _ in range(N + 1)]

    def edf_feasible(k, rem, done):
        """Can all not-done jobs fill slots k..N-1 (EDF on tightened windows)?"""
        remC[:] = rem
        for b in bucket: del b[:]
        pq = []
        for v in range(N):
            if not done[v] and remC[v] == 0:
                if rel[v] <= k: pq.append((dl[v], v))
                else: bucket[rel[v]].append(v)
        heapq.heapify(pq)
        for t in range(k, N):
            for v in bucket[t]: heapq.heappush(pq, (dl[v], v))
            if not pq: return False
            dd, v = heapq.heappop(pq)
            if dd < t: return False
            for w in succ[v]:
                remC[w] -= 1
                if remC[w] == 0:
                    r = rel[w] if rel[w] > t + 1 else t + 1
                    bucket[r if r < N else N].append(w)
        return True

    order = [0] * N
    built = True
    rem = indeg[:]; done = [False] * N
    for k in range(N):
        if (k & 15) == 0: gc.collect()
        cand = [v for v in range(N) if not done[v] and rem[v] == 0 and rel[v] <= k and dl[v] >= k]
        cand.sort(key=ratio.__getitem__)
        pick = -1
        for v in cand:
            done[v] = True
            for w in succ[v]: rem[w] -= 1
            if edf_feasible(k + 1, rem, done):
                pick = v; break
            done[v] = False
            for w in succ[v]: rem[w] += 1
        if pick < 0:
            built = False; break
        order[k] = pick
    if not built:
        rem = indeg[:]; done = [False] * N
        for k in range(N):
            best = -1
            for v in range(N):
                if done[v] or rem[v] or rel[v] > k: continue
                if best < 0 or dl[v] < dl[best] or (dl[v] == dl[best] and ratio[v] < ratio[best]):
                    best = v
            if best < 0:
                for v in range(N):
                    if not done[v] and rem[v] == 0: best = v; break
            if best < 0:
                for v in range(N):
                    if not done[v]: best = v; break
            done[best] = True; order[k] = best
            for w in succ[best]: rem[w] -= 1

    gc.collect()
    pos = [0] * N
    for k in range(N): pos[order[k]] = k

    def eval_full():
        ctx = L0; c = 0; g = 0.0; e = 0.0
        for k in range(N):
            a = order[k]
            c += Pin[a] * ctx + Pout[a] * O[a]
            ctx += O[a]
            if k + 1 < N:
                g += S[a * W + order[k + 1]]; e += R[a * W + order[k + 1]]
        return c, g, e

    def log_score(c, g, e):
        qg = Qsum + g
        if qg < 1e-12: qg = 1e-12
        return math.log(qg) - c / B - 0.002 * e

    def random_move():
        p = int(random() * N); x = order[p]
        if random() < 0.7:
            Wd = 12 if N - 1 > 12 else N - 1
            q = p + int(random() * (2 * Wd + 1)) - Wd
        else:
            q = Lo[x] + int(random() * (Hi[x] - Lo[x] + 1))
        if q < 0 or q >= N or q == p: return None
        if random() < 0.6:
            if q < Lo[x] or q > Hi[x]: return None
            sO = 0; sP = 0
            if q > p:
                for v in succ[x]:
                    if pos[v] <= q: return None
                for i in range(p + 1, q + 1):
                    y = order[i]
                    if i - 1 < Lo[y]: return None
                    sO += O[y]; sP += Pin[y]
                dC = Pin[x] * sO - O[x] * sP
                c = order[q]; dd = order[q + 1] if q + 1 < N else N
            else:
                for u in pred[x]:
                    if pos[u] >= q: return None
                for i in range(q, p):
                    y = order[i]
                    if i + 1 > Hi[y]: return None
                    sO += O[y]; sP += Pin[y]
                dC = O[x] * sP - Pin[x] * sO
                c = order[q - 1] if q > 0 else N; dd = order[q]
            a = order[p - 1] if p > 0 else N
            b = order[p + 1] if p + 1 < N else N
            aW = a * W; xW = x * W; cW = c * W
            dG = -S[aW + x] - S[xW + b] - S[cW + dd] + S[aW + b] + S[cW + x] + S[xW + dd]
            dE = -R[aW + x] - R[xW + b] - R[cW + dd] + R[aW + b] + R[cW + x] + R[xW + dd]
            return (0, p, q, dC, dG, dE)

        if p > q: p, q = q, p
        x = order[p]; y = order[q]
        if q < Lo[x] or q > Hi[x] or p < Lo[y] or p > Hi[y]: return None
        for v in succ[x]:
            if pos[v] <= q: return None
        for u in pred[y]:
            if pos[u] >= p: return None
        sO = 0; sP = 0
        for i in range(p + 1, q):
            z = order[i]; sO += O[z]; sP += Pin[z]
        dC = (Pin[x] - Pin[y]) * sO + (O[y] - O[x]) * sP + O[y] * Pin[x] - O[x] * Pin[y]
        idx = []
        for e in (p - 1, p, q - 1, q):
            if 0 <= e <= N - 2 and e not in idx: idx.append(e)
        g0 = 0.0; e0 = 0.0
        for e in idx:
            k1 = order[e] * W + order[e + 1]; g0 += S[k1]; e0 += R[k1]
        order[p] = y; order[q] = x
        g1 = 0.0; e1 = 0.0
        for e in idx:
            k1 = order[e] * W + order[e + 1]; g1 += S[k1]; e1 += R[k1]
        order[p] = x; order[q] = y
        return (1, p, q, dC, g1 - g0, e1 - e0)

    def apply_move(mv):
        t, p, q = mv[0], mv[1], mv[2]
        if t == 0:
            x = order[p]
            if q > p:
                for i in range(p, q):
                    y = order[i + 1]; order[i] = y; pos[y] = i
            else:
                for i in range(p, q, -1):
                    y = order[i - 1]; order[i] = y; pos[y] = i
            order[q] = x; pos[x] = q
        else:
            x = order[p]; y = order[q]
            order[p] = y; order[q] = x; pos[y] = p; pos[x] = q

    def delta_obj(phase, mv, curG):
        if phase == 1:
            return -mv[3] / B
        qg0 = Qsum + curG
        if qg0 < 1e-12: qg0 = 1e-12
        qg1 = qg0 + mv[4]
        if qg1 < 1e-12: qg1 = 1e-12
        return math.log(qg1 / qg0) - mv[3] / B - 0.002 * mv[5]

    def calibrate(phase, curG):
        s = 0.0; cnt = 0; tries = 0
        while tries < 4000 and cnt < 1500:
            tries += 1
            mv = random_move()
            if mv is None: continue
            dv = abs(delta_obj(phase, mv, curG))
            if dv > 0: s += dv; cnt += 1
        return s / cnt if cnt else 1e-6

    curC, curG, curE = eval_full()

    have_valid = curC <= B
    best_order = order[:]
    best_score = log_score(curC, curG, curE) if have_valid else -1e300
    if not have_valid:
        p1_best = order[:]; p1_bestC = curC
        while curC > B and elapsed() < TIME_LIMIT * 0.85:
            t0 = calibrate(1, curG) * 0.5; t1 = t0 * 1e-4
            gc.collect()
            start = elapsed(); span = TIME_LIMIT * 0.3
            T = t0; iters = 0
            while True:
                iters += 1
                if (iters & 255) == 0:
                    if (iters & 4095) == 0: gc.collect()
                    now = elapsed(); fr = (now - start) / span
                    if fr >= 1.0 or now > TIME_LIMIT * 0.85: break
                    T = t0 * (t1 / t0) ** fr
                mv = random_move()
                if mv is None: continue
                dv = -mv[3] / B
                if dv >= 0 or random() < math.exp(dv / T):
                    apply_move(mv)
                    curC += mv[3]; curG += mv[4]; curE += mv[5]
                    if curC < p1_bestC: p1_bestC = curC; p1_best[:] = order
                    if curC <= B: break
            if curC > B:
                order[:] = p1_best
                for k in range(N): pos[order[k]] = k
                curC, curG, curE = eval_full()
        if curC <= B:
            have_valid = True; best_order = order[:]; best_score = log_score(curC, curG, curE)
        else:
            best_order = order[:]

    if have_valid:
        t0 = calibrate(2, curG) * 1.0; t1 = t0 * 1e-2
        gc.collect()
        start = elapsed(); span = TIME_LIMIT - start
        T = t0; iters = 0
        cur = log_score(curC, curG, curE)
        log = math.log; exp = math.exp
        while True:
            iters += 1
            if (iters & 255) == 0:
                if (iters & 4095) == 0: gc.collect()
                fr = (elapsed() - start) / span
                if fr >= 1.0: break
                T = t0 * (t1 / t0) ** fr
            mv = random_move()
            if mv is None: continue
            dC = mv[3]
            if curC + dC > B: continue
            qg0 = Qsum + curG
            if qg0 < 1e-12: qg0 = 1e-12
            qg1 = qg0 + mv[4]
            if qg1 < 1e-12: qg1 = 1e-12
            dv = log(qg1 / qg0) - dC / B - 0.002 * mv[5]
            if dv >= 0 or random() < exp(dv / T):
                apply_move(mv)
                curC += dC; curG += mv[4]; curE += mv[5]; cur += dv
                if cur > best_score + 1e-12:
                    best_score = cur; best_order[:] = order

    sys.stdout.write(" ".join(str(a + 1) for a in best_order) + "\n")

main()