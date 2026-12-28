# Fledge, core: hashes, hidden bytes, signatures

`blake.fdg` (BLAKE2b), `sealing.fdg` (XChaCha20-Poly1305), `signing.fdg` (SHA-512, Ed25519), for C++ `engine/fledge/Secrets.h`.
`third_party/monocypher` and the library `nemi_crypto` are deleted. Random numbers of the system stay in `engine/net/Crypto.cpp` and
`engine/pack/PackCrypto.cpp`.

- Bytes and results are those of Monocypher 4.0.2, also which signatures count (points of low order make no difference, a number
  that is not below the order is wrong). Nothing that is hidden decides about a branch or an index.
- The module `crypto` of Fledge is not used: it needs libsodium.
- `sign` and `publicKeyOf` are for tests; authors sign with `tools/pkg/nemi_signing.py`.

Checks on Linux x64 against Monocypher: 30000 random hashes and sealed texts, 1500 keys and signatures with changed ones and points of low
order, none differs. 64 MB: sealing 0.35 s (0.21 s before), BLAKE2b 0.25 s (0.10 s before); one signature is checked in 0.14 ms.
