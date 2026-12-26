#include "apps/studio-native/StudioMaterialValidation.h"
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
  NEMI_TEST_CHECK(studioSubsurfaceKey("subsurface.thinTransmission"));
  NEMI_TEST_CHECK(studioSubsurfaceKey("subsurface.preset"));
  NEMI_TEST_CHECK(!studioSubsurfaceKey("subsurface.thicknessMap"));
  NEMI_TEST_CHECK(!studioSubsurfaceKey("sssStrength"));
  NEMI_TEST_CHECK(parseStudioRgb("1,0.5,2.5",4).has_value());
  NEMI_TEST_CHECK(!parseStudioRgb("1,0.5,5",4).has_value());
  NEMI_TEST_CHECK(!parseStudioRgb("1,0.5",4).has_value());
  std::cout<<"Studio material validation PASS\n";
}
