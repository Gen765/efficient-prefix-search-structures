# Efficient Prefix-Search Structures

Four C++17 prefix indexes with a shared façade:

- `BaseTrie`: one `std::map` of children per node.
- `HashTrie`: one `std::unordered_map` of children per node.
- `RadixTrie`: path-compressed edges and ordered child maps.
- `RadixHashTrie`: path-compressed edges and hash child maps.

This individual academic project was designed and implemented by Genís Verge
Martín and is released under the [MIT License](LICENSE).

## Verification Status

Fully verified.

The build, tests, example, and deterministic-input benchmark were run locally
using the commands recorded in [`docs/results.md`](docs/results.md).

## Requirements

- A C++17 compiler. CI and the documented commands use GCC.
- GNU Make for the convenience targets. The compiler commands shown below can
  also be run directly on Windows.

## Build and test

```sh
make
make test
make example
make benchmark
```

On Windows PowerShell without GNU Make:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc tests/test_tries.cpp -o test_tries.exe
.\test_tries.exe
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc examples/basic_usage.cpp -o prefix_example.exe
.\prefix_example.exe
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc benchmark/benchmark.cpp -o prefix_benchmark.exe
.\prefix_benchmark.exe 20000 5
```

The interactive text index is built with `make app` and run as
`./prefix_search` (or `.\prefix_search.exe` on Windows). It asks for an
implementation, word/phrase mode, and an input text path. In word mode it
supports exact `find` and `suffix` queries; failed exact searches offer prefix
suggestions.

## API example

[`examples/basic_usage.cpp`](examples/basic_usage.cpp) demonstrates insertion,
exact lookup, value retrieval, and prefix autocomplete through `AnyTrie`.

```cpp
AnyTrie trie(Impl::RadixHashTrie);
trie.insert("car", {1});
trie.insert("cart", {2});
trie.insert("cat", {3});

bool found = trie.exists("cart");
auto lines = trie.get("cart");
auto suggestions = trie.collectKeysWithPrefix("ca", 10);
```

Autocomplete order is deterministic for map-backed implementations but not for
the hash-backed variants. Callers that need stable presentation order should
sort the returned keys.

## Complexity

Let `L` be key length, `P` prefix length, `R` the number of nodes/edges visited
while collecting up to `k` results, and `d` the number of children at a node.
These bounds describe the implementation, not measured timing.

| Operation | `BaseTrie` | `HashTrie` | `RadixTrie` | `RadixHashTrie` |
| --- | --- | --- | --- | --- |
| Insert / exact lookup | `O(L log d)` | expected `O(L)`, worst `O(Ld)` | `O(L log d)` character comparisons | expected `O(L)`, worst `O(Ld)` |
| Prefix descent | `O(P log d)` | expected `O(P)`, worst `O(Pd)` | `O(P log d)` character comparisons | expected `O(P)`, worst `O(Pd)` |
| Collect up to `k` keys | `O(P log d + R)` | expected `O(P + R)` | `O(P log d + R)` plus copied output characters | expected `O(P + R)`, worst affected by hash collisions |
| Space | nodes and map entries proportional to stored prefixes | nodes and hash entries proportional to stored prefixes | nodes/edges proportional to branching points, plus edge labels | same compressed shape with hash-table overhead |

`get_Memory()` is only `node_count * sizeof(Node)`. It excludes dynamic map
storage, buckets, edge strings, stored values, and allocator overhead; it must
not be read as total process memory.

## Documentation

- [`docs/project-summary.md`](docs/project-summary.md): scope and provenance.
- [`docs/architecture.md`](docs/architecture.md): implementation details.
- [`docs/results.md`](docs/results.md): commands and locally reproduced results.
- `results/data/`: historical measurements retained as source artefacts. Their
  original corpora and runner are unavailable, so they are not treated as
  independently reproducible results.

The chart images under `docs/images/` contain aggregate benchmark labels and
values only; no personal information was observed. The original full academic
PDF was removed from the public working tree.

## Known limitations

- Keys are byte strings; there is no Unicode normalization.
- The implementation uses owning raw pointers and is not safely copyable.
- `remove` exists only on `BaseTrie` and `HashTrie`, not on the shared façade or
  radix variants.
- Hash-backed autocomplete order is unspecified.
- The interactive application has not been refactored into a non-interactive
  command-line interface.

## Authorship and academic context

Genís Verge Martín is the sole author of the four structures, benchmark,
examples and tests. The project originated as university coursework at
FIB-UPC; academic PDFs and submission material are intentionally excluded.
