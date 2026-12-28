#pragma once
#include "engine/fledge/Delaunay.h"
#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace nemi::spatial {

// Exact geometric predicates on double coordinates (every float converts to
// double exactly): the returned sign is the exact sign of the determinant on
// every platform (Fledge package geometry/exact). Inputs must be finite and below
// ~1e60 in magnitude.
//
// orient3d(a,b,c,d) = det[b-a; c-a; d-a]: positive when d lies on the side
// of triangle (a,b,c) its normal (b-a)x(c-a) points to.
// insphere(a,b,c,d,e) = det of rows [p-e, |p-e|^2] for p = a,b,c,d: for a
// tetrahedron with orient3d(a,b,c,d) > 0 it is negative when e lies strictly
// inside the circumsphere, positive when strictly outside, zero on it.
// The ...Exact forms skip the floating-point filter (reference for tests).
namespace exact_predicates {

using P3=std::array<double,3>;
inline fledge::ExactPoint at(const P3& p){return {p[0],p[1],p[2]};}

inline int orient3d(const P3& a,const P3& b,const P3& c,const P3& d){return fledge::exactSide(at(a),at(b),at(c),at(d));}
inline int orient3dExact(const P3& a,const P3& b,const P3& c,const P3& d){return fledge::exactSide(at(a),at(b),at(c),at(d),true);}
inline int insphere(const P3& a,const P3& b,const P3& c,const P3& d,const P3& e){
    return fledge::exactSphere(at(a),at(b),at(c),at(d),at(e));
}
inline int insphereExact(const P3& a,const P3& b,const P3& c,const P3& d,const P3& e){
    return fledge::exactSphere(at(a),at(b),at(c),at(d),at(e),true);
}
// Exact sign of (b-a) x (c-a) restricted to the coordinate plane (i, j).
inline int orient2dExact(const P3& a,const P3& b,const P3& c,int i,int j){
    const auto flat=[&](const P3& p){return fledge::ExactPoint{p[std::size_t(i)],p[std::size_t(j)],0};};
    return fledge::exactTurn(flat(a),flat(b),flat(c));
}

} // namespace exact_predicates

// 3D Delaunay tetrahedralization (Fledge package geometry/delaunay: Bowyer-Watson with
// an infinite vertex / ghost cells for the convex hull) for light probes, volumetric
// interpolation and meshing.
//
// Robustness: all orientation and insphere decisions use the exact
// predicates above. Cospherical ties (lattices of probes are full of them)
// are broken by symbolic perturbation of the lifted coordinate |p|^2: the
// point that is lexicographically smaller by (x, y, z) gets the larger
// infinitesimal lift, so the result is the unique regular triangulation of
// the perturbed points. The tetrahedra are therefore a function of the point
// set alone (not of input order or insertion order), there are no flat
// tetrahedra, and no input point lies strictly inside any circumsphere.
// Duplicates: points with identical coordinates are merged into the lowest
// index (representative()); only representatives are vertices.
// Failure: fewer than four distinct points (TooFewPoints), all points
// collinear or coplanar (Degenerate), non-finite coordinates (NonFinite).
// Output: finite tetrahedra only, each rotated by an even permutation so its
// vertices ascend except possibly the last two (orient3d > 0 is kept), and
// sorted lexicographically. n[i] is the tetrahedron across the face opposite
// v[i], or kNone on the convex hull.
class DelaunayTetrahedralization {
public:
    static constexpr uint32_t kNone=0xffffffffu;
    enum class Status {NotBuilt,Ok,TooFewPoints,Degenerate,NonFinite,TooManyPoints};
    struct Tetrahedron {
        std::array<uint32_t,4> v{};
        std::array<uint32_t,4> n{};
    };
    struct HullFace {uint32_t tet=kNone;uint32_t slot=0;};
    // Point location result. inside: p lies in the closed tetrahedron `tet`
    // and weights are its barycentric coordinates (sum 1, >= 0). Otherwise p
    // is outside the hull: vertices[0..2] / weights[0..2] describe the
    // closest point on the nearest hull face (vertices[3] = kNone, weight 0)
    // and distance is the distance to it. valid is false only without a
    // built triangulation.
    struct Location {
        bool valid=false;
        bool inside=false;
        uint32_t tet=kNone;
        std::array<uint32_t,4> vertices{kNone,kNone,kNone,kNone};
        std::array<float,4> weights{};
        float distance=0;
        uint32_t steps=0;
    };

