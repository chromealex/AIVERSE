# Gather host prompt vocabulary

Base `7797673086`, implementation `72a7ab0d8a`. Last shared reading was 31.3% switched and 58.4% written.

The new `engine/fledge/community_catalog.fdg` supplies all 14 approved descriptions for both hosts. It has no imports. The native and standalone callers keep their existing strategy and dialogue catalog IDs from the request producers. The standalone host returns the optional string directly. The `nemi_fdg_community_description` export in `engine/fledge/exports/apps.fdg` represents an absent selection as an empty string. `apps/headless/CommunityLlmHost.cpp` turns that into an empty optional and copies every accepted string before releasing thread memory. The export unit acquires no game dependency.

A C++20 probe compiled the original describe function with the catalog constants from CommunityLlmStrategy.h and CommunityStory.h. For each catalog and selector it iterated IDs 0 through 7 and combined the accepted strings in order, separated by a single LF with no trailing LF. The FNV-1a 64-bit results below serve as the independent oracle in `tests/fledge/modules/community_catalog_test.fdg`.

| Catalog | Facts | Options |
| --- | --- | --- |
| Strategy | 5, 08b8fe6a0dfa1d69 | 2, 3e7427197fe67d26 |
| Dialogue | 4, 9777733ab82e009e | 3, 10a5bfacb5a11456 |

A separate source comparison matched every original label and its order. Pinned Fledge 7e23e18aa9 checked exports/apps.fdg. A staged interpreter run of community_catalog and community_host passed 3/3 in fixed and 3/3 in float. It includes unknown catalogs, selectors outside the approved ranges and the maximum unsigned 32-bit ID.

Integration must regenerate nemi_fdg for the updated apps export, then build the native nemi_community_llm_host with NEMI_FLEDGE_COMMUNITY_HOST=OFF and run the community host acceptance test. This stage did not generate shared libraries, build the revised native host or contact an external service.
