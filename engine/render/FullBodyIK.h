#pragma once
#include "AnimationGraph.h"
namespace nemi::render {
// A body that reaches several places at once: engine/fledge/reach_body.fdg. Presentation only.
struct BodyParts;
class FullBodyIK {
public:
    struct Result { int iterations=0; float error=0; bool converged=false; AnimationContactReport contacts; };
    static std::shared_ptr<const FullBodyIK> compile(const Model&,const Json&,const AnimationParameters&);
    explicit FullBodyIK(std::shared_ptr<const BodyParts> parts);
    Result solve(const Model&,const AnimationParameters&,Pose&,float weight=1, AnimationContactState* state=nullptr) const;
    const AnimationContacts* contacts() const { return contacts_.get(); }
private:
    std::shared_ptr<const BodyParts> parts_;
    std::shared_ptr<const AnimationContacts> contacts_;
};
}
