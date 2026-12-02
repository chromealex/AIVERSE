# Block B13 / C1

05d6c0f77668fba5ee54f8a65799a89dd5f2f018 adds shared constant PBR material lookup ABI, Metal/Vulkan compute shaders and checked dispatch. Validates certified nearest-hit flag, index, generation, revision and finite material ranges. Host must supply actual geometry hit identity; SDF distance does not establish material identity. UV/texture evaluation, geometry attribution and native GI/reflection integration pending. No builds/tests or main merge.
