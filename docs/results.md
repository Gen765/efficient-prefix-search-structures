# Reproduced results

This file is updated only from commands executed against the current working
tree. Benchmark timings depend on the machine and compiler; the checksum and
node counts are included to make accidental workload changes visible.

Reverified on WSL2 Ubuntu with GCC 11.4.0 and GNU Make.

## Commands and output

```text
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc tests/test_tries.cpp -o test_tries.exe
.\test_tries.exe
All prefix-search tests passed (4 implementations).

g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc examples/basic_usage.cpp -o prefix_example.exe
.\prefix_example.exe
exists(cart): true
value(cart): 2
autocomplete(ca): car cart cat

g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc src/main.cpp -o prefix_search.exe
```

The application compilation completed with exit code 0 and no output.

Benchmark command:

```text
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc benchmark/benchmark.cpp -o prefix_benchmark.exe
.\prefix_benchmark.exe 20000 5
```

The complete target sequence was then verified with:

```text
mingw32-make clean all example benchmark
```

Output from that final benchmark run:

```text
implementation,keys,repeats,build_ms,lookup_ms,checksum,nodes
BaseTrie,20000,5,39.987,57.757,999950000,202232
HashTrie,20000,5,62.833,129.630,999950000,202232
RadixTrie,20000,5,7.788,35.921,999950000,22224
RadixHashTrie,20000,5,44.180,29.822,999950000,22224
```

The benchmark generates the same 20,000 keys on every run and performs five
complete exact-lookup passes. Timings are observations from this run, not
portable performance guarantees. Equal checksums confirm that all variants
returned the same values; node counts are implementation counters.

## Sanitizers

```text
g++ -std=c++17 -g -O1 -Wall -Wextra -pedantic \
  -fsanitize=address,undefined -fno-omit-frame-pointer \
  -Isrc tests/test_tries.cpp -o /tmp/test_tries_san
ASAN_OPTIONS=detect_leaks=1 /tmp/test_tries_san
```

All four implementations passed. AddressSanitizer, leak detection and
UndefinedBehaviorSanitizer produced no diagnostic output.

## Historical artefacts

`results/data/` and `docs/images/` predate the reproducible benchmark runner.
The raw files describe aggregate measurements and the images contain no
observed personal information. Because the original corpora, machine details,
and exact runner are unavailable, those values are retained as historical
artefacts and are not used to claim current performance.
