# Stage 3D.8.4.28

Commit 72c04b6ce3bffc1c0ffaedb353e45921c40e23e4 adds two persistent descriptor uploads, atlas identity pairing, write/finish/promote and read/finish leases, completed-fence promotion and waiting discard. Each buffer receives half the total logical memory budget. Host owns actual atlas leases, submission ordering and fence timeline; failed attempted writes require finishWrite. No automatic atlas synchronization, per-page GPU revision ABI, signed retention or native integration yet. No builds/tests or main merge.
