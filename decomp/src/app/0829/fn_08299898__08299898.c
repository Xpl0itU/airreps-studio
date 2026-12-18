/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08299898 — S605 CM4 image, flash 0x08299898, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08299898__08299898.c.
 *
 * Original disassembly:
 *   mov.w r2, #-0x4f000000
 *   movs r1, #3
 *   ldr r3, [r2]
 *   bic.w r3, r3, #0x30
 *   orr.w r3, r3, #0x10
 *   str r3, [r2]
 *   mov.w r0, #0x15a
 *   movs r3, #0xf
 *   movs r2, #0
 *   b.w ext_08305208
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305208(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08299898(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0xb1000000u;
    uint32_t r1 = 3;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r2;
    r3 = r3 & ~0x30u;
    r3 = r3 | 0x10u;
    *(uint32_t *)(uintptr_t)r2 = r3;
    uint32_t r0 = 0x15au;
    r3 = 0xfu;
    r2 = 0;
    return ext_08305208(r0, r1, r2, r3);
}
