# Valgrind Analysis

## 1. Objective

Analyze Valgrind reports by connecting memory errors to their actual causes in the source code, including memory ownership and object lifetimes.

Command used:

```bash
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./program_name
```

## 2. Program Analysis

### 2.1 Stack Example – `stack_example.c`

**Result: 0 errors.**

- No invalid reads or writes.
- No use-after-free.
- No detected memory leaks.
- Recursive calls create independent local variables with separate lifetimes.

```text
ERROR SUMMARY: 0 errors from 0 contexts
```

### 2.2 Aliasing Example – `aliasing_example.c`

**Result: 3 errors.**

Both `a` and `b` point to the same heap allocation. After `free(a)`, the program continues accessing the released memory through `b`.

| Line | Error | Cause |
|---|---|---|
| 42 | Invalid Read | Accessing `b[2]` after free |
| 44 | Invalid Write | Modifying `b[3]` after free |
| 45 | Invalid Read | Reading `b[3]` after free |

**Root Cause:** Use-After-Free.

The 20-byte allocation was freed, but the alias `b` was not set to NULL.

There were no memory leaks because the allocation was eventually freed.

### 2.3 Heap Example – `heap_example.c`

**Result: 6 bytes definitely lost.**

The program allocates two `Person` objects, each containing a dynamically allocated name.

Bob's memory is freed correctly, but Alice's name is not.

The function `person_free_partial()` only executes:

```c
free(p);
```

It does not free `p->name`.

**Root Cause:** Memory Leak due to Lost Ownership.

The leaked 6 bytes correspond to `"Alice\0"`. Freeing the structure without freeing its name loses access to the allocated string.

### 2.4 Crash Example – `crash_example.c`

**Result: 1 Invalid Write.**

The program calls `allocate_numbers(0)`, which returns NULL because `n <= 0`.

However, it accesses:

```c
nums[0] = 42;
```

without checking the returned pointer.

**Root Cause:** NULL Pointer Dereference.

Valgrind reported an invalid write at line 32, resulting in a segmentation fault (`SIGSEGV`).

It also reported 1,024 bytes as `still reachable`, originating from an internal `stdio` buffer, not a definite application memory leak.

## 3. Summary of Findings

| Program | Valgrind Result |
|---|---|
| `stack_example` | 0 errors |
| `aliasing_example` | 2 Invalid Reads, 1 Invalid Write |
| `heap_example` | 6 bytes Definitely Lost |
| `crash_example` | 1 Invalid Write through NULL |

## 4. Critical Review of AI Analysis

AI helped explain memory behavior, but its explanations were not always sufficiently accurate or clear.

**Technical accuracy:** An initial AI diagram showed `a` and `b` pointing to a released heap block after `free(a)`. This was an oversimplification. The allocation's lifetime ends after `free()`, and pointer values referring to the expired object become indeterminate under the C standard.

**Explanation quality:** AI sometimes over-explained simple concepts, adding unnecessary details and making them seem more difficult than they were. For example, I spent approximately 30 minutes trying to understand stack frames through AI explanations, while a five-minute YouTube video explained the concept much more clearly.

This showed that longer explanations are not necessarily better. AI can be useful but may be misleading in presentation, even when parts of its explanation are technically correct.

All explanations were reviewed against the source code and Valgrind output.

## 5. Conclusion

The analysis demonstrated four different memory behaviors:

- **Stack:** Normal recursive execution without detected errors.
- **Aliasing:** Use-after-free through a dangling pointer.
- **Heap:** Memory leak caused by lost ownership of an allocated string.
- **Crash:** Invalid memory access through a NULL pointer.

Valgrind reports should be understood through actual memory behavior, not treated as isolated warnings. AI can support the analysis, but its explanations must be independently verified.
