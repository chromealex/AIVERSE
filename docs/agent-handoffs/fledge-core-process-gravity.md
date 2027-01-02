# GameCore gravity loads

Implementation 69140654cf.

Branch codex/nemi-dec29-port. Base bbb38c269d. Progress 31.3% switched,
55.8% written. Compared PhysisGravity.h, MorphGravityBinding.h,
MorphPhysisGravity.h, WorldProcessesExtendedAuthoring.h and the native
suite installation. game/process_gravity.fdg samples the live PHYSIS pool.
game/process_morph_gravity.fdg projects into GameCore Transform yaw and
the local surface frame. process_morph.register shares the ordinary four
schemas. process_module selects exactly one constraints step.

Interpreter filter "process gravity" passed 2/2 fixed and 2/2 float.
Tested fallback acceleration, a changed baseline, override creation and
destruction, zero relative impulse, absolute Y -9, 30-byte binding chunk
and a resumed match. This covers map Transform owners. The optional
WorldTransform quaternion path for external physics hosts is still open.
Next exercise Surface hosts and compare native saves after the quiet period.
