# Universal AI — Director & Alliance Laboratory

Opt-in native project for the real GameCore encounter and diplomacy command owners.
The director reads the participant's actual health and active challenge pressure.
Rest requests go through the existing encounter pacing gate; accepted challenge
requests go through a separate bounded owner event stage, which revalidates the
gate, seat, hostility, live target, authored spawn cell and overlap. At most one
challenge is active and at most three can be spawned. Actual spawn and attack
are performed by GameCore, not by the AI policy. The sample does not modify
ordinary scheduled map waves or boss schedules. Rest may not occur in a run
unless the actual pressure crosses its configured threshold.

The two autonomous factions independently evaluate the same authored bilateral
alliance utility (a deliberately simple project preference). Each sends only
its own normal diplomacy command. One request is not an alliance; the real
owner emits kEvDiplomacy on mutual consent and updates its actual teams.
No human consent or new treaty store. The richer treaty-only BehaviorTreaty
adapter remains for projects with the DiplomacyState owner; GameCore's
alliance command cannot represent trade, peace or open-border treaties.

Open this project in native Studio with its C++ module built or configure
AIVERSE_CONTENT_DIR to this project for the native client/headless build.
Source only: compilation, playable scene, UI and deterministic save/replay
acceptance have NOT RUN.
