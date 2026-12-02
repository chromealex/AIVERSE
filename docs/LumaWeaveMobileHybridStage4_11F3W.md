# Stage 4.11F.3W

f20d3fdefdb2b760e3460c7eeacec55e5e5128eb adds MSL/GLSL indexed candidate kernel and checked dispatch using local/global lists, fixed-width tiles, zero padding and dense fallback for invalid coordinates. GLSL cell declaration inserted before lookup helper. Caller must cover maximum local+global list length and full light count for invalid-coordinate fallback; no automatic overflow detection or scheduler integration yet. Float boundary conservatism and resource ownership remain pending. No builds/tests or main merge.
