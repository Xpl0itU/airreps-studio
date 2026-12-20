/*
 * app_fn_082ba8f8 -- S865 stock function at 0x082BA8F8.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-byte:
 * the candidate compiles byte-identical to the stock body
 * (gcc15@-Os; ae2_probe byte ladder across GCC 13.2.1 /
 * GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0, fresh Task FR run, 2026-12-20).
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_082ba8f8__082ba8f8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ba8f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    uint32_t t4;
    uint32_t t5;
    uint32_t t6;
    uint32_t t7;
    uint32_t t8;
    uint32_t t9;
    uint32_t t10;
    uint32_t t11;
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)a1 + 64));
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 371)) = (uint32_t)t1;
    t2 = *(uint16_t *)(((uint8_t *)(uintptr_t)a1 + 38));
    *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 367)) = (uint16_t)t2;
    t3 = *(uint16_t *)(((uint8_t *)(uintptr_t)a1 + 40));
    *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 369)) = (uint16_t)t3;
    t4 = *(uint8_t *)(((uint8_t *)(uintptr_t)a1 + 25));
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 362)) = (uint8_t)t4;
    t5 = *(uint8_t *)(((uint8_t *)(uintptr_t)a1 + 26));
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 360)) = (uint8_t)t5;
    t6 = *(uint8_t *)(((uint8_t *)(uintptr_t)a1 + 27));
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 361)) = (uint8_t)t6;
    t7 = *(uint16_t *)(((uint8_t *)(uintptr_t)a1 + 34));
    *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 363)) = (uint16_t)t7;
    t8 = *(uint16_t *)(((uint8_t *)(uintptr_t)a1 + 36));
    *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 365)) = (uint16_t)t8;
    t9 = *(uint32_t *)(((uint8_t *)(uintptr_t)a1 + 60));
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 379)) = (uint32_t)t9;
    t10 = *(uint32_t *)(((uint8_t *)(uintptr_t)a1 + 88));
    t11 = *(uint32_t *)(((uint8_t *)(uintptr_t)t10 + 80));
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 375)) = (uint32_t)t11;
    return a0;
}
