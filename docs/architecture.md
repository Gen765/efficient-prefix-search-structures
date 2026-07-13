# Architecture

## Data structures

All four templates store a value and an end-of-word flag at terminal nodes.
`BaseTrie` uses `std::map<char, Node*>`; `HashTrie` replaces it with
`std::unordered_map`. The radix variants store an entire string on each edge
and split an edge when insertion finds only a partial match.

`AnyTrie` owns one instance of every implementation and dispatches operations
to the selected one. Its value type is fixed to `std::vector<int>`, matching
the line-number lists used by the text index.

## Text index

`src/main.cpp` normalizes input, records source line numbers, and builds a
forward index. Word mode also builds a reverse-key index for suffix searches.
Phrase mode indexes normalized sentence-like fragments. Prefix suggestions use
`collectKeysWithPrefix`; hash-backed variants do not promise result order.

## Ownership and metrics

Nodes are allocated with `new` and recursively released by each destructor.
The classes do not define copy/move semantics, so copying an instance would
duplicate owning pointers and is unsafe.

Node visits and node counts are instrumentation counters. The reported memory
value multiplies node count by `sizeof(Node)` and excludes all dynamically
allocated container, string, value, and allocator storage. It is a structural
proxy, not a complete memory measurement.
