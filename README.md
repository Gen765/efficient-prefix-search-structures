# 🔍 Efficient Prefix-Search Structures

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C)
[![CI](https://github.com/Gen765/efficient-prefix-search-structures/actions/workflows/ci.yml/badge.svg)](https://github.com/Gen765/efficient-prefix-search-structures/actions/workflows/ci.yml)
[![MIT License](https://img.shields.io/badge/license-MIT-2ea44f)](LICENSE)

I built four C++17 prefix indexes to explore two choices that have a noticeable
effect on a trie: path compression and the container used for child nodes. All
four expose insertion, exact lookup and prefix autocomplete through the same
`AnyTrie` façade.

## 🧠 Data structures

```text
Trie                         Radix tree

root                         root
 └── c                        └── ca
     └── a                        ├── r
         ├── r                    └── t
         └── t
```

| Implementation | Edges | Child lookup |
| --- | --- | --- |
| `BaseTrie` | One character | `std::map` |
| `HashTrie` | One character | `std::unordered_map` |
| `RadixTrie` | Path-compressed | `std::map` |
| `RadixHashTrie` | Path-compressed | `std::unordered_map` |

For a key of length `L`, map-backed exact lookup is `O(L log d)`, where `d` is
the number of children at a node. Hash-backed lookup is expected `O(L)`. Prefix
collection also depends on the part of the subtree visited to produce results.

## 🚀 Build and test

You need a C++17 compiler and GNU Make:

```sh
make
make test
make example
make benchmark
```

The interactive text index is a separate target:

```sh
make app
./prefix_search
```

It indexes words or phrases from a text file. Word mode supports exact and
suffix searches and offers prefix suggestions when an exact search fails.

On Windows without Make, the tests can be compiled directly:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc tests/test_tries.cpp -o test_tries.exe
.\test_tries.exe
```

## 💻 API example

[`examples/basic_usage.cpp`](examples/basic_usage.cpp) contains a complete
example. The core API looks like this:

```cpp
AnyTrie trie(Impl::RadixHashTrie);
trie.insert("car", {1});
trie.insert("cart", {2});
trie.insert("cat", {3});

bool found = trie.exists("cart");
auto lines = trie.get("cart");
auto suggestions = trie.collectKeysWithPrefix("ca", 10);
```

Map-backed tries return autocomplete results in a stable order. Hash-backed
tries do not, so callers should sort the keys when presentation order matters.

## 📊 Benchmark

The benchmark builds 20,000 deterministic keys and performs five full lookup
passes. In this MinGW run, path compression reduced the structural node count
from 202,232 to 22,224.

<p align="center">
  <img src="docs/images/benchmark-comparison.svg"
       alt="Build and lookup time for the four trie implementations"
       width="760">
</p>

| Implementation | Build (ms) | Lookup (ms) | Nodes |
| --- | ---: | ---: | ---: |
| `BaseTrie` | 216.000 | 824.894 | 202,232 |
| `HashTrie` | 582.565 | 888.592 | 202,232 |
| `RadixTrie` | 141.003 | 539.294 | 22,224 |
| `RadixHashTrie` | 128.001 | 511.002 | 22,224 |

Timings vary by compiler and machine. The workload and command are documented
in [`docs/benchmark.md`](docs/benchmark.md); older coursework plots remain in
`docs/images/` for comparison.

## ⚠️ Current limitations

- Keys are byte strings; there is no Unicode normalization.
- Nodes use owning raw pointers and the trie classes are not safely copyable.
- `remove` is implemented only by `BaseTrie` and `HashTrie`.
- `get_Memory()` counts `sizeof(Node)` values, not map buckets, strings,
  stored values or allocator overhead.

More detail on the layouts and text index is available in
[`docs/architecture.md`](docs/architecture.md).

## 💡 What I learned

- How path compression changes the shape and practical cost of a trie.
- Why ownership and copy semantics matter when a data structure uses raw
  pointers.
- How benchmark workload and input distribution can change a performance
  comparison.

This started as an individual FIB-UPC coursework project. The code, examples
and tests are released under the [MIT License](LICENSE).
