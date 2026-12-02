# Stage 3D.8.2.8

Commit 5233f0964445a4530aaf2c92ed4225e71ceaa525 adds content-addressed .sdfc file storage, exact-length decoding, key validation, temporary file write and rename. Requires single writer per directory and trusted local content. Atomic visibility depends on filesystem rename semantics; no fsync/power-loss durability, disk quota or garbage collection. Digests still caller supplied; native STRATA cook integration and async I/O pending. No builds/tests or main merge.
