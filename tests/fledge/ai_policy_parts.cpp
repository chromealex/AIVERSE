// Reference bytes for modules/ai_policy_parts_test.fdg. Link to the engine
// used by the native director example, with libraries/include on the path.
#include <nemilib/BehaviorAdaptiveEcs.h>
#include <nemilib/BehaviorSocialEcs.h>
#include "tests/TestCheck.h"
#include <cstdio>

int main() {
    using namespace nemi;
    using namespace nemi::lib;
    World w;
    PersistentEcsRegistry parts;
    parts.registerComponent<AiFrozenPolicyComponent>(w, "ai.learned.model");
    parts.registerComponent<AiLearnedInputComponent>(w, "ai.learned.input");
    parts.registerComponent<AiLearnedIntentComponent>(w, "ai.learned.intent");
    parts.registerComponent<AiSocialQueryComponent>(w, "ai.social.query");
    parts.registerComponent<AiSocialIntentComponent>(w, "ai.social.intent");
    parts.seal();
    const auto model = w.create(), actor = w.create();
    AiFrozenPolicyComponent policy;
    policy.policy.actions = {{2, {-1000000, 1, 2, 3, 4, 5, 6, 1000000}},
                             {UINT32_MAX, {-1, -2, -3, -4, 5, 6, 7, 8}}};
    w.add<AiFrozenPolicyComponent>(model, policy);
    w.add<AiLearnedInputComponent>(actor, AiLearnedInputComponent{
        model, {-1000, -1, 0, 1, 2, 3, 4, 1000}, UINT32_MAX, 0x80000001u, true});
    w.add<AiLearnedIntentComponent>(actor, AiLearnedIntentComponent{42, UINT32_MAX, true});
    w.add<AiSocialQueryComponent>(actor, AiSocialQueryComponent{UINT32_MAX, 4096});
    w.add<AiSocialIntentComponent>(actor, AiSocialIntentComponent{42, UINT64_MAX, true});
    w.add<AiSocialIntentComponent>(model, AiSocialIntentComponent{43, 0, false});

    std::string bytes;
    Archive out(&bytes);
    NEMI_TEST_CHECK(parts.serialize(out, w));
    w.remove<AiFrozenPolicyComponent>(model);
    Archive in(bytes);
    NEMI_TEST_CHECK(parts.serialize(in, w) && in.remaining() == 0);
    Hasher h;
    parts.hash(w, h);
    std::printf("%016llx\n", static_cast<unsigned long long>(h.value()));
    for (unsigned char c : bytes) std::printf("%02x", unsigned(c));
    std::puts("");
}
