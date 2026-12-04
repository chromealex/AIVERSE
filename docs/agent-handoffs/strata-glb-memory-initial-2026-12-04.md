# Original GLB import memory · 2026-12-04

Base 428222fe905f91bdda5fb357c38680848bc506e7 after bringing in fa999ee7c. Its tree is identical to 114958342. Target engine/render/ModelGltf.cpp and tests/tests.cpp. Profile the loading peak, avoid redundant binary and texture copies with the original Loarre GLB and independent sampler semantics. Preserve authored data, archive identity, animation and renderer ownership. Next check focused import tests and the complete device flight.
