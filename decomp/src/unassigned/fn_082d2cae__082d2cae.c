/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082d2cae — S605 CM4 image, flash 0x082D2CAE, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d2cae__082d2cae.c.
 *
 * Original disassembly:
 *   ldrh r3, [r1]
 *   add r3, r1
 *   mov r2, r0
 *   strb r2, [r3, #4]
 *   movs r2, #4
 *   strb r2, [r3, #6]
 *   movs r2, #0
 *   mov r0, r1
 *   strb r2, [r3, #7]
 *   movs r1, #6
 *   b.w ext_082cf578
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d2cae(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a1;
    r3 += a1;
    uint32_t r2 = a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 4) = (uint8_t)r2;
    r2 = 4;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 6) = (uint8_t)r2;
    r2 = 0;
    uint32_t r0 = a1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 7) = (uint8_t)r2;
    uint32_t r1 = 6;
    return ext_082cf578(r0, r1, r2, r3);
}
