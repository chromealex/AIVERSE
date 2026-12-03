# VIVID Actors · Studio

Install VividActors under project content, independent of the legacy VividHeads
pack. Both are optional. Reopen the project and choose full body in the existing
portrait card. See docs/vivid-creator.md for assembly and navigation.

The glTF hierarchy has one root and 20 joints. Neck and torso share identical
bind points and normalized weights at the cut. The four expression deltas are
independent of the seven named identity targets. The live material profile uses
the eye atlas, skin texture, hair cards and a mapped fabric normal. Appearance
presets remain version 2 and require the same source GUID. The source mesh
defaults to the first family identity outside the authoring workflow.

Run tests/vivid/head_library.py against both ZIPs. The rigged variant checks
the seam under every target, root parenting, joint indices, weights and morph
lengths. Run exerciseHeads(node,true) from apps/studio-web/tests/vividHeads.tsx
on a native Studio dev host with a disposable local project. It writes ActorQA
look documents and PNGs. Inspect references for pose, head size, hair edges,
foot framing, neck separation and hand placement. Generated walking uses the
existing MotionWeave clip generator at zero root speed. It is a Studio preview.

No changes to the Medical SDK package or default engine content. No deployment.
Additional art work includes strand grooms, garment simulation, more body types,
detailed hands, more expression channels and character-specific eyelid shapes.
