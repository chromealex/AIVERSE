# Fledge, apps: stage 82, drafts of graphs

- `apps/editor/fledge/graph_drafts.fdg`: edits of graphs of materials, textures and animations, the properties of a node that may be set, the order
  of nodes of an animation, and the parts with which a new node, unit or contact begins.
- `apps/editor/fledge/graph_links.fdg`: which part of a graph takes what from which other, and the files and inner graphs that it names.
- `GraphDraftEdits.h`, `GraphPropertySchema.h`, `GraphAssetDependencies.h` and `AnimationDocument.cpp` of `apps/editor/core` only hand over; the look at
  the files of a project stays there. Links of AI plans stay in `GraphOps.h`, as `lib::readAiPlanning` reads those.

Compared outside of the tree with the C++ from before: 30,000 random graphs (a part of them damaged) with edits, properties, links, references and
operations of animations, 174,852 answers. 33 differ, all for damaged graphs: renaming the empty name no longer turns an item that is not a node
into one, and a number such as 1e999 as an index gives another message.

Time for a graph of 100 nodes, before and now: one edit 16 and 78 us, links 41 to 174 and 38 to 112, references 9 to 243 and 47 to 224, the order of
an animation 94 and 112. Handing the graph over takes about 40 us each way; the operation around an edit writes the graph three times and runs its
compiler. A list of edits goes over in one call.

Not run: the full build with this stage, Windows, macOS, the web.
