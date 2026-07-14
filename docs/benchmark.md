# Benchmark

`benchmark/benchmark.cpp` generates the same 20,000 keys on each run, builds
each trie and performs five complete exact-lookup passes.

```sh
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc \
  benchmark/benchmark.cpp -o prefix_benchmark
./prefix_benchmark 20000 5
```

One MinGW run produced:

| Implementation | Build (ms) | Lookup (ms) | Checksum | Nodes |
| --- | ---: | ---: | ---: | ---: |
| `BaseTrie` | 216.000 | 824.894 | 999950000 | 202,232 |
| `HashTrie` | 582.565 | 888.592 | 999950000 | 202,232 |
| `RadixTrie` | 141.003 | 539.294 | 999950000 | 22,224 |
| `RadixHashTrie` | 128.001 | 511.002 | 999950000 | 22,224 |

The equal checksums are a quick guard against comparing implementations that
returned different values. The node count is the implementation's own
structural counter; it is not a measurement of heap usage.

These numbers are useful for comparing layouts under this workload, but they
are not portable performance guarantees. Compiler, standard library, hardware
and key distribution all matter. The older charts in `docs/images/` come from
the coursework experiments and use different text corpora.
