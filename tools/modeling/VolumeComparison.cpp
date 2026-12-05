#include "VolumeComparison.h"
#include <bit>
#include <chrono>
#include <iomanip>
#include <locale>
#include <sstream>

namespace aiverse::modeling::imaging {
namespace {
bool validDate(const std::string& s) {
    if (s.size()!=10 || s[4]!='-' || s[7]!='-') return false;
    for (size_t i=0;i<s.size();++i) if (i!=4 && i!=7 && (s[i]<'0'||s[i]>'9')) return false;
    using namespace std::chrono;
    const int y=std::stoi(s.substr(0,4));
    return y>0 && year_month_day{year{y},month{unsigned(std::stoi(s.substr(5,2)))},
                               day{unsigned(std::stoi(s.substr(8,2)))}}.ok();
}
}
Comparison compareExams(const Exam& first,const Exam& second,double low,double high,double tolerance) {
    require(validDate(first.date)&&validDate(second.date)&&first.date<=second.date,"Expected ordered YYYY-MM-DD dates");
    require(std::isfinite(low)&&std::isfinite(high)&&low<=high&&std::isfinite(tolerance)&&tolerance>=0,
            "Invalid comparison range");
    require(first.image.field && second.image.field,"Missing examination");
    const auto& f=*first.image.field;
    f.validate();
    require(first.image.channel<f.layout.channels && first.image.frame<f.layout.frames,"Invalid baseline selection");
    const auto s=f.layout.size;
    require(s.count()<=(64u<<20),"Comparison exceeds voxel limit. Select a coarser LOD");
    auto grid=voxelToMm(f.layout);
    auto transform=first.image.registration*grid;
    (void)checkedInverse(transform);
    const auto& p=f.layout.axes;
    auto axis=[&](Vec3 v) {
        auto d=v-p.origin;
        return float3{float(d.x.toDouble()),float(d.y.toDouble()),float(d.z.toDouble())};
    };
    const double mm3=std::abs(dot(axis(p.x),cross(axis(p.y),axis(p.z))));
    Comparison result;
    for (auto field:{&result.delta,&result.coverage}) {
        field->layout.size=s;
        field->layout.axes=p;
    }
    result.delta.layout.scalar=volume::Scalar::F32;
    result.delta.bytes.reserve(size_t(s.count()*4));
    result.coverage.bytes.reserve(size_t(s.count()));
    uint64_t before=0,after=0;
    const auto& g=*second.image.field;
    const auto other=second.image.registration*voxelToMm(g.layout);
    const bool same=s==g.layout.size && std::equal(transform.m,transform.m+16,other.m);
    withSampler(second.image,[&](const SampleFunction& sample){
        for (uint32_t z=0;z<s.z;++z) for (uint32_t y=0;y<s.y;++y) for (uint32_t x=0;x<s.x;++x) {
            const auto mm=transform.transformPoint({float(x),float(y),float(z)});
            const auto next=same?std::optional<double>(g.sample(x,y,z,second.image.channel,second.image.frame)):sample(mm);
            result.coverage.bytes.push_back(next.has_value());
            double delta=0;
            if (next) {
                ++result.compared;
                const auto base=f.sample(x,y,z,first.image.channel,first.image.frame);
                before+=base>=low && base<=high;
                after+=*next>=low && *next<=high;
                delta=*next-base;
                require(std::isfinite(float(delta)),"Difference cannot be represented as float32");
                if (std::abs(delta)>tolerance) ++result.changed;
                if (std::abs(delta)>result.peakAbsolute) {
                    result.peakAbsolute=std::abs(delta);
                    result.peakMm=mm;
                }
            }
            auto bits=std::bit_cast<uint32_t>(float(delta));
            for (int b=0;b<4;++b) result.delta.bytes.push_back(uint8_t(bits>>(8*b)));
        }
    });
    require(result.compared>0,"Examinations do not overlap");
    result.baselineMm3=before*mm3;
    result.followupMm3=after*mm3;
    std::ostringstream csv;
    csv.imbue(std::locale::classic());
    csv<<std::setprecision(17)<<"date,low,high,common_voxels,selected_voxels,volume_mm3,change_mm3\n";
    csv<<first.date<<','<<low<<','<<high<<','<<result.compared<<','<<before<<','<<result.baselineMm3<<",0\n";
    csv<<second.date<<','<<low<<','<<high<<','<<result.compared<<','<<after<<','<<result.followupMm3
       <<','<<result.followupMm3-result.baselineMm3<<'\n';
    result.csv=csv.str();
    return result;
}
} // namespace aiverse::modeling::imaging
