# Stage 4.9

79e10f7d7b96ccb0a18b5dc0c75d5f171ff26b90 adds CPU ray budget governor with EMA, thermal halving, overload reduction and delayed recovery, plus rotating minimum service and priority grants for volumes with new probes and near cascades. Grants are counts, not selected indices. Caller supplies GPU timing/thermal signals, unique volume IDs and consumes grants; no per-probe priority, LENS binding, actual scheduler integration or GPU timing instrumentation yet. No builds/tests or main merge. Next: priority batch scheduling and final GI sampling.
