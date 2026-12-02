# Stage 4.11F.3B

0b717f558ead4489c37ee6220e2b4368eab66139 adds bounded CPU reference spatial surfel material/lighting cache, 80-byte GPU-compatible records, grid/geometry/lighting revision checks, finite data validation, oriented nearest support selection and confidence. Direct irradiance and emissive are supplied by caller, not computed. Linear scan is reference only; GPU spatial index, GPU query pass, actual geometry/material/light producer and shadow evaluation remain pending. No builds/tests or main merge.
