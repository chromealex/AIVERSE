// The loops of SoftGround.cpp for one instruction set (engine/core/simd/Int32Kernels.inl); row ends run the scalar reference.
KERNEL void slide(const int32_t* c, ptrdiff_t wide, int32_t straight, int32_t corner, int32_t* h, int32_t* top, int n, int32_t& changed) {
    const ptrdiff_t next[]{-1, 1, -wide, wide, -wide - 1, -wide + 1, wide - 1, wide + 1};
    int x = 0;
    V any = SET(0);
    const V zero = SET(0);
    for (; x + kLanes <= n; x += kLanes) {
        const V own = LOAD(c + x);
        V sum = zero;
        for (int d = 0; d < 8; ++d) {
            const V limit = SET(d < 4 ? straight : corner), up = SUB(LOAD(c + x + next[d]), own);
            const V in = MAX(SUB(up, limit), zero), out = MAX(SUB(SUB(zero, up), limit), zero);
            sum = ADD(sum, d < 4 ? SUB(SRA(in, 3), SRA(out, 3)) : SUB(SRA(in, 4), SRA(out, 4)));
        }
        const V now = ADD(own, sum), t = LOAD(top + x);
        STORE(h + x, now);
        STORE(top + x, MAX(ADD(t, MIN(sum, zero)), now));
        any = ADD(any, ADD(GREATER(sum, zero), GREATER(zero, sum)));
    }
    int32_t lanes[kLanes];
    STORE(lanes, any);
    for (int k = 0; k < kLanes; ++k) changed -= lanes[k];
    for (; x < n; ++x) changed += slideCell(c + x, next, straight, corner, h[x], top[x]);
}
KERNEL void carry(const int32_t* h, const int32_t* top, const int32_t* bottom, int n, int32_t& cells, int64_t& depth) {
    int x = 0;
    V count = SET(0), sum = SET(0);
    for (; x + kLanes <= n; x += kLanes) {
        const V b = LOAD(bottom + x), under = GREATER(LOAD(h + x), b);
        count = SUB(count, under);
        sum = ADD(sum, AND(under, SRA(SUB(LOAD(top + x), b), 4)));
    }
    int32_t a[kLanes], s[kLanes];
    STORE(a, count); STORE(s, sum);
    for (int k = 0; k < kLanes; ++k) { cells += a[k]; depth += s[k]; }
    for (; x < n; ++x) carryCell(h[x], top[x], bottom[x], cells, depth);
}
