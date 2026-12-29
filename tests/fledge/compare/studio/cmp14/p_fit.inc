std::vector<uint8_t> fitImage(const std::vector<uint8_t>& rgba, int w, int h, int maxSide, int& ow, int& oh) {
    const double k = std::min(1.0, double(maxSide) / double(std::max(w, h)));
    ow = std::max(1, int(w * k)); oh = std::max(1, int(h * k));
    if (ow == w && oh == h) return rgba;
    std::vector<uint8_t> out(size_t(ow) * size_t(oh) * 4);
    for (int y = 0; y < oh; ++y) {
        const int y0 = int(int64_t(y) * h / oh), y1 = std::max(y0 + 1, int(int64_t(y + 1) * h / oh));
        for (int x = 0; x < ow; ++x) {
            const int x0 = int(int64_t(x) * w / ow), x1 = std::max(x0 + 1, int(int64_t(x + 1) * w / ow));
            uint32_t sum[4] = {0, 0, 0, 0}, n = 0;
            for (int sy = y0; sy < y1; ++sy) for (int sx = x0; sx < x1; ++sx, ++n) {
                const uint8_t* p = &rgba[(size_t(sy) * size_t(w) + size_t(sx)) * 4];
                for (int c = 0; c < 4; ++c) sum[c] += p[c];
            }
            uint8_t* q = &out[(size_t(y) * size_t(ow) + size_t(x)) * 4];
            for (int c = 0; c < 4; ++c) q[c] = uint8_t(sum[c] / n);
        }
    }
    return out;
}
