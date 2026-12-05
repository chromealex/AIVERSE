#include "tools/modeling/VolumeRenderer.h"
#include "tests/AlwaysCheck.h"
#include <array>
#include <cmath>
#include <iostream>

using namespace aiverse;
using namespace aiverse::modeling;
using namespace aiverse::modeling::imaging;

int main() {
    volume::Field field;
    field.layout.size={9,9,9};
    field.bytes.resize(729);
    field.bytes[4+9*(4+9*4)]=255;
    Layer layer;
    layer.field=&field;
    std::array layers{layer};
    View view;
    view.side=9; view.steps=9;
    view.cursorMm={4,4,4}; view.direction={0,0,1};
    constexpr unsigned middle=(4*9+4)*4;
    for (auto mode:{Mode::Axial,Mode::Coronal,Mode::Sagittal,Mode::Composite,Mode::Maximum,Mode::Iso}) {
        view.mode=mode;
        auto image=project(view,layers);
        AIVERSE_TEST_CHECK(image.rgba.size()==9*9*4 && image.rgba[middle+3]==255);
        AIVERSE_TEST_CHECK(image.rgba[3]==0);
        AIVERSE_TEST_CHECK(length(image.point(image.cursorPixel.x,image.cursorPixel.y)-view.cursorMm)<1e-5f);
    }
    view.mode=Mode::Maximum;
    field.bytes[4+9*(4+9*4)]=0;
    field.bytes[4+9*(4+9*7)]=255;
    AIVERSE_TEST_CHECK(project(view,layers).rgba[middle]==255);
    Mesh mesh;
    mesh.vertices.resize(3);
    mesh.vertices[0].pos={0,0,.002f};
    mesh.vertices[1].pos={.008f,0,.002f};
    mesh.vertices[2].pos={.004f,.008f,.002f};
    mesh.indices={0,1,2};
    const std::array surfaces{Surface{&mesh,{1,0,0}}};
    auto clipped=project(view,layers,surfaces);
    AIVERSE_TEST_CHECK(clipped.rgba[middle]==255 && clipped.rgba[middle+1]==0);
    field.layout.axes={{10_fx,20_fx,30_fx},{10_fx,21_fx,30_fx},{8_fx,20_fx,30_fx},{10_fx,20_fx,33_fx}};
    const auto landmark=voxelToMm(field.layout).transformPoint({4,4,7});
    AIVERSE_TEST_CHECK(length(landmark-float3{2,24,51})<1e-5f);
    AIVERSE_TEST_CHECK(sampleAt(layer,landmark)==255);
    AIVERSE_TEST_CHECK(std::abs(*sampleAt(layer,landmark+float3{0,.5f,0})-127.5)<1e-4);
    view.cursorMm=landmark;
    view.direction=normalize({.4f,.6f,.8f});
    view.side=61; view.steps=100;
    for (auto mode:{Mode::Axial,Mode::Coronal,Mode::Sagittal,Mode::Composite}) {
        view.mode=mode;
        const auto image=project(view,layers);
        auto mm=image.point(image.cursorPixel.x,image.cursorPixel.y);
        AIVERSE_TEST_CHECK(length(mm-landmark)<1e-4f && *sampleAt(layer,mm)>254.99);
    }
    Layer overlay=layer;
    overlay.registration=mat4::translate({1,0,0});
    overlay.transfer={{0,{0,0,0,0}},{255,{0,1,0,1}}};
    AIVERSE_TEST_CHECK(sampleAt(overlay,landmark+float3{1,0,0})==255);
    layer.opacity=0;
    view.mode=Mode::Axial;
    const std::array blend{layer,overlay};
    const auto rendered=project(view,blend);
    bool green=false;
    for (size_t i=0;i<rendered.rgba.size();i+=4)
        green|=rendered.rgba[i]==0 && rendered.rgba[i+1]>100 && rendered.rgba[i+3]>100;
    AIVERSE_TEST_CHECK(green);
    bool rejected=false;
    try { (void)checkedInverse(mat4::scale({1,0,1})); } catch(const std::exception&) { rejected=true; }
    AIVERSE_TEST_CHECK(rejected);
    std::cout<<"Volume projection, linked physical cursor, mesh depth, interpolation and overlays passed\n";
}
