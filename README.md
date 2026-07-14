# Lab 3 — Doubly Linked List

A templated doubly linked list (`ListDoublyLinked<T>`) using smart pointers for ownership: `std::unique_ptr` owns the `next` chain, while `prev`/`tail` are raw pointers to avoid double frees during deletion.

## Files

- `list_doubly_linked.h` — the list implementation.
- `test_list_doubly_linked.cc` — GoogleTest unit tests.
- `Makefile` — builds and runs the test binary.

## Build & run

Requires GoogleTest (`-lgtest -lgtest_main -pthread`).

```
make
make run
```
