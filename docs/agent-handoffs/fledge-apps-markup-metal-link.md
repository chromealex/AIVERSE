# Offscreen MARKUP with the shared Fledge Metal device
Apps, claude/project-thread-85kgdi.
Implementation fc339f60a0.


The Mac full build failed at 98% on seven duplicate symbols in the
MARKUP Metal fixture and PlatformCommon or PlatformApple. Compared
tests/markup/markup_causes_metal.mm and the existing offscreen Metal
targets. Take the nemi_metal objects and link engine, Fledge and text
dependencies directly. The first link without the platform then needed
an entry point. Only this test maps its nemiMain to main. The non-Metal
test continues to use the normal runtime.

Rebuilt nemi_markup_causes_metal and ran CTest markup_causes (9.15 s)
and markup_causes_metal (4.23 s), both passed, including the offscreen
texture assertion. No symbol suppression or change to runtime entry
points. Next finish the other programs. Progress 31.3% switched, 58.3%
written.
