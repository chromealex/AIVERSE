# Selection range project rules

Implementation 1d88daca9d.

Base 41c8f488f6. Measured 31.3% switched and 55.7% written.
Compared SelectionRules.cpp, GameplayActions.cpp and the immutable
fields of NativeSystem.h. The two commands snapshot the requesting
player's eligible trees in entity order and invoke the same unit type
change used by GameCore. No new selection solver or local world.

The first check correctly rejected an assignment to a temporary unit
value in the test. The fixed and float filtered tests then passed with
the real range map. Covered defaults, unknown types, other player,
enable, disable, save and restore and an off-map tree. Next compare
the three scheduled commands with the gameplay digest in the Lua
port baseline. No native build was performed during the build hold.
