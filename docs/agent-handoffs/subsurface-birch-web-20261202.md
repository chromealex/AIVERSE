# Birch leaf transmission in the browser

Stage adc63fc7e packages the native TerraWeave birch lamina, physical chart and thickness input with the production Subsurface GLSL direct-light and scatter functions. The package is reproducible with the project renderbench Python environment and a C++20 compiler:

    python demos/subsurface-leaf/web/build.py /path/to/web-demos/subsurface-leaf

Chrome WebGL2 on Mac rendered the sample on first and repeat visit (240 ms and 56 ms respectively in this run). A fixed 153° backlight gave mean display RGB byte values of [46.09,58.87,18.22] with transmission disabled and [163.73,214.61,48.56] with transmission enabled, over 55,614 pixels changing by more than five code values. Turning the light to 20° yielded [117.88,147.58,43.80] over that same mask. The images are display-referred RGB. See docs/evidence/subsurface-20261129/birch-web-transmission.webp for opaque, transmitted and front-lit frames, in that order. The sample exercises thin-sheet lighting of a single chart. Native grass and geometry captures remain in the MACRO field devlog. The site publisher consumes the six checksummed files after the main integration.
