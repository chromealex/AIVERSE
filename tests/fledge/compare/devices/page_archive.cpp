#include "engine/gfx/VirtualTextureArchiveManifest.h"
#include "ar.h"
#include <random>
#include <regex>
#include <chrono>
using namespace nemi; using namespace nemi::gfx; namespace fs = std::filesystem;
using Row = std::array<int64_t, 14>;
fl_str t(const std::string& s) { return {s.data(), int64_t(s.size())}; }
Row row(const VirtualTextureArchiveVersion& v) { return {int64_t(v.revision), int64_t(v.contentHash), v.width, v.height, v.baseTilesX, v.baseTilesY, v.mipLevels, v.virtualLayers, v.pageSize, v.gutter, int64_t(v.addressU), int64_t(v.addressV), int64_t(v.pageCount), int64_t(v.archiveBytes)}; }
std::string tree(const fs::path& root) { std::vector<fs::path> p; if (fs::exists(root)) for (auto& e : fs::recursive_directory_iterator(root)) p.push_back(e.path()); std::sort(p.begin(), p.end()); std::string out;
    for (auto& f : p) { out += fs::relative(f, root).generic_string() + "\n"; if (fs::is_regular_file(f)) { std::ifstream i(f, std::ios::binary); std::stringstream s; s << i.rdbuf(); out += s.str(); } } return out; }
double now() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
struct Images { std::span<const VirtualTextureArchiveLayer> l; };
std::string pack(const fs::path& root, uint64_t rev, std::span<const VirtualTextureArchiveLayer> l, const VirtualTextureArchivePackConfig& c, Row& a) {
    a = {int64_t(rev)}; a[8] = c.pageSize; a[9] = c.gutter; a[10] = int(c.addressU); a[11] = int(c.addressV);
    std::vector<int64_t> s; for (auto& x : l) { s.push_back(x.width); s.push_back(x.height); s.push_back(int64_t(x.rgba.size())); }
    int64_t lim[3] = {int64_t(c.maxArchiveBytes), int64_t(c.maxPages), int64_t(c.maxSourceBytes)}; Images im{l};
    fl_str r = ar_pack(t(root.string()), {a.data(), 14}, {s.data(), int64_t(s.size())}, {lim, 3}, {[](void* me, int32_t i) -> void* { return const_cast<uint8_t*>(static_cast<Images*>(me)->l[size_t(i)].rgba.data()); }, &im});
    return {r.ptr, size_t(r.len)}; }
