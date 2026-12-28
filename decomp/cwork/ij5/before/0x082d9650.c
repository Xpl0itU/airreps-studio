/*
 * app_fn_082d9650 -- S865 stock function at 0x082D9650.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-byte:
 * the candidate compiles byte-identical to the stock body
 * (gcc15@-O2; ae2_probe byte ladder across GCC 13.2.1 /
 * GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0, fresh Task FR run, 2026-12-20).
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_082d9650__082d9650.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d9650(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    t1 = *(uint8_t *)(((uint8_t *)(uintptr_t)a1 + 472));
    *(uint8_t *)(((uint8_t *)(uintptr_t)a1 + 472)) = (uint8_t)(t1 + 0x00000001u);
    t2 = *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 5));
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 5)) = (uint8_t)(t2 & 0x000000FCu);
    t3 = *(uint8_t *)(((uint8_t *)(uintptr_t)a1 + 472));
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 5)) = (uint8_t)((t2 & 0x000000FCu) | (t3 & 0x00000003u));
    return a0;
}
