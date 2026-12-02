# Stage 2E.33

6d8496c5aba01b335a35baef46faede488206ff6 integrates HybridHost ownership into existing LumaHost, with opt-in enable, begin/configure/end frame and shutdown after existing GPU idle waits. Existing default behavior unchanged. Application call sites still must invoke the new methods and supply camera matrices, exact lighting lobes, external output and neutral texture, completed/submitted fences and telemetry. External memory not accounted yet. No compilation or tests; Metal/Vulkan acceptance pending. No main merge.
