/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_082971f8 — S605 CM4 image, flash 0x082971F8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082971f8__082971f8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r2, #0xc
 *   mov r4, r0
 *   movs r1, #0
 *   bl ext_08264998
 *   strd.w r4, r4, [r4]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082971f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0xcu;
    uint32_t r4 = a0;
    uint32_t r1 = 0;
    uint32_t r0 = ext_08264998(a0, r1, r2, a3);
    *(uint32_t *)(uintptr_t)r4 = r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r4;
    return r0;
}
