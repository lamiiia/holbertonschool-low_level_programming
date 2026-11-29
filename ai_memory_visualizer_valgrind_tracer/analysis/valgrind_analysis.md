# Valgrind Analysis

Program: programs/vg_bugs.c, compiled with `gcc -g -O0`.
Command: `valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./vg_bugs N`
Raw logs: vg_logs/case1.txt ... case5.txt

## Case 1: leak due to lost ownership
- Code: `s = malloc(100); s = malloc(50); free(s);`
- Valgrind message: (paste the exact "definitely lost" line)
- Memory object: the 100-byte heap block from the first malloc (line __)
- Misuse: the only pointer to it (`s`) was overwritten at line __, so nobody can free it. The 50-byte block is freed correctly.
- Classification: definitely lost (not "still reachable")

## Case 2: invalid write (heap buffer overflow)
- Code: `a = malloc(3 * sizeof(int)); a[3] = 1;`
- Valgrind message: (paste "Invalid write of size 4" and the "0 bytes after a block of size 12" line)
- Memory object: the 12-byte block from line __
- Misuse: valid indexes are 0..2, `a[3]` writes at offset 12, one int past the end.

## Case 3: use-after-free
- Code: `free(a); printf("%d\n", *a);`
- Valgrind message: (paste "Invalid read of size 4" and "inside a block of size 4 free'd")
- Memory object: the 4-byte block, freed at line __, read at line __
- Misuse: the object's lifetime ended at free; `a` still holds the old address (dangling pointer).

## Case 4: use of uninitialised value
- Code: `u = malloc(sizeof(int)); if (*u > 0)`
- Valgrind message: (paste "Conditional jump or move depends on uninitialised value(s)" and the "Uninitialised value was created by a heap allocation" origin)
- Memory object: the 4-byte block from malloc at line __
- Misuse: malloc does not initialize memory; the branch depends on indeterminate data.

## Case 5: invalid free (double free)
- Code: `free(a); free(a);`
- Valgrind message: (paste "Invalid free() / delete / delete[]" and "Address ... is 0 bytes inside a block of size 4 free'd")
- Misuse: second free on a block whose lifetime already ended.

## AI Correction Log
- AI claimed: ... (copy what the AI you used said, word for word)
- Reality (checked against the log and the code): ...
- Why it was wrong: ...
