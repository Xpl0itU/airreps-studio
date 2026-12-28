/*
 * app_fn_082eb4c8 -- S865 stock function at 0x082EB4C8.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-byte:
 * the candidate compiles byte-identical to the stock body
 * (gcc15@-Os; ae2_probe byte ladder across GCC 13.2.1 /
 * GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0, fresh Task FR run, 2026-12-20).
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_082eb4c8__082eb4c8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082eb4c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0)) = (uint32_t)a1;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 20)) = 0x00000021u;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)a0 + 20)) + 4) = 0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 28)) = (uint32_t)0x80000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 8)) = 0x00000000u;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)a0 + 8)) + 4) = 0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 32)) = 0x00000000u;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)a0 + 32)) + 4) = 0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 16)) = (uint32_t)0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 328)) = (uint32_t)0xFFFFFFFFu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 4)) = (uint32_t)a2;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 332)) = (uint32_t)0x00000000u;
    return a0;
}
