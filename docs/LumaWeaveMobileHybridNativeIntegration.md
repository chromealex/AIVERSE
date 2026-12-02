# Native integration tranche

20891a676e30c677009e207682f5060e42e6df08 adds GPU native evidence packing and query/pack/fuse orchestration. 3fedc7a0b93d1ba9d7b20fac1270706e690d40fe adds opt-in one-shot batch invocation in LumaWeavePostProcess::resolve. Caller owns ray generation, buffer and pipeline allocation, certification, frame pairing, resource lifetime and effect consumption. Ordering relies on backend dispatch ordering; health callback is not a barrier. No automatic native activation, software evidence packing or complete visual integration yet. No builds/tests or main merge.
