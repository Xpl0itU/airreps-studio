/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08303eaa — S605 CM4 image, flash 0x08303EAA, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08303eaa__08303eaa.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   movs r1, #1
 *   bl ext_08303cf8
 *   movs r2, #1
 *   str r4, [r0, #0x14]
 *   str r2, [r0, #0x10]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08303cf8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08303eaa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_08303cf8(a0, 1, a2, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x14) = r4;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x10) = 1;
    return r0;
}
