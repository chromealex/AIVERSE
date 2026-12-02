# Block B4

94e3f6850b3380141e29a723d9b6865dadec96c5 adds checked RHI creation and dispatch for directional probe update and sampling on Metal/Vulkan. Work admission bounds six lobes per update/candidate, validates declared buffer sizes and distinct handles. Host initializes storage, supplies valid ranges and actual synchronization. Cascade layout, scheduling, GPU ownership and native GI integration pending. No builds/tests or main merge.
