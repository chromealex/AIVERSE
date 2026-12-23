// Dense layers over kWide texels at once. A value is kWide floats in a row; `w` has nIn weights and a bias per output.
KERNEL void forward(const float* w, const float* x, float* y, int nOut, int nIn) {
    for (int o = 0; o < nOut; ++o, w += nIn + 1, y += kWide) for (int l = 0; l < kWide; l += kLanes) {
        V sum = SET(w[nIn]);
        for (int i = 0; i < nIn; ++i) sum = ADD(sum, MUL(SET(w[i]), LOAD(x + i * kWide + l)));
        STORE(y + l, sum);
    }
}
// dx += transposed w * dy; gw += dy * x, still one sum per texel lane
KERNEL void backward(const float* w, const float* x, const float* dy, float* dx, float* gw, int nOut, int nIn) {
    for (int o = 0; o < nOut; ++o, w += nIn + 1, gw += (nIn + 1) * kWide, dy += kWide) for (int l = 0; l < kWide; l += kLanes) {
        const V d = LOAD(dy + l);
        for (int i = 0; i < nIn; ++i) {
            float *to = dx + i * kWide + l, *g = gw + i * kWide + l;
            STORE(to, ADD(LOAD(to), MUL(SET(w[i]), d)));
            STORE(g, ADD(LOAD(g), MUL(d, LOAD(x + i * kWide + l))));
        }
        float* b = gw + nIn * kWide + l;
        STORE(b, ADD(LOAD(b), d));
    }
}
