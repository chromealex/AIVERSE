# Museum iPhone build and graphics controls

Base 1fca26d15. The renderbench walk uses the existing iOS Metal runtime, physical character, VirtualStick, ImGui layer and renderer quality setters. Build the prepared museum scene with the iOS instructions in demos/museum/README.md.

Mac walk_controls passed. The iPhone 15 Pro simulator reached the walk and accepted all three tiers through XCTest taps. Testing found a benchmark-camera transition and an untextured sign on the Low tier. Physical XCTest runs subsequently passed on iPhone 15 Pro with all three tiers. The runtime retained the selected tier across launches. The mobile profile excludes unused desktop figure assets and keeps the original sign textures on Low.