    Status build(std::span<const std::array<float,3>> points){
        clear();
        if(points.size()>=std::size_t(0x3fffffff)){status_=Status::TooManyPoints;return status_;}
        pts_.reserve(points.size());
        for(const auto& p:points){
            if(!std::isfinite(p[0])||!std::isfinite(p[1])||!std::isfinite(p[2])){clear();return status_=Status::NonFinite;}
            pts_.push_back({p[0],p[1],p[2]});
        }
        fledge::SpaceMesh mesh=fledge::triangulateSpace(flat());
        rep_=std::move(mesh.first);
        uniqueCount_=mesh.places;
        if(mesh.failure!=mesh.None)return status_=mesh.failure==mesh.TooFewPlaces?Status::TooFewPoints:Status::Degenerate;
        tets_.resize(mesh.cells.size());
        for(std::size_t i=0;i<tets_.size();++i){
            tets_[i]=std::bit_cast<Tetrahedron>(mesh.cells[i]);
            for(uint32_t s=0;s<4;++s)if(tets_[i].n[s]==kNone)hull_.push_back({uint32_t(i),s});
        }
        return status_=Status::Ok;
    }

    void clear(){pts_.clear();rep_.clear();tets_.clear();hull_.clear();status_=Status::NotBuilt;uniqueCount_=0;}
    Status status()const{return status_;}
    const std::vector<Tetrahedron>& tetrahedra()const{return tets_;}
    const std::vector<HullFace>& hullFaces()const{return hull_;}
    std::size_t pointCount()const{return pts_.size();}
    std::size_t vertexCount()const{return uniqueCount_;}
    uint32_t representative(uint32_t id)const{return id<rep_.size()?rep_[id]:kNone;}
    const std::array<double,3>& point(uint32_t id)const{return pts_[id];}

    // Face opposite v[slot], ordered so orient3d(face, q) > 0 for q outside the tetrahedron.
    static std::array<uint32_t,3> outwardFace(const Tetrahedron& t,uint32_t slot){
        std::array<uint32_t,3> f{};int k=0;
        for(uint32_t i=0;i<4;++i)if(i!=slot)f[std::size_t(k++)]=t.v[i];
        if((3-slot)%2==0)std::swap(f[1],f[2]);
        return f;
    }

    // Visibility walk from hintTet (exact orientation tests, faces in slot
    // order), with a linear-scan fallback after tetrahedra().size()+16 steps.
    Location locate(const std::array<float,3>& point,uint32_t hintTet=0)const{
        Location out;
        if(tets_.empty())return out;
        out.valid=true;
        const fledge::SpaceSpot spot=fledge::findInSpace(flat(),view<fledge::SpaceCell>(tets_),view<fledge::SpaceSide>(hull_),
            {point[0],point[1],point[2]},hintTet<tets_.size()?hintTet:0);
        out.inside=spot.inside!=0;out.tet=spot.cell;out.distance=spot.distance;out.steps=uint32_t(spot.steps);
        for(std::size_t i=0;i<4;++i){out.vertices[i]=spot.v[i];out.weights[i]=spot.weights[i];}
        return out;
    }

private:
    template<class To,class From> static std::span<const To> view(const std::vector<From>& list){
        static_assert(sizeof(To)==sizeof(From));
        return {reinterpret_cast<const To*>(list.data()),list.size()};
    }
    std::span<const fledge::ExactPoint> flat()const{return view<fledge::ExactPoint>(pts_);}

    std::vector<std::array<double,3>> pts_;
    std::vector<uint32_t> rep_;
    std::vector<Tetrahedron> tets_;
    std::vector<HullFace> hull_;
    Status status_=Status::NotBuilt;
    std::size_t uniqueCount_=0;
};

} // namespace nemi::spatial
