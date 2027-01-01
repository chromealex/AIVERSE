// Meshes that break and are cut (engine/fledge/Breaking.h): closed pieces that fill the body, the look of the new sides.
#include "engine/fledge/Breaking.h"
#include "tests/AlwaysCheck.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <map>

using namespace nemi::fledge;

namespace {

using Place = std::array<float, 3>;

Place place(const BreakMesh& m, int32_t i) {
    const float* p = m.corners[size_t(i)].position;
    return {p[0], p[1], p[2]};
}

// A block with `n` by `n` squares on each side.
BreakMesh block(float x, float y, float z, int n) {
    BreakMesh m;
    const float half[3] = {x / 2, y / 2, z / 2};
    for (int axis = 0; axis < 3; ++axis)
        for (int sign = -1; sign <= 1; sign += 2) {
            const int u = (axis + 1) % 3, v = (axis + 2) % 3;
            const auto first = int32_t(m.corners.size());
            for (int j = 0; j <= n; ++j)
                for (int i = 0; i <= n; ++i) {
                    BreakCorner c;
                    c.position[axis] = float(sign) * half[axis];
                    c.position[u] = float(sign * (2 * i - n)) / float(n) * half[u];
                    c.position[v] = float(2 * j - n) / float(n) * half[v];
                    c.normal[axis] = float(sign);
                    c.uv[0] = float(i) / float(n);
                    c.uv[1] = float(j) / float(n);
                    c.tangent[0] = 0;
                    c.tangent[u] = float(sign);
                    c.color = 0xff80c0ffu;
                    c.joints[0] = 1;
                    c.joints[1] = 2;
                    c.weights[1] = uint8_t(std::lround((c.position[1] / y + 0.5f) * 255));
                    c.weights[0] = uint8_t(255 - c.weights[1]);
                    m.corners.push_back(c);
                }
            for (int j = 0; j < n; ++j)
                for (int i = 0; i < n; ++i) {
                    const int32_t a = first + j * (n + 1) + i, d = a + n + 1;
                    m.triangles.push_back({{a, a + 1, d + 1}});
                    m.triangles.push_back({{a, d + 1, d}});
                }
        }
    return m;
}

// Every edge has as many triangles one way as the other.
bool closed(const BreakMesh& m) {
    std::map<std::pair<Place, Place>, int> edges;
    for (const BreakTriangle& t : m.triangles)
        for (int k = 0; k < 3; ++k) {
            const Place a = place(m, t.corners[k]), b = place(m, t.corners[(k + 1) % 3]);
            if (a < b) ++edges[{a, b}];
            else if (b < a) --edges[{b, a}];
        }
    for (const auto& [edge, count] : edges)
        if (count) return false;
    return true;
}

double check(const std::vector<BreakPiece>& pieces, uint32_t color) {
    double volume = 0;
    for (const BreakPiece& p : pieces) {
        NEMI_TEST_CHECK(p.volume > 0 && p.area > 0 && !p.mesh.triangles.empty() && closed(p.mesh));
        volume += p.volume;
        bool inside = false;
        for (const BreakTriangle& t : p.mesh.triangles) {
            const BreakCorner& a = p.mesh.corners.at(size_t(t.corners[0]));
            const Place q = place(p.mesh, t.corners[0]), r = place(p.mesh, t.corners[1]), s = place(p.mesh, t.corners[2]);
            float n[3];
            for (int k = 0; k < 3; ++k) {
                const int i = (k + 1) % 3, j = (k + 2) % 3;
                n[k] = (r[size_t(i)] - q[size_t(i)]) * (s[size_t(j)] - q[size_t(j)]) - (r[size_t(j)] - q[size_t(j)]) * (s[size_t(i)] - q[size_t(i)]);
            }
            NEMI_TEST_CHECK(n[0] * a.normal[0] + n[1] * a.normal[1] + n[2] * a.normal[2] >= -1e-9f);
            NEMI_TEST_CHECK(a.color == (t.inside ? 0xffffffffu : color));
            inside = inside || t.inside != 0;
        }
        NEMI_TEST_CHECK(inside);
        for (const BreakCorner& c : p.mesh.corners) {
            NEMI_TEST_CHECK(c.weights[0] + c.weights[1] + c.weights[2] + c.weights[3] == 255);
            NEMI_TEST_CHECK(std::fabs(std::hypot(c.normal[0], c.normal[1], c.normal[2]) - 1) < 1e-4f);
            NEMI_TEST_CHECK(std::fabs(std::hypot(c.tangent[0], c.tangent[1], c.tangent[2]) - 1) < 1e-4f);
            for (int k = 0; k < 3; ++k) NEMI_TEST_CHECK(c.position[k] >= p.low[k] && c.position[k] <= p.high[k]);
        }
    }
    return volume;
}

void blows() {
    const BreakMesh wall = block(1.2f, 1.8f, 0.25f, 3);
    Blow blow;
    blow.seed = 9001;
    blow.at[0] = -0.1f;
    blow.count = 14;
    const auto pieces = breakMesh(wall, blow);
    NEMI_TEST_CHECK(pieces.size() >= 14);
    NEMI_TEST_CHECK(std::fabs(check(pieces, 0xff80c0ffu) - 0.54) < 1e-4);
    size_t beside = 0;
    for (size_t i = 0; i < pieces.size(); ++i) {
        const BreakPiece& p = pieces[i];
        NEMI_TEST_CHECK(!p.beside.empty() && p.turning[0] > 0 && p.turning[1] > 0 && p.turning[2] > 0);
        beside += p.beside.size();
        for (const int32_t other : p.beside) {
            const auto& back = pieces[size_t(other)].beside;
            NEMI_TEST_CHECK(std::count(back.begin(), back.end(), int32_t(i)) == 1);
        }
    }
    NEMI_TEST_CHECK(beside < pieces.size() * (pieces.size() - 1));
    const auto again = breakMesh(wall, blow);
    NEMI_TEST_CHECK(again.size() == pieces.size() && again[3].mesh.corners.size() == pieces[3].mesh.corners.size());

    const BreakMesh pane = block(1.2f, 1.5f, 0.008f, 1);
    blow.count = 0;
    blow.rim = 0.03f;
    const auto glass = breakMesh(pane, blow);
    NEMI_TEST_CHECK(glass.size() >= 10 && std::fabs(check(glass, 0xff80c0ffu) - 0.0144) < 1e-5);
    size_t rim = 0;
    for (const BreakPiece& p : glass) rim += p.border;
    NEMI_TEST_CHECK(rim > 0 && rim < glass.size());

    // A piece breaks again.
    blow.count = 6;
    blow.rim = -1;
    const auto smaller = breakMesh(pieces[0].mesh, blow);
    NEMI_TEST_CHECK(smaller.size() >= 2);
    double volume = 0;
    for (const BreakPiece& p : smaller) volume += p.volume;
    NEMI_TEST_CHECK(std::fabs(volume - pieces[0].volume) < 1e-5);
}

void cuts() {
    const BreakMesh box = block(1, 1, 1, 4);
    const auto two = cutMesh(box, {0.05f, -0.02f, 0}, {0.6f, 0.7f, 0.35f});
    NEMI_TEST_CHECK(two.size() == 2 && two[0].site == 0 && two[1].site == 1);
    NEMI_TEST_CHECK(std::fabs(check(two, 0xff80c0ffu) - 1) < 1e-5);
    size_t seams = 0;
    for (const BreakCorner& c : two[0].mesh.corners) seams += size_t(c.seam);
    NEMI_TEST_CHECK(seams > 0);
    NEMI_TEST_CHECK(cutMesh(box, {0, 5, 0}, {0, 1, 0}).empty());
    NEMI_TEST_CHECK(cutMesh(box, {0, 0.5f, 0}, {0, 1, 0}).empty());

    const BreakPiece whole = wholePiece(box);
    NEMI_TEST_CHECK(std::fabs(whole.volume - 1) < 1e-5f && whole.high[1] == 0.5f && whole.mesh.triangles.size() == box.triangles.size());

    BreakMesh wrong = box;
    wrong.triangles[0].corners[1] = 100000;
    NEMI_TEST_CHECK(cutMesh(wrong, {0, 0, 0}, {0, 1, 0}).empty() && breakMesh(wrong, {}).empty() && breakMesh({}, {}).empty());
}

} // namespace

int main() {
    blows();
    cuts();
}
