# From C++ to Fledge with a tool

`tools/fledge/translate.py CONFIG.json` reads the syntax tree clang makes of a header and writes Fledge. It is for the port of the engine
and goes away with the last C++ file. It took `dressStructure` of `engine/toolkit/BuildingStructure.h` (4600 lines) without a gap.

What it does not know stands in the output as `TODO(...)`; `fledge check` finds the rest.

## Config

| Key | Meaning |
|---|---|
| `source`, `include`, `filter` | headers, folders of `-I`, the namespace to read |
| `take`, `skip`, `drop` | functions to start from (what they call comes too), functions to leave alone, functions to remove at the end |
| `out` | the Fledge file |
| `types`, `named`, `rename` | C++ type to Fledge type, type of every parameter or field of a name (`seed` to `long`), new names |
| `extern` | C++ function to the Fledge function that stands for it |
| `uses`, `prelude`, `hand` | modules to use, a file put first, functions written by hand that replace the translated ones of the same name |
| `given` | types that `prelude` or `hand` brings |
| `rows` | `in`, `out`, `cpp`: makes readers and writers that carry whole structs between C++ and Fledge as one row of numbers |
| `swap` | pairs of texts to replace at the end |

## What it takes

Free functions, methods, lambdas with captures (they become functions), nested structs and enums, `switch`, loops over ranges, structured
bindings, `vector`, `array`, `pair`, `optional`, `map`, `string` in simple use, default arguments and values.

## What it does not take

Templates of its own, virtual functions, `unique_ptr`, iterators and most of `<algorithm>` with iterators, pointers to items (use an
index), references kept in structs, exceptions, streams and formatting, `++` inside of an expression, `vector::resize` (Fledge has none),
`uint32_t` arithmetic that wraps (write it by hand with `long` and a mask), Real and Vec3 of the simulation (write generic code by hand).

## How to work with it

1. Copy the header to a folder outside the tree, change there what the tool does not take, and put that folder first in `include`.
2. Translate, `fledge check`, write what is missing into `prelude`.
3. Compile the old and the new code into two programs, compare digests on random input (some thousand cases), then measure.
4. Write the few hot functions by hand (`hand`). What helped: no arrays as arguments of small functions, storage that stays for the next
   round, no work repeated inside of loops.
5. Give the names a last look: a translated file is edited by hand from then on.
