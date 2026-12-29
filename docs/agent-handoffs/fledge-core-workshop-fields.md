# Workshop map binding validation

Implementation f9f7dc0b43.

Base 42d997d0e0. Last progress was 31.3% switched and 55.6% written.
Compared the 37 fields of TimeFields.h, PhysicsFields.h and RulesFields.h
in engine/mechanics with MechanicDocument.h and readBindings in the
native ProjectMechanics.h. The decoder visits all 11 schemas in native
order. It checks placed entity liveness, preserves unrelated components,
rejects repeated or unknown fields and never truncates a fractional slot.

Both focused workshop_fields tests passed with the pinned interpreter in
fixed and float. The shipped map produced 15 bindings. The tests cover
every default, both limits, both first out-of-range values and a stale
placed entity. This is a source comparison. No native build during the
machine pause. Next attach the three installers and command cursors.
