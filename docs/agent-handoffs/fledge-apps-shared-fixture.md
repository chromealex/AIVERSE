# Mixed actor fixture for the two headless executables

Implementation 6c013640d3.

Base a857ca37e6. Last progress 31.3% switched and 56.0% written.

tests/tools/fledge_headless_actors.py --shared adds the two actors,
weapon and collider from tests/shared_match_test.cpp content() to
the triggerlab project. Leave the original 12 types in place to
exercise the implicit character type from GameData.cpp. Use the same
seed, verification, exact save and cross-restore checks as for the
five original templates.

Parsed the actual rules and all 534 placed entities. An in-memory test
built from shared_documents passed 1/1 in each numeric mode with the
pinned interpreter. It opened the actor project, verified that both
hosts were registered, stepped the simulation and found two character
units. The native cross-check is still pending. Run on a matching CPU
after regenerating and building the two programs.

```sh
python3 -B tests/tools/fledge_headless_actors.py "$NATIVE" "$FLEDGE_CLI" "$NEMI_TEMPLATES_DIR" --shared
```
