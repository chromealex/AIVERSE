#include <nemilib/animation/HumanoidProfile.h>
#include "../AlwaysCheck.h"
using namespace nemi;
using namespace nemi::render;
using namespace nemi::lib::animation;
int main() {
    Model model;model.nodes.resize(3);model.order={0,1,2};
    model.nodes[0].name="Armature";model.nodes[0].children={1};
    model.nodes[1].name="mixamorig:Hips";model.nodes[1].parent=0;model.nodes[1].children={2};
    model.nodes[2].name="mixamorig:Head";model.nodes[2].parent=1;
    auto suggested=suggestHumanoidRoles(model);
    NEMI_TEST_CHECK(suggested.count(HumanoidBone::Hips));
    NEMI_TEST_CHECK(suggested.count(HumanoidBone::Head));
    auto doc=humanoidProfileJson("hero.fbx",suggested);
    auto roles=readHumanoidProfile(Json::parse(doc.dump()));
    NEMI_TEST_CHECK(roles.at(HumanoidBone::Head)==suggested.at(HumanoidBone::Head));
    auto avatar=HumanoidAvatar::compile(model,roles);
    NEMI_TEST_CHECK(avatar.node(HumanoidBone::Hips)==1);
    return 0;
}
