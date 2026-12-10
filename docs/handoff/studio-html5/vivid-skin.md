# VIVID skin generator

Character Creator → Кожа uses the native schema through useHumanLook. The procedural controls
appear on hosts with skinGen fields and require a mapped skin material. The Appearance panel also
exposes the raw fields. Use tests/vividSkin.tsx in native Studio with the isolated Ada project
to verify live generation, six captures and preset reload. The browser alone cannot render this
project model. Keep source assets local. Older plugin binaries may reject new look fields.

HumanPortraitLibrary uses humanPortraitPresets through the existing shape and look operations.
tests/vividLibrary.tsx selects each fictional character through the native panel and verifies the
applied face, seed, iris and hair fields. Regional labels are browse categories only.
