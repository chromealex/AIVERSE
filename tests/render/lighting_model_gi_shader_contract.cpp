#include "ModelVariants.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/GiTextureBudget.h"
#include "tests/AlwaysCheck.h"
#include <string>
#include <type_traits>
using namespace nemi::render;
static_assert(std::is_same_v<decltype(&Renderer3D::bindDynamicGiForCustom),
                             bool (Renderer3D::*)()>);
static_assert(std::is_same_v<decltype(&Renderer3D::bindDynamicGiForCustomAt),
                             bool (Renderer3D::*)(int)>);
int main() {
    ModelVariant v;v.normalMap=true;v.boxesSlot=13;
    const auto without=nemi::test::chosen(v);
    v.boxes=true;
    const auto with=nemi::test::chosen(v);
    NEMI_TEST_CHECK(nemi::test::has(with.fragment,"uniform U6 {")&&nemi::test::has(with.fragment,"sampler2D tex13;"));
    NEMI_TEST_CHECK(nemi::test::has(with.metal,"[[buffer(7)]]")&&nemi::test::has(with.metal,"[[texture(13)]]"));
    // A material that did not ask for it pays nothing.
    NEMI_TEST_CHECK(!nemi::test::has(without.fragment,"uniform U6 {")&&!nemi::test::has(without.fragment,"sampler2D tex13;"));
    NEMI_TEST_CHECK(!nemi::test::has(without.metal,"[[buffer(7)]]")&&!nemi::test::has(without.metal,"[[texture(13)]]"));
    NEMI_TEST_CHECK(giFragmentTextureBudgetAllows(16,false,false,false));
    NEMI_TEST_CHECK(!giFragmentTextureBudgetAllows(13,false,false,false));
}
