# Pointer Workbench

[![CI](https://github.com/ArashA1/pointer-workbench/actions/workflows/ci.yml/badge.svg)](https://github.com/ArashA1/pointer-workbench/actions/workflows/ci.yml)

A C++17 templated doubly linked list focused on zero-allocation pointer manipulation, bidirectional iterators, and stable in-place merge sort, paired with an address-stability job queue example and an ASan/UBSan test suite.

## Structure

| Path | Contents |
|---|---|
| [`include/linked_list.hpp`](include/linked_list.hpp) | `LinkedList<T>` implementation with RAII copy/move semantics, bidirectional `Iterator`, and pointer-relinking operations. |
| [`src/job_queue.cpp`](src/job_queue.cpp) | Standalone priority queue example demonstrating stable ordering and preserved node addresses across `split`, `sort`, and `merge_with`. |
| [`tests/test_linked_list.cpp`](tests/test_linked_list.cpp) | Unit tests covering forward/reverse link invariants, iterator semantics, edge cases, duplicate stability, and pointer identity on 200-element random inputs. |

## Operations and Complexity

| Operation | Time | Extra Heap Allocations | Notes |
|---|---:|---:|---|
| `insert_front` / `insert_back` | O(1) | 1 node | Updates head/tail pointers directly. |
| `reverse` | O(n) | 0 | Flips `prev`/`next` links in place. |
| `reverse_nth(k)` | O(n) | 0 | Reverses contiguous blocks of size `k` in place. |
| `waterfall` | O(n) | 0 | Relinks every other node to the tail until reaching the current tail. |
| `split(k)` | O(n) | 0 | Detaches the tail segment at index `k` and returns it by value. |
| `merge_with(other)` | O(n + m) | 0 | Stably merges two sorted lists in place, leaving `other` empty. |
| `sort` | O(n log n) | 0 | Stable recursive merge sort over existing nodes. |

All mutating structural operations preserve node memory addresses, verified by the unit tests.

## Build and Test

Requires a C++17 compiler (GCC or Clang) and GNU Make.

```sh
make test
make demo
```

Default builds compile with `-std=c++17 -Wall -Wextra -Werror -pedantic -O2 -fsanitize=address,undefined`.

Expected demo output:

```text
read -> validate -> health-check
```
