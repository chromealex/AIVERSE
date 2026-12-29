# fledge-clients, stage 25: the card of commands and the marks over the picture

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `client_card.fdg`: which pages the card has, where each button lies, the styles of cells and card.
- `client_marks.fdg`: styles of the frame of a choice, counters, buttons, flags, strokes, rings, lines, the text about sending, hints.
- Both through `ClientMarks.h`, called by `GameClient::layoutCommandCard` and `buildOverlays` in `apps/client/ClientUi.cpp`.

Results (Linux container, x64): `fledge_client_marks` compares 5000 rounds of random pages, cells and styles with what the C++ made: the same to the
letter, but a turn may be 0.01 degrees off (30 of 400 000 random lines), because `atan2` of 32 bits is rounded otherwise by the C library. Frames of a
match were not compared: `nemi_game` was not built.

Still C++ in these functions: what is asked of the simulation, the camera and the documents.
