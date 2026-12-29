# Shared memory and personality for project AI

Implementation 51055d4f94.

Based on 0cdb38316d. Extracted the archive layout and paired update from
waypoint_module, retaining the existing ai.episodic_memory and ai.personality
registrations. BehaviorLivingWorldEcs.h and Community.h use the same event
ID for both decisions. Route acceptance and confirmed gathering outcomes
supply their own topic, importance and impulse. The memory and temperament
owners still decide whether to admit the update.

Both source modules passed fledge check. The focused interpreter test passed
duplicate rejection, a second receipt, and paired registry restore. Repeat
the full waypoint and gathering checks against C++ after the quiet window.
