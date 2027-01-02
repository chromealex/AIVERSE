# Bunker Wars bot profile selection and curves

Implementation 5e389ec0f5.

Branch `codex/nemi-dec29-port`, starting revision `1fb7dcbe72`.
Last tracker 31.3% switched and 56.0% written.

Compared the defaults in `games/bunker-wars/native/bw-ai/BwAI.h` and
the builtin, act, profile, profiles, attackTimeout, rankFactor and
BwCurve::eval paths in `BwAIData.cpp`. The loader accepts the same
44 profile keys in native order. Rules and map overrides use their
document order, copying the named base or a same-name prior value.
Nested actions, slots, point lists, curves and defeat conditions have
independent storage. A failed override leaves its previous value intact.
An unknown name without a base starts with the native struct defaults.

Point keys use the shared decimal prefix parser. The first matching
index wins. Stable timestamp ordering retains equal-time keys in input
order. Interpolation divides the offset before multiplying by the rise.
For the interval (0,0) to (3,3), evaluating time 1 therefore yields
65535 Q16 steps in fixed and 65536 in float. The public functions
`attack_timeout`, `rank_factor` and `min_group` operate on a Profile.

The pinned interpreter passed 5/5 fixed and 5/5 float, including the shared Json::fx and Json::integer failure contract in
`engine/data/Json.cpp`. No native binary or full module suite ran.
Next compare the profile selected by each seat after both rules and
map overrides, then exercise the ranking logic against recorded commands.
