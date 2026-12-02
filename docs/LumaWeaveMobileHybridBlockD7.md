# Block D7

b3be5068416fceba6ed9c7f43d87e0c0eaec66db adds Metal/Vulkan AO replacement and contact visibility fusion with existing shadow factors, confidence and independent strengths. Inputs must be certified unoccluded indirect diffuse and per-light direct contributions. Min fusion is heuristic, not joint visibility. Host preserves original lighting if decomposition unavailable. Native lighting integration pending. No builds/tests or main merge.
