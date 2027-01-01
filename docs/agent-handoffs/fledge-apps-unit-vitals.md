# Unit vitals and ground rules

Implementation b136fe73c7.

Compared UnitVitals.h, Fixed.h and Helpers.h. The old script setter
required a transform while overlooking an invalid unit type. The native
owner checks a unit and a valid type. Resolve and materialize its pool row
once and use the same max-HP and energy bounds as before.

The new unit_vitals test failed at the missing transform before the
fix. Both tests now pass under the interpreter in fixed and float.
They cover generations, invalid types, zero and positive energy caps,
HP, ground geometry, target masks and fractional ticks. No native build.
Next check the compiled rules against the standard replay fixtures.
