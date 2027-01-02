# Float Bunker Wars project in standalone AUTO
Apps, claude/project-thread-85kgdi.
Implementation e7652b84da.


The deterministic project pairing now handles float too. The fixture
checks the numeric mode byte and desktop build identity before comparing
the replay's checkpoints. The first generation overlapped an incomplete
twin_map import. Built macOS arm64 against committed 6999efcec1, with
both project installers and the pinned compiler. The float acceptance
port of BwAITests.inc passed nine local cases. No original C++ binary
comparison because of the removed GameCore calls.

All four float pairs completed, replayed and resumed from their own
save with matching checkpoint tails. Normal 4241 ticks 091a680c2b64806f,
easy 2501 6ee45ad89f1d10c3, Bishop 2761 a48b7f169e127805 and Ashley
3861 69f7d46a87569fdd. Bishop verified 240 ticks after each of three
restore methods. AUTO reconfiguration passed including hot reload and
the float test registration. Next check parallel_tick in the root build.
