// The two loops of HeatField.cpp for one instruction set. The includer defines HEAT_FN, HEAT_NAME(x), V, kLanes and the
// operations. Mixed groups of cells and row ends run the scalar reference, so every backend gives the same integers.
HEAT_FN void HEAT_NAME(temperatures)(const uint8_t* m, const int32_t* e, const HeatLaw* laws, const int32_t* airT, const int32_t* airG, int32_t* t, int32_t* g, int n) {
    int x = 0;
    for (; x + kLanes <= n; x += kLanes) {
        bool same = true;
        for (int k = 1; k < kLanes; ++k) same &= m[x + k] == m[x];
        if (!same) { for (int k = 0; k < kLanes; ++k) cellState(m[x + k], e[x + k], laws, airT[x + k], airG[x + k], t[x + k], g[x + k]); continue; }
        if (!m[x]) { STORE(t + x, LOAD(airT + x)); STORE(g + x, LOAD(airG + x)); continue; }
        const HeatLaw& l = laws[m[x]];
        const V h = LOAD(e + x), over = SUB(h, SET(l.meltTo));
        const V s = MIN(SRA(MUL(SRA(h, 6), SET(l.solidRate)), 11), SET(l.melts));
        const V w = MIN(SRA(MUL(SRA(MAX(over, SET(0)), 6), SET(l.liquidRate)), 11), SET(l.boils ? l.boils - l.melts : 1 << 20));
        STORE(t + x, ADD(s, w));
        const V hot = GREATER(h, SET(l.meltFrom + (l.meltTo - l.meltFrom) / 2 - 1));
        STORE(g + x, PICK(hot, SET(l.liquidFlow), SET(l.solidFlow)));
    }
    for (; x < n; ++x) cellState(m[x], e[x], laws, airT[x], airG[x], t[x], g[x]);
}
HEAT_FN void HEAT_NAME(exchange)(const uint8_t* m, const int32_t* t, const int32_t* g, const ptrdiff_t* next, int32_t* e, int n) {
    int x = 0;
    for (; x + kLanes <= n; x += kLanes) {
        int32_t wide[kLanes];
        int any = 0;
        for (int k = 0; k < kLanes; ++k) { wide[k] = m[x + k] ? -1 : 0; any |= wide[k]; }
        if (!any) continue;
        const V tc = LOAD(t + x), gc = LOAD(g + x);
        V sum = SET(0);
        for (int d = 0; d < 6; ++d) {
            const V p = MUL(SUB(LOAD(t + x + next[d]), tc), MIN(LOAD(g + x + next[d]), gc));
            sum = ADD(sum, SRA(ADD(p, AND(SRA(p, 31), SET(255))), 8));       // towards zero: both sides see the same number
        }
        STORE(e + x, ADD(LOAD(e + x), AND(sum, LOAD(wide))));
    }
    for (; x < n; ++x) cellExchange(m[x], t + x, g + x, next, e[x]);
}
