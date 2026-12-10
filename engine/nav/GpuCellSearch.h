#pragma once
#include "engine/spatial/GpuComputeKernel.h"
#include "CellGridSearch.h"
#include "CellHpa.h"
#include "CellClusterHpa.h"
#include "CellFlowField.h"
#include <array>
#include <string>
#include <vector>

namespace aiverse::nav {

// GPU twins of the caller-rule cell searches (CellGridSearch.h, CellHpa.h, CellClusterHpa.h, CellFlowField.h),
// bit-identical. The caller's step rules stay on the CPU: they are baked once into a step table (CSR: per node its
// steps in the caller's own order, each (to, cost)), which is all the kernels read.
//  - Search, one thread per query: best-first search over a step table with keys (f, h, node), lazy deletion, a
//    settle budget and the closest-by-heuristic fallback of cellAStar. Heuristic: none (Dijkstra), octile 10/14 to the
//    goal on a W-wide grid, or a per-node table. Seeds carry start costs (multi-source fields). It is the twin of
//      cellAStar (map grid and cube-sphere paths: bakeCellSteps + octile or table heuristic),
//      cellMaskDijkstra / cellHpaClusterCosts and cellClusterCosts (HPA* intra-cluster costs: bakeCellMask /
//      bakeClusterSteps), cellHpaRoute / cellClusterHpaRoute (abstract route: bakeCellHpaRoute /
//      bakeClusterHpaRoute; start / goal costs come from Search queries first), cellFlowLocal (flow-field values,
//      reverse steps: bakeFlowSteps) and the entrance-graph distances D of hierarchical flow fields
//      (bakeFlowEntrances; D of every settled entrance equals the resumable CPU search).
//    Costs add as integerDijkstra does (a sum past UINT32_MAX - 1 is clamped there). Results per query:
//    (found, settled, path length, status: 2 heap overflow, 4 path overflow); g and parent stay in scratch at
//    [i * stride, + nodes) and [+ nodes, + 2 nodes); the path start .. goal (or .. the closest node) when a goal is
//    given.
//  - Descent, one thread per node: cellFlowDescent over a descent table (per node its (neighbour, step + penalty, k)
//    in k order: bakeFlowDescent) and a value array.
struct CellStepTable {
    std::vector<uint32_t> first;                  // nodes + 1 offsets into steps
    std::vector<std::array<uint32_t, 2>> steps;   // (to, cost)
    uint32_t nodes() const { return first.empty() ? 0u : uint32_t(first.size() - 1); }
};

// steps(node, relax) calls relax(to, cost) in the caller's order (the same callback cellAStar takes).
template <class Steps>
CellStepTable bakeCellSteps(size_t nodes, Steps&& steps) {
    CellStepTable t;
    t.first.assign(nodes + 1, 0);
    for (size_t v = 0; v < nodes; ++v) {
        t.first[v] = uint32_t(t.steps.size());
        steps(int(v), [&](int to, uint32_t cost) { t.steps.push_back({uint32_t(to), cost}); });
    }
    t.first[nodes] = uint32_t(t.steps.size());
    return t;
}
// cellMaskDijkstra's graph: local cells of a cwid x rows move mask, 10 / 14.
inline CellStepTable bakeCellMask(const std::vector<uint8_t>& mask, int cwid, int rows) {
    return bakeCellSteps(size_t(cwid * rows), [&](int li, auto&& relax) {
        const uint8_t m = mask[size_t(li)];
        for (int n = 0; n < 8; ++n)
            if (m & (1 << n)) relax(li + kCellDy[n] * cwid + kCellDx[n], n >= 4 ? 14u : 10u);
    });
}
// cellClusterCosts's graph of cluster c (local indices).
template <class Neighbor, class CanMove>
CellStepTable bakeClusterSteps(const CellClusterTopo& T, int W, int c, Neighbor&& neighbor, CanMove&& canMove) {
    const auto& C = T.clusters[size_t(c)];
    auto local = [&](int cell) { return (cell / W - C.gy0) * C.cw + (cell % W - C.gx0); };
    return bakeCellSteps(size_t(C.cw * C.ch), [&](int li, auto&& relax) {
        const int cell = (C.gy0 + li / C.cw) * W + C.gx0 + li % C.cw;
        for (int k = 0; k < 8; ++k) {
            const int n = neighbor(cell, k);
            if (n < 0 || T.clusterOfCell[size_t(n)] != c || !canMove(cell, k)) continue;
            relax(local(n), k >= 4 ? 14u : 10u);
        }
    });
}
// cellFlowLocal's reverse graph of cluster c (c < 0: the whole grid), local indices.
template <class M>
CellStepTable bakeFlowSteps(const M& m, int c, int clear) {
    const int w = m.width();
    int x0, y0, cw, ch;
    m.clusterRect(c, x0, y0, cw, ch);
    auto inR = [&](int cell) { const int x = cell % w - x0, y = cell / w - y0; return cell >= 0 && x >= 0 && y >= 0 && x < cw && y < ch; };
    return bakeCellSteps(size_t(cw) * size_t(ch), [&](int lu, auto&& relax) {
        const int u = (lu / cw + y0) * w + (lu % cw + x0);
        const uint32_t pen = clear > 0 ? m.penalty(u, clear) : 0u;
        for (int k = 0; k < 8; ++k) {
            const int v = m.neighbor(u, k);
            if (v < 0 || !inR(v)) continue;
            bool diag = false;
            if (!m.stepInto(v, u, diag)) continue;
            relax((v / w - y0) * cw + (v % w - x0), (diag ? 14u : 10u) + pen);
        }
    });
}
// The reverse entrance graph of a hierarchical flow field (ids: per-cluster base + entrance index, as f.base).
template <class M>
CellStepTable bakeFlowEntrances(M& m, std::vector<int32_t>& base) {
    const CellFlowGraphView gv = m.graph();
    const auto& nodes = *gv.nodes;
    const int nc = m.clusterCount();
    base.assign(size_t(nc) + 1, 0);
    for (int c = 0; c < nc; ++c) base[size_t(c) + 1] = base[size_t(c)] + int32_t(nodes[size_t(c)].size());
    return bakeCellSteps(size_t(base.back()), [&](int id, auto&& relax) {
        const int cc = int(std::upper_bound(base.begin(), base.end(), id) - base.begin()) - 1;
        const size_t li = size_t(id - base[size_t(cc)]), kk = nodes[size_t(cc)].size();
        const auto& dist = (*gv.dist)[size_t(cc)];
        for (size_t j = 0; j < kk; ++j) {
            if (j == li) continue;
            const uint32_t cost = dist[j * kk + li];
            if (cost != CellFlowField::kInf) relax(base[size_t(cc)] + int32_t(j), cost);
        }
        const int cell = nodes[size_t(cc)][li];
        for (int32_t across : (*gv.partners)[size_t(cc)][li]) {
            const int oc = m.clusterOf(across);
            if (oc < 0) continue;
            const auto& on = nodes[size_t(oc)];
            auto it = std::lower_bound(on.begin(), on.end(), across);
            if (it == on.end() || *it != across) continue;
            relax(base[size_t(oc)] + int32_t(it - on.begin()), m.crossCost(cell, across));
        }
    });
}
// The goal-area seeds of cellFlowComputeD: (entrance id, D) in push order.
template <class M>
std::vector<std::array<uint32_t, 2>> flowEntranceSeeds(M& m, const std::vector<int32_t>& seeds, const std::vector<int32_t>& base) {
    const CellFlowGraphView gv = m.graph();
    std::vector<int> goalClusters;
    for (int32_t s : seeds) goalClusters.push_back(m.clusterOf(s));
    std::sort(goalClusters.begin(), goalClusters.end());
    goalClusters.erase(std::unique(goalClusters.begin(), goalClusters.end()), goalClusters.end());
    std::vector<std::array<uint32_t, 2>> out;
    std::vector<uint32_t> val;
    for (int c : goalClusters) {
        if (c < 0) continue;
        std::vector<std::pair<int32_t, uint32_t>> sd;
        for (int32_t s : seeds) if (m.clusterOf(s) == c) sd.push_back({s, 0u});
        cellFlowLocal(m, c, sd, 0, val);
        const auto& nodes = (*gv.nodes)[size_t(c)];
        for (size_t i = 0; i < nodes.size(); ++i)
            out.push_back({uint32_t(base[size_t(c)] + int32_t(i)), val[size_t(cellFlowLocalIndex(m, c, nodes[i]))]});
    }
    return out;
}
// cellFlowDescent's candidates per cell of a W x H grid: (neighbour, step + penalty, k), k order.
template <class M>
CellStepTable bakeFlowDescent(const M& m, size_t cells, int clear, std::vector<uint32_t>& kOfStep) {
    kOfStep.clear();
    return bakeCellSteps(cells, [&](int cell, auto&& relax) {
        for (int k = 0; k < 8; ++k) {
            const int n = m.neighbor(cell, k);
            if (n < 0 || !m.stepTo(cell, k)) continue;
            relax(n, (k >= 4 ? 14u : 10u) + (clear > 0 ? m.penalty(n, clear) : 0u));
            kOfStep.push_back(uint32_t(k));
        }
    });
}

// Abstract route graphs: node ids as in cellHpaRoute / cellClusterHpaRoute (entrances by cluster, start, goal last).
struct CellRouteGraph {
    CellStepTable table;
    std::vector<uint32_t> heur;      // per node
    std::vector<int32_t> cellOf;     // per node
    uint32_t start = 0, goal = 0;
};
// fromS / toT: costs from the start cell to its cluster's entrances and from the goal cluster's entrances to the goal
// (intra-cluster Dijkstra, e.g. Search queries over bakeCellMask).
inline CellRouteGraph bakeCellHpaRoute(const CellHpaGraph& G, int w, int sx, int sy, int gx, int gy, const std::vector<uint32_t>& fromS,
                                       const std::vector<uint32_t>& toT) {
    const int k = CellHpaGraph::kC, nc = G.cw * G.ch;
    const int cs = (sy / k) * G.cw + sx / k, cg = (gy / k) * G.cw + gx / k;
    std::vector<int32_t> base(size_t(nc) + 1, 0);
    for (int c = 0; c < nc; ++c) base[size_t(c) + 1] = base[size_t(c)] + int32_t(G.nodes[size_t(c)].size());
    const int32_t N = base[size_t(nc)], S = N, T = N + 1;
    auto clusterOf = [&](int cell) { return ((cell / w) / k) * G.cw + (cell % w) / k; };
    CellRouteGraph r;
    r.start = uint32_t(S); r.goal = uint32_t(T);
    r.cellOf.resize(size_t(N) + 2);
    for (int c = 0; c < nc; ++c)
        for (size_t i = 0; i < G.nodes[size_t(c)].size(); ++i) r.cellOf[size_t(base[size_t(c)]) + i] = G.nodes[size_t(c)][i];
    r.cellOf[size_t(S)] = sy * w + sx; r.cellOf[size_t(T)] = gy * w + gx;
    for (int32_t cell : r.cellOf) r.heur.push_back(cell_hpa_detail::octile(cell % w, cell / w, gx, gy));
    auto idOf = [&](int cell) {
        const int c = clusterOf(cell);
        auto& nd = G.nodes[size_t(c)];
        auto it = std::lower_bound(nd.begin(), nd.end(), cell);
        return it != nd.end() && *it == cell ? base[size_t(c)] + int32_t(it - nd.begin()) : -1;
    };
    r.table = bakeCellSteps(size_t(N) + 2, [&](int id, auto&& relax) {
        auto add = [&](int32_t to, uint32_t cost) { if (cost != UINT32_MAX) relax(to, cost); };
        if (id == T) return;
        if (id == S) { for (size_t i = 0; i < fromS.size(); ++i) add(base[size_t(cs)] + int32_t(i), fromS[i]); return; }
        const int cell = r.cellOf[size_t(id)], c = clusterOf(cell);
        const size_t li = size_t(id - base[size_t(c)]), kk = G.nodes[size_t(c)].size();
        for (size_t j = 0; j < kk; ++j) if (j != li) add(base[size_t(c)] + int32_t(j), G.dist[size_t(c)][li * kk + j]);
        for (int32_t across : G.partners[size_t(c)][li]) {
            const int32_t o = idOf(across);
            if (o >= 0) add(o, (across % w != cell % w && across / w != cell / w) ? 14u : 10u);
        }
        if (c == cg) add(T, toT[li]);
    });
    return r;
}
// Cube-sphere / stitched variant (cellClusterHpaRoute): heurCell(cell) -> uint32_t, entrance crossings cost 10.
template <class Heur>
CellRouteGraph bakeClusterHpaRoute(const CellClusterHpaGraph& G, const CellClusterTopo& T, int sc, int gc, Heur&& heurCell,
                                   const std::vector<uint32_t>& fromS, const std::vector<uint32_t>& toT) {
    const int cs = T.clusterOfCell[size_t(sc)], cg = T.clusterOfCell[size_t(gc)];
    const int body = T.clusters[size_t(cs)].body;
    const int c0 = T.bodyFirst[size_t(body)], c1 = T.bodyFirst[size_t(body) + 1];
    std::vector<int32_t> base(size_t(c1 - c0) + 1, 0);
    for (int c = c0; c < c1; ++c) base[size_t(c - c0) + 1] = base[size_t(c - c0)] + int32_t(G.nodes[size_t(c)].size());
    const int32_t NN = base.back(), S = NN, Tg = NN + 1;
    CellRouteGraph r;
    r.start = uint32_t(S); r.goal = uint32_t(Tg);
    r.cellOf.resize(size_t(NN) + 2);
    for (int c = c0; c < c1; ++c)
        for (size_t i = 0; i < G.nodes[size_t(c)].size(); ++i) r.cellOf[size_t(base[size_t(c - c0)]) + i] = G.nodes[size_t(c)][i];
    r.cellOf[size_t(S)] = sc; r.cellOf[size_t(Tg)] = gc;
    for (int32_t cell : r.cellOf) r.heur.push_back(uint32_t(heurCell(cell)));
    auto idOf = [&](int cell) {
        const int c = T.clusterOfCell[size_t(cell)];
        if (c < c0 || c >= c1) return -1;
        auto& nd = G.nodes[size_t(c)];
        auto it = std::lower_bound(nd.begin(), nd.end(), cell);
        return it != nd.end() && *it == cell ? base[size_t(c - c0)] + int32_t(it - nd.begin()) : -1;
    };
    r.table = bakeCellSteps(size_t(NN) + 2, [&](int id, auto&& relax) {
        auto add = [&](int32_t to, uint32_t cost) { if (cost != UINT32_MAX) relax(to, cost); };
        if (id == Tg) return;
        if (id == S) { for (size_t i = 0; i < fromS.size(); ++i) add(base[size_t(cs - c0)] + int32_t(i), fromS[i]); return; }
        const int c = c0 + int(std::upper_bound(base.begin(), base.end(), id) - base.begin()) - 1;
        const size_t li = size_t(id - base[size_t(c - c0)]), kk = G.nodes[size_t(c)].size();
        for (size_t j = 0; j < kk; ++j) if (j != li) add(base[size_t(c - c0)] + int32_t(j), G.dist[size_t(c)][li * kk + j]);
        for (int32_t across : G.partners[size_t(c)][li]) {
            const int32_t o = idOf(across);
            if (o >= 0) add(o, 10u);
        }
        if (c == cg) add(Tg, toT[li]);
    });
    return r;
}

// ---- GPU side ------------------------------------------------------------------------------------------------
inline constexpr uint32_t kGpuCellNone = 0xffffffffu;
enum class GpuCellHeuristic : uint32_t { None = 0, Octile = 1, Table = 2 };

// One Search query. Graph words are found through `first` (offset of the table's first[] in the data buffer; its
// values are absolute word offsets of (to, cost) pairs). seedCount 0: one seed `start` at cost 0.
struct GpuCellQuery {
    uint32_t first = 0, nodes = 0, start = 0, goal = kGpuCellNone;
    uint32_t maxSettled = 0xffffffffu, seedCount = 0, heuristic = 0, heurArg = 0;   // Octile: grid width; Table: data offset
    uint32_t seeds = 0;   // data offset of (node, cost) pairs when seedCount > 0
};
struct alignas(16) GpuCellParams {
    std::array<uint32_t, 4> info{};   // queries / nodes, scratch stride, heap capacity, path capacity
    std::array<uint32_t, 4> extra{};  // Descent: values offset in the value buffer, 0, 0, 0
};

// Packs step tables and other words into one data buffer.
struct GpuCellData {
    std::vector<uint32_t> words;
    uint32_t add(const CellStepTable& t) {
        const uint32_t at = uint32_t(words.size()), steps = at + uint32_t(t.first.size());
        for (uint32_t f : t.first) words.push_back(steps + 2 * f);
        for (const auto& s : t.steps) { words.push_back(s[0]); words.push_back(s[1]); }
        return at;
    }
    uint32_t add(const std::vector<uint32_t>& w) { const uint32_t at = uint32_t(words.size()); words.insert(words.end(), w.begin(), w.end()); return at; }
    uint32_t add(const std::vector<std::array<uint32_t, 2>>& w) {
        const uint32_t at = uint32_t(words.size());
        for (const auto& x : w) { words.push_back(x[0]); words.push_back(x[1]); }
        return at;
    }
};
inline std::vector<std::array<uint32_t, 4>> gpuCellQueryWords(const std::vector<GpuCellQuery>& qs) {
    std::vector<std::array<uint32_t, 4>> w;
    for (const auto& q : qs) {
        w.push_back({q.first, q.nodes, q.start, q.goal});
        w.push_back({q.maxSettled, q.seedCount, q.heuristic, q.heurArg});
        w.push_back({q.seeds, 0, 0, 0});
    }
    return w;
}

namespace gpu_cell_detail {
inline constexpr char kGlslArgs[] = "#define DB\n#define DA\n#define HB\n#define HA\n";
inline constexpr char kMetalArgs[] = "#define DB device const uint* data,\n#define DA data,\n#define HB device uvec4* heap,\n#define HA heap,\n";
inline constexpr char kFns[] = R"S(
#define INF 0xffffffffu
bool hLess(uvec4 a,uvec4 b){return a.x!=b.x?a.x<b.x:(a.y!=b.y?a.y<b.y:a.z<b.z);}
uint cHeur(DB uint mode,uint arg,uint goal,uint v){
    if(mode==1u){
        uint ax=v%arg,ay=v/arg,bx=goal%arg,by=goal/arg;
        uint dx=ax>bx?ax-bx:bx-ax,dy=ay>by?ay-by:by-ay;
        return 10u*(dx+dy)-6u*min(dx,dy);
    }
    if(mode==2u)return data[arg+v];
    return 0u;
}
bool hPush(HB uint base,uint cap,INOUT(uint) n,uvec4 e){
    if(n>=cap)return false;
    uint k=n;n=n+1u;
    while(k>0u){uint pa=(k-1u)/2u;if(!hLess(e,heap[base+pa]))break;heap[base+k]=heap[base+pa];k=pa;}
    heap[base+k]=e;
    return true;
}
uvec4 hPop(HB uint base,INOUT(uint) n){
    uvec4 top=heap[base];
    n=n-1u;
    uvec4 last=heap[base+n];
    uint k=0u;
    for(;;){
        uint c=2u*k+1u;
        if(c>=n)break;
        if(c+1u<n&&hLess(heap[base+c+1u],heap[base+c]))c=c+1u;
        if(!hLess(heap[base+c],last))break;
        heap[base+k]=heap[base+c];k=c;
    }
    if(n>0u)heap[base+k]=last;
    return top;
}
)S";
// queries: 3 uvec4 per query (GpuCellQuery). scratch: g then parent per query. results: uvec4. path: uint.
inline constexpr char kSearchBody[] = R"S(
    if(i>=p.info.x)return;
    uvec4 q0=queries[3u*i],q1=queries[3u*i+1u],q2=queries[3u*i+2u];
    uint F=q0.x,N=q0.y,start=q0.z,goal=q0.w,maxS=q1.x,mode=q1.z,arg=q1.w;
    uint G=i*p.info.y,P=G+N,hb=i*p.info.z,cap=p.info.z,hn=0u,status=0u,settled=0u;
    for(uint c=0u;c<N;++c){scratch[G+c]=INF;scratch[P+c]=INF;}
    uint best=start,bestH=0u;
    if(q1.y==0u){
        uint hs=cHeur(DA mode,arg,goal,start);
        scratch[G+start]=0u;
        hPush(HA hb,cap,hn,uvec4(hs,hs,start,0u));
        bestH=hs;
    }else{
        for(uint s=0u;s<q1.y;++s){
            uint v=data[q2.x+2u*s],d=data[q2.x+2u*s+1u];
            if(v>=N||d>=scratch[G+v])continue;
            scratch[G+v]=d;scratch[P+v]=INF;
            uint h=cHeur(DA mode,arg,goal,v);
            if(!hPush(HA hb,cap,hn,uvec4(d+h,h,v,0u)))status|=2u;
        }
    }
    bool found=false;
    while(hn>0u&&settled<maxS){
        uvec4 e=hPop(HA hb,hn);
        uint u=e.z;
        if(e.x!=scratch[G+u]+e.y)continue;
        settled=settled+1u;
        if(u==goal){best=u;found=true;break;}
        if(e.y<bestH){bestH=e.y;best=u;}
        uint gu=scratch[G+u];
        for(uint w=data[F+u];w<data[F+u+1u];w+=2u){
            uint v=data[w],c=data[w+1u];
            uint ng=gu+c;
            if(ng<gu||ng==INF)ng=INF-1u;
            if(ng>=scratch[G+v])continue;
            scratch[G+v]=ng;scratch[P+v]=u;
            uint h=cHeur(DA mode,arg,goal,v);
            if(!hPush(HA hb,cap,hn,uvec4(ng+h,h,v,0u)))status|=2u;
        }
    }
    uint len=0u;
    if(goal!=INF&&q1.y==0u){
        for(uint c=best;c!=INF;c=scratch[P+c])len=len+1u;
        if(len>p.info.w)status|=4u;
        else{uint k=len;for(uint c=best;c!=INF;c=scratch[P+c]){k=k-1u;path[i*p.info.w+k]=c;}}
    }
    results[i]=uvec4(found?1u:0u,settled,len,status);
)S";
// Descent: values[extra.x + node]; out[node] = k or INF.
inline constexpr char kDescentBody[] = R"S(
    if(i>=p.info.x)return;
    uint VB=p.extra.x,v=values[VB+i],best=0xffffffffu,bestLo=0xffffffffu,bestHi=0xffffffffu;
    for(uint w=data[i];w<data[i+1u];w+=2u){
        uint n=data[w],c=data[w+1u],vn=values[VB+n];
        if(vn>=v)continue;
        uint lo=vn+c,hi=lo<vn?1u:0u;
        if(hi<bestHi||(hi==bestHi&&lo<bestLo)){bestHi=hi;bestLo=lo;best=(w-data[0])/2u;}
    }
    outv[i]=best;
)S";
inline std::vector<GpuKernelSet::Source> sources() {
    const std::string params = "uvec4 info; uvec4 extra;";
    auto search = [&](bool metal) {
        const std::string fn = std::string(metal ? kMetalArgs : kGlslArgs) + "// @functions\n" + kFns;
        return gpuKernelSource(metal, {{"uint", "data"}, {"uvec4", "queries"}, {"uint", "scratch", false}, {"uvec4", "heap", false}, {"uvec4", "results", false}, {"uint", "path", false}},
                               params, fn, kSearchBody);
    };
    auto descent = [&](bool metal) {
        return gpuKernelSource(metal, {{"uint", "data"}, {"uint", "values"}, {"uint", "outv", false}}, params, "", kDescentBody);
    };
    return {GpuKernelSet::Source{search(true), search(false), 6}, GpuKernelSet::Source{descent(true), descent(false), 3}};
}
} // namespace gpu_cell_detail

class GpuCellSearch {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Search, Descent };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 6); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, gpu_cell_detail::sources(), "NAV GPU cell search"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // p.info: queries, scratch stride (>= 2 x the largest query's nodes), heap capacity, path capacity.
    bool encodeSearch(gfx::Device& d, gfx::BufferHandle data, gfx::BufferHandle queries, gfx::BufferHandle scratch, gfx::BufferHandle heap,
                      gfx::BufferHandle results, gfx::BufferHandle path, const GpuCellParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({data, queries, scratch, heap, results, path})) return false;
        return set_.encode(d, Search, {data, queries, scratch, heap, results, path}, &p, sizeof p, p.info[0]);
    }
    // descent: a bakeFlowDescent table packed at data offset 0. p.info[0]: nodes; p.extra[0]: values offset.
    bool encodeDescent(gfx::Device& d, gfx::BufferHandle descent, gfx::BufferHandle values, gfx::BufferHandle out, const GpuCellParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({descent, values, out})) return false;
        return set_.encode(d, Descent, {descent, values, out}, &p, sizeof p, p.info[0]);
    }
};

} // namespace aiverse::nav
