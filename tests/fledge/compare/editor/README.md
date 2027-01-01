# The editor in Fledge beside its C++

Programs that send the same random calls to the old C++ and to the Fledge of `apps/editor/fledge` and compare answers and files. They were made while the
code moved, are run by hand and are no part of the build. `@WORK@` and the like stand for places that `setup.sh` puts in.

```
export FLEDGE=...            # the compiler of engine/fledge/generated/VERSION
tests/fledge/compare/editor/setup.sh WORK BUILD [OLD]
cd WORK
```

`BUILD` is a Ninja build with `nemi_editor_core` and `nemi_editor_scene_adapter_tests`. `OLD` is a checkout whose sources fit the libraries of `BUILD`; it may be
this one. The C++ program is linked with `bash fzl.sh WORK/x.cpp WORK/x OLD`, the other with `$FLEDGE build --release x.fdg -o x`.

| Folder | What is compared | How |
| --- | --- | --- |
| `journals` | journals with crashes, links and changed files: documents (`j`), textures (`t`), moves of assets (`m`), materials (`p`) | build `oldX.cpp` and `newX.fdg`, then `bash run.sh`, `runt.sh`, `runm.sh`, `runp.sh "SEEDS" PROJECTS` |
| `headless` | all operations of the editor without a window on the installed game templates (`~/.nemi/packages/templates`) | build `fz129.cpp` and `drive129.fdg` as `new129`, then `bash run129.sh "SEEDS" CASES SHOWN`; `ONLY="field road"` takes these groups, `TPL="name"` these templates; `soft129.txt` lists operations with no answer in Fledge yet, `sp131.py` makes special arguments |
| `parts` | parts of the document of a map, files, history, the open project (stages 113 to 128) | `run123.sh` to `run128.sh`; the numbers are those of the stages |
| `operations` | two programs `nemimcp`, WORK`/old` with the C++ and WORK`/new101` with the Fledge, group by group (stages 100 to 121) | `bash runmk.sh NUMBER CALLS SEEDS...` runs `mkNUMBER.py` |

A run ends with the count of what differs. `cmp*.py` leave out what is meant to differ; the handoff of each stage (`docs/agent-handoffs/fledge-apps-*.md`) names it.

Checked after they were put here: `journals` and `headless` run through; `parts` and `operations` were only copied and may need a look at their paths.
