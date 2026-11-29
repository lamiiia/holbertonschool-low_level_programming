# Crash Report: programs/crash.c

## 1. Description of the crash
Running `./crash` terminates with SIGSEGV (exit code 139) at the `printf` in main (line __).
gdb shows the faulting instruction reading from address 0x8, and `n` is 0x0:
(paste the gdb lines: `n = 0x0`, `&n->next = 0x8`, and the `x/i $pc` instruction)
Valgrind reports: `Invalid read of size 8 ... Address 0x8 is not stack'd, malloc'd or (recently) free'd`
(paste the exact lines from vg_logs/crash_valgrind.txt)

## 2. Memory involved
- Stack: `head` and `n` are local pointers in main's frame. They are valid and not corrupted.
- Heap: three `struct node` blocks (16 bytes each) allocated by `add`, holding values 3 -> 2 -> 1 -> NULL. All valid, none freed.
- The invalid access is NOT to stack or heap memory. It is to address 0x8, which is in the unmapped low page (page zero) of the address space.

## 3. Root cause (causal chain)
1. `find(head, 99)` walks the list 3 -> 2 -> 1 and never finds value 99 (line __).
2. The loop ends when `head == NULL`, and `find` returns NULL (line __). That is the documented "not found" result.
3. main stores it in `n` (line __) without checking it.
4. `n->next` is evaluated at line __. `next` sits at offset 8 in `struct node` (4 bytes `int value` + 4 bytes padding for 8-byte pointer alignment).
5. The CPU computes address 0 + 8 = 0x8 and issues an 8-byte load.
6. Page zero is deliberately left unmapped by the OS, so the MMU raises a page fault, and the kernel delivers SIGSEGV.

## 4. Why the access is invalid
`n` holds no object: its value NULL means "points to nothing", so no lifetime or storage exists for `n->next`. Dereferencing a null pointer is undefined behavior (C11 6.5.3.2). The crash is deterministic here only because the compiler (-O0) emitted the load literally; the standard does not promise a crash.

Category of UB: null pointer dereference caused by an unchecked return value. It is not a use-after-free, not a buffer overflow, not an uninitialized pointer, and not a stack overflow.

## 5. Critique of AI explanations
(Replace with what YOUR AI said. Typical wrong claims to check:)
- AI claimed: "heap buffer overflow / out-of-bounds on the list". Wrong: Valgrind says address 0x8 is not in or next to any malloc'd block.
- AI claimed: "n is uninitialized". Wrong: `n` is assigned at line __ from find()'s return value, and gdb prints exactly 0x0.
- AI claimed: "the list is corrupted / head is NULL". Wrong: all three nodes are intact; the lookup simply has no match.
- AI claimed: "the fault address is 0x0". Imprecise: it is 0x8, the offset of `next`. This offset is what proves the dereference was through a NULL `struct node *`.
- Correct part (if the AI said it): "add a NULL check after find()".

## 6. Suggested fix (optional, not applied)
After line __: `if (n == NULL) { puts("not found"); return (1); }`
Also free the list before exiting (3 leaked nodes, unrelated to the crash).
