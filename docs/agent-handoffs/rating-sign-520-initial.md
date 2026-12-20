# Rating signs in shipped translations

Base `3c3272df409baab18add0cabddad1b748dc05a0f`. The client receives the magnitude of the rating change with `net.rating_up` or `net.rating_down` from `engine/net/NetClient.cpp`. The nine engine catalogs in `engine/assets/lang` supply the sign. English is the source table. English and Russian nest the key under `net`, while the other seven tables use dotted keys. The engine table translation tool edits these files directly.

## Plan

The original `aiverse_i18n fonts --engine engine/assets --engine-tables --lang TAG` reported U+2212 missing for every shipped language. It was the only missing glyph in de, en, es, fr, pt-BR and ru. Use the supported ASCII hyphen-minus with the existing positive magnitude. Keep every placeholder and the positive sign intact. Add a regression for the actual translated network messages, run text and font checks and compare the affected tables. Preserve fonts, artwork, simulation and network code.
