/*
 * app_fn_0828e88e -- S865 stock function at 0x0828E88E.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-byte:
 * the candidate compiles byte-identical to the stock body
 * (gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1; ae2_probe byte ladder across GCC 13.2.1 /
 * GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0, fresh Task FR run, 2026-12-20).
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_0828e88e__0828e88e.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828e88e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    t1 = *(uint16_t *)(((uint8_t *)(uintptr_t)a1));
    if (t1 == 0) {
        return a0;
    }
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0)) = (uint8_t)0x00000004u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 1)) = (uint8_t)0x00000002u;
    t2 = *(uint8_t *)(((uint8_t *)(uintptr_t)a1));
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 2)) = (uint8_t)(t2 & 0x0000000Fu);
    t3 = *(uint16_t *)(((uint8_t *)(uintptr_t)a1));
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 3)) = (uint8_t)((t3 >> 8) & 0x0000000Fu);
    return (a0 + 0x00000004u);
}
