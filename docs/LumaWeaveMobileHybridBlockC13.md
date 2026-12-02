# Block C13

68a7b2391da19d47756d1515003b46fe23f6dcf8 adds explicit mip sampling of a single bound 2D array per batch using GLSL sampler2DArray and Metal texture2d_array. Query validity.y selects layer; declared layer count checked in shader. Host certifies actual texture dimension, layer count, generation, resident mip interval and sampler parity. VT, material evaluation and native integration pending. No builds/tests or main merge.
