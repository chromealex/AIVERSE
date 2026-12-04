# VIVID · Hair motion

Install the matching VividActors folder and preserve .meta files. Existing asset names are unchanged. Open Iris waves and Yuna long in Character Creator. Select the walk clip and the torso camera. Verify that the scalp stays fixed and that tips move at the shoulders. Pause and switch clips. Compare the same actors under neutral lighting and rotate the light for highlight inspection. Reload the saved look and check the same source GUID.

The private preview pose drives eight six-point curves via HumanGroomRuntime::stepAttached. Two shoulder capsules use the current clavicle and upper arm nodes. Initial paths pass in front of or behind the shoulders to avoid unstable projection near the capsule axis. Short styles, legacy packs and busts skip the simulation. Free-standing glTF viewers do not run this Studio adapter.

Inspect narrow wisps at high magnification and check abrupt turns with non-default clothes. A capsule approximates the shoulder and cannot guarantee clearance against arbitrary garments. Record the animation, camera and pack hash when reporting clipping.
