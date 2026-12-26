# Mechanics from a description

Say what a unit should do. The engine finds the ECS systems and components it already has for that, writes the change of `rules.json`, and plays the
same small match with and without it to show that it works. No code is generated, and the same text gives the same result every time.

Code: `engine/playtest/MechanicComposer.h` (reading and writing the rules), `engine/game/MechanicTrial.h` (the match). Skill:
`skills/gameplay/aiverse-mechanic-composer/SKILL.md`. Demo: `demos/mechanic-composer`.

## Through MCP

| Tool | What it does |
|---|---|
| `mechanic_blocks` | effects and triggers, the systems and components behind each, the numbers they take |
| `mechanic_compose` | parts, changes of the rules before and after, the trial. Saves nothing |
| `mechanic_apply` | the same, then saves. Refuses when a part does not work or a clause was not understood (`force` saves anyway). `undo` with the returned `changes` takes it out |

```json
{"text": "Лучник замедляет врагов на 30% на 4 секунды при попадании, раз в 20 секунд призывает двух волков"}
{"parts": [{"effect": "slow", "trigger": "hit", "type": "archer", "percent": 30, "seconds": 4}]}
```

In Studio the tools are in the Playtest panel.

## Effects and triggers

A part is an effect and what sets it off.

| Trigger | Written as | Systems |
|---|---|---|
| `hit` | `onHit` of every weapon of the type | weapons, projectiles |
| `cast` | an ability, used by the computer player too | abilities, orders |
| `pulse` | a permanent status that acts around the unit every `every` seconds | effects |
| `death` | `onDeath` | death |
| `always` | a permanent status, or a block of the type | by effect |

| Effects | |
|---|---|
| on enemies | `slow`, `poison`, `damage`, `stun`, `root`, `push`, `pull`, `weaken`, `convert` |
| on allies or itself | `heal`, `shield`, `haste`, `strengthen`, `protect` |
| of the unit | `summon`, `blink`, `invisible`, `lifesteal`, `regen`, `income`, `train` |

Not every pair makes sense; `mechanic_blocks` lists `triggers` of each effect. A pair that does not work is replaced by one that does, and the part says so in `notes`.

## How the text is read

The text is cut into clauses at commas, full stops and "and". In each clause the longest known word decides the effect, another the trigger. The unit named first is the owner and
stays so until another one is named; a unit named after "summons" or "produces" is the one that comes. Units are found by id, `name`, `nameRu` and `nameEn`, in any
grammatical case. Numbers go by what stands next to them: `30 %`, `4 seconds`, `every 20 seconds`, `radius 3`, `20 % chance`. A clause with numbers only
belongs to the one before it.

This is a word matcher, not a language model. An agent that understood more than it did should pass `parts`.

## The trial

The type under test stands on an empty field with a plain foe or ally. Both matches have the same seed and orders. The part passes when the thing it promises differs: a
slowed foe walks fewer metres, a shielded ally loses less health, a summoner has more units. With several parts each is judged against the rules
that have all the others, so one part cannot pass for another.

An invisible unit is hidden from those who look for a target; the one already fighting it does not lose it, so the hunter in that trial comes from afar.

What it does not show: balance, the scripts, triggers and match modes of the game (they are switched off in the trial), and native modules. The weapons of the type are taken away
where its own blows would hide the effect. The two numbers are of this field, not of a real battle.

## Checked

`mechanic_composer`: reading in both languages, writing and undo, and all pairs of effect and trigger played with and without; the systems and components
named are compared with the access the engine declares for its systems. `mechanic_mcp`: the tools, saving, undo, refusals.
