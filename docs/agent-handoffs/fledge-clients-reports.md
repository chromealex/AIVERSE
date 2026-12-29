# fledge-clients, stage 24: what servers and matches without a screen tell

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `place_report.fdg` (`PlaceReport.h`): the lines of `nemi_place serve`, `bots` and `load`.
- `headless_report.fdg` (`MatchReport.h`): the state line of a match, benches of ways, tiles and groups, the profile of `nemi_headless`.
- `places.fdg` got `left` and `right`, numbers and words in a column.

Results (Linux container, x64): `fledge_match_report` compares 2000 rounds of random numbers with what `printf` makes, the same to the letter;
`fledge_place_rules` has the lines of the place server.

Still C++ in these programs: what they run and time, options, files.
