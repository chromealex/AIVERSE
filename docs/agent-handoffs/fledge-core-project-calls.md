# Named project callback arguments and game.after

Base 0794cdb93d. Registration 9fcc1dfabf, implementation 0604925e7a,
tests 51789eb151. Last coordinated progress.py reading was 31.4% switched
and 59.1% written.

game/project_calls.argument converts rule_scripts.Call to one Lua argument.
Conditions omit trigger. Actions include even the empty trigger. Effects
carry owner, optional live handles, scale, ordered living targets and optional
source_type. JSON payload preserves scalars, arrays and nil while existing
typed handlers retain their table field. Timers use the argument itself,
including nil. game/project_calls.after checks seconds, Lua string or integer
names and strict serialization before enqueueing via rule_scripts.after.
The shared queue follows Script.h unsigned tick and sequence ordering.
Timer delivery decodes its stored argument once.

## Original and checks

Linked tests/fledge/compare/old_sums/project_calls.cpp in place of the
nemi_livepatch_object_tests main, using the existing x86_64 C++ game and Lua
libraries. ScriptEngine.cpp pushCtx, callCondition, callAction, lAfter,
queueEffect and tick produced the following fixed trace.

    action 3
    effect 3
    first 4 7
    second 4 nil
    third 4 boolean

In tests/fledge/modules/project_calls_test.fdg the equivalent match checks
the actual false value for the last argument. The first fixture registered
handlers after the match chose its systems and no callbacks ran. Registration
now precedes setup. A second fixture initially used rounded num.ratio and
fired the last timer on tick 5 in fixed. Calling fx.new as in Script.cpp
uses division, producing tick 4 in fixed and tick 5 in float. Fledge check
passed and interpreter results were 4/4 fixed, 4/4 float. Only fixed was
compared with a native binary.

Median of five batches of 1,000 checked conditions was 2.511 ms for
ScriptEngine calling Lua and 0.214 ms for Fledge run calling scripts.holds
with a typed gate that constructs and checks the VM record. These timings
cover different execution environments. The Fledge measurement excludes
interpreting the user function body and cannot establish a full-match gain.

Next wire both functions into project hook dispatch, test named functions
loaded from project files and save/restore across scheduled calls. No public
Lua admission, CLI selection or C++ removal changed in this stage.
