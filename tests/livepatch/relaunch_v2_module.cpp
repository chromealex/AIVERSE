// LivePatch Stage 36: the "rebuilt" build of tests/livepatch/relaunch.cpp links the second generated version of the
// pulse module statically, next to the first one, under another factory name.
#define createPulseModule createPulseModuleV2
#include "generated/v2/PulseModule.cpp"
