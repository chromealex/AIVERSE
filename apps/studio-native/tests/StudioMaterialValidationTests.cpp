#include "apps/studio-native/StudioMaterialValidation.h"
#include "apps/editor/fledge/EditorOps.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
#include <limits>
using namespace nemi::studio;
int main(){
  NEMI_TEST_CHECK(validStudioMaterialPreset("matte"));
  NEMI_TEST_CHECK(validStudioMaterialPreset("metal"));
  NEMI_TEST_CHECK(validStudioMaterialPreset("glass"));
  NEMI_TEST_CHECK(!validStudioMaterialPreset("../../../shader"));
  NEMI_TEST_CHECK(!validStudioMaterialPreset("custom"));
  NEMI_TEST_CHECK(validStudioMaterialName("steel_1"));
  NEMI_TEST_CHECK(!validStudioMaterialName("../bad")); NEMI_TEST_CHECK(!validStudioMaterialName(""));
  NEMI_TEST_CHECK(validStudioMaterialNumber("metallic",0));
  NEMI_TEST_CHECK(validStudioMaterialNumber("roughness",1));
  NEMI_TEST_CHECK(validStudioMaterialNumber("shadowDiffusion",0));
  NEMI_TEST_CHECK(validStudioMaterialNumber("shadowDiffusion",.025));
  NEMI_TEST_CHECK(validStudioMaterialNumber("shadowDiffusion",1));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("shadowDiffusion",-1));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("shadowDiffusion",1.001));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("shadowDiffusion",std::numeric_limits<double>::quiet_NaN()));
  NEMI_TEST_CHECK(validStudioMaterialNumber("thinTransmission",.35));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("thinTransmission",1.1));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("thinTransmission",std::numeric_limits<double>::quiet_NaN()));
  NEMI_TEST_CHECK(validStudioMaterialNumber("sssStrength",.6));
  NEMI_TEST_CHECK(validStudioMaterialNumber("sssThickness",.06));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("sssThickness",-1));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("sssScale",2));
  NEMI_TEST_CHECK(validStudioMaterialText("sssColor","1, 0.4, 0.2"));
  NEMI_TEST_CHECK(!validStudioMaterialText("sssColor","1, 0.4, 2"));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("metallic",1.001));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("metallic",std::numeric_limits<double>::infinity()));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("texture",.5));
  NEMI_TEST_CHECK(validStudioMaterialNumber("normalScale",12));
  NEMI_TEST_CHECK(!validStudioMaterialNumber("emissiveStrength",101));
  NEMI_TEST_CHECK(validStudioMaterialBoolean("doubleSided")); NEMI_TEST_CHECK(!validStudioMaterialBoolean("delete"));
  NEMI_TEST_CHECK(validStudioMaterialText("alpha","blend"));
  NEMI_TEST_CHECK(validStudioMaterialText("alpha","additive"));
  NEMI_TEST_CHECK(validStudioMaterialText("alpha","additive-unweighted"));
  NEMI_TEST_CHECK(validStudioMaterialText("alpha","alpha"));
  NEMI_TEST_CHECK(!validStudioMaterialText("alpha","transparent"));
  NEMI_TEST_CHECK(validStudioMaterialText("team","tint"));
  NEMI_TEST_CHECK(!validStudioMaterialText("base","../x"));
  // Universal subsurface block: flat "subsurface.<field>" keys, never a texture path.
  const auto accepts=[](const char* patch){
    Json sent=Json::object();sent.set("patch",Json::parse(patch));
    try{return fledge::editorStep("studio_forms","material",sent)["result"]["fields"].isObject();}catch(const std::runtime_error&){return false;}
  };
  NEMI_TEST_CHECK(accepts(R"({"subsurface.thinTransmission":0.5})"));
  NEMI_TEST_CHECK(accepts(R"({"subsurface.preset":"skin"})"));
  NEMI_TEST_CHECK(!accepts(R"({"subsurface.thicknessMap":"x"})"));
  NEMI_TEST_CHECK(accepts(R"({"subsurface.color":"1,0.5,2.5"})"));
  NEMI_TEST_CHECK(!accepts(R"({"subsurface.color":"1,0.5,5"})"));
  NEMI_TEST_CHECK(accepts(R"({"subsurface.mfp":"1,0.5,5"})"));
  NEMI_TEST_CHECK(!accepts(R"({"subsurface.color":"1,0.5"})"));
  std::cout<<"Studio material validation PASS\n";
}
