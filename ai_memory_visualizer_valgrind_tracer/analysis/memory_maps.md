# Memory Maps

All addresses come from real runs on my machine. ASLR randomizes them on every run, so only the relative layout (stack high 0x7ff..., heap low 0x56...) and the offsets are stable.

## Program 1: heap_alias.c

Code:
```c
int *p = malloc(sizeof(int));   /* L1 */
int *q;
*p = 42;                        /* L2 */
q = p;                          /* L3 */
free(p);                        /* L4 */
```

Observed output:

### Step 1: after malloc (L1)
| Region | Name | Address | Value | Lifetime |
|--------|------|---------|-------|----------|
| Stack (main frame) | p | 0x7ffed1c74cd8 | 0x56464a5532a0 | until main returns |
| Stack (main frame) | q | (uninitialized) | indeterminate | until main returns |
| Heap | int block (4 bytes requested) | 0x56464a5532a0 | indeterminate | malloc (L1) until free (L4) |

### Step 2: after `*p = 42` and `q = p` (L2, L3)
| Region | Name | Address | Value |
|--------|------|---------|-------|
| Stack | p | 0x7ffed1c74cd8 | 0x56464a5532a0 |
| Stack | q | (main frame) | 0x56464a5532a0 |
| Heap | int block | 0x56464a5532a0 | 42 |

Aliasing: `p` and `q` are two different stack variables holding the same address, so `*p` and `*q` are the same heap object.

### Step 3: after free(p) (L4)
- The heap block at 0x56464a5532a0 is released. Its lifetime ended at free.
- `p` still holds 0x56464a5532a0 and `q` still holds 0x56464a5532a0. free() does not modify the pointer variables (confirmed by the second printf).
- Both are dangling: dereferencing either one is undefined behavior. Setting only `p = NULL` would NOT fix `q`.

## Program 2: recursion.c (fact(3))

Observed output:

Deepest point (all three frames alive, plus main's frame above them):
| Frame | n address | local address | Lifetime |
|-------|-----------|---------------|----------|
| main | (above, higher address) | none | whole program |
| fact(3) | 0x7fffe1b0f32c | 0x7fffe1b0f334 | call to return of fact(3) |
| fact(2) | 0x7fffe1b0f2fc | 0x7fffe1b0f304 | call to return of fact(2) |
| fact(1) | 0x7fffe1b0f2cc | 0x7fffe1b0f2d4 | call to return of fact(1) |

- Each call gets its own `n` and `local`. They do not share storage. Their addresses differ by 0x30 (48 bytes) per frame.
- The stack grows toward lower addresses: deeper calls have smaller addresses.
- Frames are destroyed in reverse order: fact(1) first, then fact(2), then fact(3). After fact(1) returns, 0x7fffe1b0f2cc is no longer valid for the program.
- No heap memory is used in this program.

## Program 3: dangling.c

Code:
```c
int *bad(void) { int x = 7; return (&x); }
int main(void) { int *p = bad(); printf("%p", (void *)p); }
```

Observed output:
gcc warning: `function returns address of local variable [-Wreturn-local-addr]`

- `x` lives in bad()'s stack frame at 0x7fffa6bf95a4. Its lifetime ends when bad() returns.
- The pointer returned is logically dangling, but the value actually stored in `p` in main is NULL, not 0x7fffa6bf95a4.

## AI Correction Log

### Correction 1: dangling.c (AI explanation was misleading)
- AI claimed: `p` in main holds 0x7fffa6bf95a4, the old address of `x`, which now points to a dead stack frame.
- Reality (verified by running the program): `p in main = (nil)`. The address was never copied into `p`.
- Why it was wrong: the AI reasoned from the C abstract machine ("return &x returns the address") and ignored the compiler. gcc detects that returning the address of a local is undefined behavior and compiles `return (&x)` into returning 0 (NULL). The disassembly of `bad` (objdump -d dangling) shows the return value being zeroed instead of an address being computed.
- Correction: the pointer is "dangling in source code" but "NULL in the compiled binary". Without the compiler's special handling, `p` would hold the stale stack address, and reading `*p` would give 7 or garbage depending on whether the stack slot was overwritten. Dereferencing here would crash with a segfault because p is NULL. Lesson: undefined behavior means the compiler can do anything, so observed output must be checked, not assumed.

### Correction 2: heap_alias.c (AI explanation was incomplete)
- AI claimed: after `free(p)`, `p` becomes invalid/NULL.
- Reality: both printfs print 0x56464a5532a0. free() releases the block but leaves `p` and `q` unchanged.
- Why it was wrong: free takes a copy of the pointer value, so it cannot modify the caller's variable. It also cannot know about the alias `q`.
- Correction: after free, `p` and `q` are both dangling pointers holding the old heap address. Lifetime of the object ended at L4, lifetime of the pointer variables continues until main returns.
