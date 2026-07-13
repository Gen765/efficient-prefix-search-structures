# Project summary

This repository compares four trie layouts used by an interactive text index:
ordered and hash-map child containers, each with and without path compression.
The source exposes exact insertion and lookup, value replacement, prefix key
collection, and approximate structural counters.

This was an individual academic project. Genís Verge Martín authored the
implementation, benchmark, examples and tests. The source is released under
the MIT License.

The original academic report was removed because a complete submitted report
is not needed to build or understand the public code. This documentation is an
independent, sanitized description based only on the repository contents and
the verification runs recorded in `results.md`.