std::string load(const fs::path& d, Row& a, int64_t mb, int64_t mp, uint64_t rev) { a = {int64_t(rev)}; int64_t lim[2] = {mb, mp}; fl_str r = ar_load(t(d.string()), {a.data(), 14}, {lim, 2}); return {r.ptr, size_t(r.len)}; }
int main(int argc, char** argv) {
    ar_on_error([](void*, const char* j) { puts(j); }, nullptr);
    std::mt19937 r(atoi(argv[1])); double until = now() + atof(argv[2]) * 1000; fs::path tmp = fs::temp_directory_path() / ("arfz" + std::string(argv[1])); fs::remove_all(tmp); fs::create_directories(tmp);
    int bad = 0, n = 0, packed = 0, loaded = 0, refused = 0; std::map<std::string, int> why;
    auto pick = [&](int lo, int hi) { return lo + int(r() % uint32_t(hi - lo + 1)); };
    while (now() < until && bad < 6) {
        ++n; const fs::path A = tmp / "a" / "x", B = tmp / "b" / "x"; if (r() % 3) { fs::remove_all(A); fs::remove_all(B); }
        VirtualTextureArchivePackConfig c; c.pageSize = r() % 12 ? pick(4, 40) : pick(0, 5000); c.gutter = r() % 12 ? pick(0, c.pageSize > 8 ? 3 : 1) : pick(-1, 30);
        c.addressU = SamplerAddressMode(r() % 20 ? r() % 3 : 3); c.addressV = SamplerAddressMode(r() % 3); if (r() % 10 == 0) c.maxPages = size_t(pick(0, 40)); if (r() % 10 == 0) c.maxArchiveBytes = size_t(pick(0, 60000)); if (r() % 10 == 0) c.maxSourceBytes = size_t(pick(0, 9000));
        int w = r() % 20 ? pick(1, 70) : pick(-1, 1), h = pick(1, 50), k = r() % 20 ? pick(1, 3) : pick(0, 17);
        std::vector<std::vector<uint8_t>> px; std::vector<VirtualTextureArchiveLayer> l;
        for (int i = 0; i < k; ++i) { int lw = r() % 40 ? w : w + 1; std::vector<uint8_t> p(size_t(std::max(0, lw)) * h * 4 + (r() % 40 ? 0 : 1)); for (auto& b : p) b = uint8_t(r()); px.push_back(std::move(p)); l.push_back({lw, h, {}}); }
        for (int i = 0; i < k; ++i) l[i].rgba = px[i];
        uint64_t rev = r() % 4 ? r() % 5 : (uint64_t(r()) << 32 | r());
        VirtualTextureArchiveVersion v; std::string e; bool ok = VirtualTexturePageArchiveWriter::pack(A, rev, l, c, v, e); Row a; std::string f = pack(B, rev, l, c, a);
        ++why[e];
        if (ok != f.empty() || e != f || (ok && row(v) != a) || tree(A) != tree(B)) { ++bad; printf("pack %d: [%s] [%s] row %d tree %d\n", n, e.c_str(), f.c_str(), row(v) == a, tree(A) == tree(B)); for (int i = 0; i < 14; ++i) printf(" %ld/%ld", row(v)[i], a[i]); puts(""); continue; }
        if (!ok) { ++refused; continue; } ++packed;
        fs::path da = v.directory, db = B / da.filename();
        for (int s = 0; s < 6; ++s) {
            std::ifstream in(da / "manifest.json"); std::stringstream ss; ss << in.rdbuf(); std::string good = ss.str(), m = good; in.close(); std::vector<std::pair<fs::path, fs::path>> undo;
            const int what = s == 0 ? 0 : pick(1, 7); auto both = [&](auto f2) { f2(da); f2(db); };
            if (what == 1) { size_t at = r() % m.size(); m[at] = "0129,:\"{}-. aZ"[r() % 14]; }
            if (what == 2) { static const char* keys[] = {"revision", "width", "height", "tilesX", "tilesY", "mipLevels", "virtualLayers", "physicalPageSize", "gutter", "interiorPageSize", "pageCount", "archiveBytes"}; std::string key = std::string("\"") + keys[r() % 12] + "\": "; size_t at = m.find(key) + key.size(), end = m.find_first_of(",\n", at);
                static const char* vals[] = {"0", "-1", "1", "2", "18446744073709551615", "18446744073709551616", "1.0", "1e2", "\"3\"", "null", "7", "2048"}; m.replace(at, end - at, vals[r() % 12]); }
            if (what == 3) { static const char* add[] = {"\"width\": 3,", "\"addressU\": \"repeat\",", "\"addressV\": \"border\",", "\"addressU\": 3,", "\"sourceSha256\": [],", "\"sourceSha256\": [\"0123456789abcdef0123456789abcdef0123456789abcdef0123456789ABCDEF\"],", "\"other\": [1, {\"a\": 2}],", "\"contentHashFNV64\": \"12\","}; m.insert(1, add[r() % 8]); }
            if (what == 4) { static const char* gone[] = {"  \"revision\"", "  \"contentHashFNV64\"", "  \"pageCount\"", "  \"interiorPageSize\"", "  \"width\"", "  \"schema\""}; size_t at = m.find(gone[r() % 6]); if (at != std::string::npos) m.erase(at, m.find('\n', at) + 1 - at); }
            if (what == 5) m = m.substr(0, r() % m.size());
            if (m != good) both([&](fs::path d) { std::ofstream(d / "manifest.json") << m; });
            int act = -1; fs::path pg;
            if (what == 6) { std::vector<fs::path> p; for (auto& x : fs::recursive_directory_iterator(da)) p.push_back(fs::relative(x.path(), da)); std::sort(p.begin(), p.end()); pg = p[r() % p.size()]; act = pick(0, 3);
                both([&](fs::path d) { fs::path q = d / pg, keep = d.parent_path() / "keep"; fs::rename(q, keep); if (act == 1) fs::create_symlink(keep, q); if (act == 2) std::ofstream(q) << "short"; if (act == 3) fs::create_directory(q); }); }
            const int64_t mb = r() % 8 ? 1 << 29 : pick(0, 90000), mp = r() % 8 ? 262144 : pick(0, 50); const uint64_t want = r() % 3 ? 0 : (r() % 2 ? rev : 77);
            VirtualTextureArchiveVersion o; std::string x; bool y = loadVirtualTextureArchiveManifest(da, o, x, size_t(mb), size_t(mp), want); Row b; std::string z = load(db, b, mb, mp, want); ++loaded;
            const std::string pf = "VT manifest parse failed"; static const std::regex zero("[:\\[, ]-?0[0-9]"); bool same = x == z || (x.starts_with(pf) && z.starts_with(pf));
            ++why[x.starts_with(pf) ? pf : x];
            if (z.starts_with(pf) && (!y || std::regex_search(m, zero) || std::regex_search(m, std::regex("[0-9]\\.[^0-9]")))) ; else if (y != z.empty() || !same || (y && row(o) != b)) { ++bad; printf("load %d/%d what %d act %d: [%s] [%s]\n%s\n", n, s, what, act, x.c_str(), z.c_str(), m.c_str()); }
            if (what == 6) both([&](fs::path d) { fs::path q = d / pg; fs::remove_all(q); fs::rename(d.parent_path() / "keep", q); });
            if (m != good) both([&](fs::path d) { std::ofstream(d / "manifest.json") << good; });
        }
    }
    printf("%d rounds, packed %d refused %d loads %d bad %d\n", n, packed, refused, loaded, bad); if (argc > 3) for (auto& [k, v] : why) printf("%6d %s\n", v, k.c_str());
    std::vector<uint8_t> big(2048 * 2048 * 4); for (auto& b : big) b = uint8_t(r()); VirtualTextureArchiveLayer bl{2048, 2048, big}; VirtualTextureArchivePackConfig bc; double o = 1e9, w = 1e9, ol = 1e9, wl = 1e9;
    for (int k = 0; k < 5; ++k) { fs::remove_all(tmp / "p"); fs::remove_all(tmp / "q"); VirtualTextureArchiveVersion v; std::string e; Row a; double s = now(); VirtualTexturePageArchiveWriter::pack(tmp / "p", 1, {&bl, 1}, bc, v, e); double m = now(); pack(tmp / "q", 1, {&bl, 1}, bc, a); double z = now(); o = std::min(o, m - s); w = std::min(w, z - m);
        const fs::path vd = v.directory; s = now(); for (int i = 0; i < 20; ++i) if (!loadVirtualTextureArchiveManifest(vd, v, e)) puts(e.c_str()); m = now(); for (int i = 0; i < 20; ++i) load(tmp / "q" / vd.filename(), a, 1 << 29, 262144, 0); z = now(); ol = std::min(ol, (m - s) / 20); wl = std::min(wl, (z - m) / 20); }
    printf("2048x2048: write old %.1f new %.1f ms, read old %.2f new %.2f ms\n", o, w, ol, wl); fs::remove_all(tmp); return bad;
}
