# Headless actor linkage in AUTO
Apps, claude/project-thread-85kgdi.
Implementation 9b822f5f56.


The native entry includes ActorRunner.h, which calls makeContentReader and
actor::host. The actor subdirectory was checking the cache string AUTO
instead of the resolved selection. That omitted both dependencies when a
custom project or a missing compiler selected main.cpp.

The fixture in tests/tools/fledge_headless_targets now checks both library
names on every successful configuration. With the old predicate it failed
on the first fallback (other/skirmish, missing nemi_actor). With the resolved
selection tests/tools/fledge_headless_auto.cmake passed including repeated
changes of project and compiler in one cache. The fixture checks the link
graph, not a full native relink. Keep the native runner for custom factories.
