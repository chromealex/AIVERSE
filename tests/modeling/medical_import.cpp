#include "tools/modeling/MedicalImport.h"
#include "tests/AlwaysCheck.h"
#include <array>
#include <bit>
#include <iostream>
#include <stdexcept>

using namespace aiverse;
using namespace aiverse::modeling::imaging;
namespace {
using S=std::string;
using B=std::string_view;
void rejects(auto f) {
    try {f();} catch(const std::exception& e) {
        AIVERSE_TEST_CHECK(B(e.what()).find("SyntheticName")==B::npos);
        return;
    }
    throw std::runtime_error("Invalid scan accepted");
}
S word(uint32_t v) {return {char(v),char(v>>8)};}
S dword(uint32_t v) {return word(v)+word(v>>16);}
S slice(int z,int series,bool explicitVR=true,bool burned=false) {
    S result(128,'\0');
    result+="DICM";
    auto add=[&](uint32_t tag,B vr,S value) {
        if (value.size()&1) value+=vr=="UI"?'\0':' ';
        result+=word(tag>>16)+word(tag);
        if (!explicitVR && tag>>16!=2) result+=dword(uint32_t(value.size()));
        else {
            result+=vr;
            result+=vr=="OW"?word(0)+dword(uint32_t(value.size())):word(uint32_t(value.size()));
        }
        result+=value;
    };
    add(0x00020010,"UI",explicitVR?"1.2.840.10008.1.2.1":"1.2.840.10008.1.2");
    add(0x00080018,"UI","1.2."+std::to_string(series)+"."+std::to_string(z));
    add(0x00100010,"PN","SyntheticName");
    add(0x00180088,"DS","2");
    add(0x0020000d,"UI","1.2.3");
    add(0x0020000e,"UI","1.2.3."+std::to_string(series));
    add(0x00200032,"DS","3\\4\\"+std::to_string(z));
    add(0x00200037,"DS","0\\1\\0\\-1\\0\\0");
    add(0x00280002,"US",word(1));
    add(0x00280004,"CS","MONOCHROME2");
    add(0x00280010,"US",word(2));
    add(0x00280011,"US",word(3));
    add(0x00280030,"DS","1.5\\0.5");
    add(0x00280100,"US",word(16));
    add(0x00280101,"US",word(12));
    add(0x00280102,"US",word(11));
    add(0x00280103,"US",word(1));
    add(0x00280301,"CS",burned?"YES":"NO");
    add(0x00281052,"DS","-10");
    add(0x00281053,"DS","2");
    add(0x7fe00010,"OW",word(z)+word(0xafff)+word(2)+word(3)+word(4)+word(5));
    return result;
}
S nifti(bool big,bool useSform) {
    S f(352,'\0');
    auto set=[&](size_t offset,S data) {
        if (big) std::reverse(data.begin(),data.end());
        f.replace(offset,data.size(),data);
    };
    auto real=[&](size_t offset,float v){set(offset,dword(std::bit_cast<uint32_t>(v)));};
    set(0,dword(348));set(40,word(4));set(42,word(2));set(44,word(1));set(46,word(1));set(48,word(2));
    set(70,word(4));set(72,word(16));real(76,-1);real(80,.5f);real(84,1.5f);real(88,2);
    real(108,352);real(112,2);real(116,-10);f[123]=2;
    f.replace(148,13,"SyntheticName");f.replace(344,3,"n+1");
    if (useSform) {
        set(254,word(1));real(280,.5f);real(300,1.5f);real(320,-2);real(292,-3);real(308,-4);
    } else {
        set(252,word(1));real(268,-3);real(272,-4);
    }
    for (int i=0;i<4;++i) set(f.size(),word(i+1));
    return f;
}
}
int main() {
    S a=slice(0,1),b=slice(2,1),c=slice(4,1),d=slice(0,2,false);
    auto groups=importDicom(std::array<B,4>{c,d,a,b});
    AIVERSE_TEST_CHECK(groups.size()==2 && groups[1].layout.size.z==1);
    auto& field=groups.front();
    AIVERSE_TEST_CHECK(field.sample(0,0,0)==-10 && field.sample(0,0,2)==-2);
    AIVERSE_TEST_CHECK(field.sample(1,0,0)==-12 && field.bytes.size()==36);
    auto mm=field.layout.coordinates().toWorld({2_fx,1_fx,1_fx});
    AIVERSE_TEST_CHECK(mm && mm->x==Fixed::fromRatio(3,2) && mm->y==5_fx && mm->z==2_fx);
    rejects([&]{importDicom(std::array<B,2>{a,a});});
    rejects([&]{importDicom(std::array<B,2>{a,c});});
    rejects([&]{importDicom(std::array<B,1>{slice(0,1,true,true)});});
    rejects([&]{importDicom(std::array<B,1>{B(a).substr(0,a.size()-2)});});
    for (bool big:{false,true}) for (bool affine:{false,true}) {
        S source=nifti(big,affine);
        auto n=importNifti(source);
        AIVERSE_TEST_CHECK(n.bytes.size()==8 && n.layout.frames==2 && n.sample(1,0,0,0,1)==-2);
        auto p=n.layout.coordinates().toWorld({1_fx,1_fx,1_fx});
        AIVERSE_TEST_CHECK(p && p->x==Fixed::fromRatio(5,2) && p->y==Fixed::fromRatio(5,2) && p->z==-2_fx);
        source.pop_back(); rejects([&]{importNifti(source);});
    }
    S invalid=nifti(false,true);
    invalid[254]=0;
    rejects([&]{importNifti(invalid);});
    std::cout<<"DICOM grouping, signed samples, rejected stacks and NIfTI geometry passed\n";
}
