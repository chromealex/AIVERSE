# Verified template rules in headless · 2026-12-30

Implementation 9aff357486.

Move the implementations from tests/fledge/rules/template_rules.fdg to
engine/fledge/game/template_rules.fdg and share them with rule_lab.
The runner accepts the exact ordered entry files of four shipped projects
and verifies the SHA-256 of every loaded simulation script including the
scripted utility. A custom build binding still takes precedence.
Playtest registers fresh handlers and state for the verification match.
The boss and perk messages now also enter the rule log, and the players
list follows the actual roster.

tests/tools/fledge_headless_templates.py ran the native runner with Lua
and the Fledge runner on the same installed projects, seed 7 up to 31
seconds. Per-second logs, summaries, rewards and replay in both
directions passed. Changing the imported utility and the raid entry
in temporary copies caused the expected refusal. The module test for
the ordered entry list passed in fixed and float.

| Project | Final deterministic checksum |
| --- | --- |
| boss_arena | a52af2ef92d3a17c |
| extraction | 4698a0d0987e8fed |
| perk_arena | 7b0bfedb3cf4d6e7 |
| scripted | d0e478164e1cb3f8 |

The scripted test crossed the 30-second reward at 637f466a2a09aaf7.
It did not exercise chain_heal or the veteran bonus. Arbitrary Lua and
third-party native modules are still outside this runner. The next
checks include a build with all the changes and the per-project bindings.
31.3% switched, 55.4% written.
