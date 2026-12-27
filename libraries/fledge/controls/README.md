# controls

Touch screens and settings that let more people play.

| Module | What it does |
|---|---|
| `controls` | colours for players who do not see all of them, sizes, less motion, keys with a check for conflicts |
| `controls/touch` | sticks, buttons and gestures (tap, double tap, long press, swipe, pan, pinch, turn) from raw fingers |

`touch.update` runs once a frame. A finger belongs to the stick or button that it first touched until it is lifted.
