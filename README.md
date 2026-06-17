# Dynamic Memory Allocator

A custom dynamic memory allocation library in C that manages its own heap obtained directly from the OS, without using `malloc` or `calloc`.

## Overview

This project implements a dynamic memory allocator from scratch. It requests a heap from the operating system via `mmap` at initialization and serves all allocations from within that region. Free memory is tracked using an explicit free list threaded through the heap itself, so no extra memory is needed for bookkeeping.

## Features

- Heap initialization via `mmap`, rounded up to the nearest page size
- Explicit free list (singly linked, kept sorted by address) for tracking free blocks
- First-fit allocation with 8-byte alignment
- Block splitting to reuse oversized free blocks
- Coalescing of adjacent free blocks on free to limit fragmentation
- Magic-number validation and bounds checking to catch invalid pointers and double frees

## API

- `init(size)` — request and initialize the heap
- `mem_allocate(size)` — allocate a block, returns a pointer or NULL
- `mem_free(ptr)` — free a previously allocated block
- `print_free_list()` — print the current state of the free list

## Tech Stack

C, Make, Linux, `mmap`

## Building

\`\`\`bash
make
\`\`\`

## Testing

\`\`\`bash
./test_memalloc
\`\`\`

The test suite covers out-of-order frees with coalescing, allocation after freeing, filling the heap until allocation fails, a fragmentation pattern (freeing every other block), and edge cases such as zero/negative sizes, freeing NULL, and double frees.

## What I Learned

This class project helped me get more comfortable moving through raw memory and figuring out how to adapt to alignment requirements so that blocks have valid boundaries. I could see firsthand how splitting and coalescing decisions affect the reuse of memory, and why an efficient fit strategy matters for performance.
