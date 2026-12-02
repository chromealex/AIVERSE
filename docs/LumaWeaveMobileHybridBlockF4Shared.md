# Block F4 shared traversal

6f8e3ba22638a5535afc3be2077e50c49a2a5eb1 extracts existing RtrHit/rtrTrace GLSL and MSL fragments; 816dce15e4c0f33138d41e126e0f26331804b2ba and 18656b4c5fd3281d08cc3020a38df8b8440357e0 reuse them in reflection shaders. Existing traversal behavior intended unchanged. Fragments still depend on caller material tables, UV helpers, bounds and front-face helpers. Generic batch shader and bindless adapter pending. No builds/tests or main merge.
