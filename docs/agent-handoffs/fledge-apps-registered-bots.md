# Per-seat project policies in standalone matches

Implementation 017490c2d7.

Base 8c0fb8252f. Tracker 31.3% switched and 56.0% written.

Compared engine/game/AIControllers.h, AIControllers.cpp and
ComputerPlayerHost.cpp. Match setup and controller code land together.
The compiled project provides factories. Each registered controller
starts from its seat RNG state and owns its update clock. Its state
belongs to the ComputerPlayerState component. Sidecar v4 carries the
kind and typed payload. A read creates a candidate with seed zero,
checks kind and remaining bytes and only then installs the seat.
The writer and rollback each copy the controller so private state is
independent. Moments keep the copies by restored pool order. No new
words cross the C++ ABI. Local bot state stays outside the match hash.

Pinned interpreter passed in fixed and float. Four registered_bots
tests covered a mutating writer, wrong controller and slot, truncation,
trailing data, release and row swap, repeated shared restore, disk
sidecar continuation and all three CLI restore paths. Existing sidecar
tests passed 2/2 per mode including the original native byte fixture.
Filtered headless_restore and headless_cow passed 1/1 each per mode.
The fixture is a deterministic controller. Bunker Wars decisions and
the real project-specific serializer are separate work. Native code
generation and binary integration remain to be tested.
