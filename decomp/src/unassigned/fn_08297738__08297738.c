/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08297738 — S705 CM4 image, flash 0x08297738, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08297738__08297738.c.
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
 *   b.w ext_08301dc8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301dc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08297738(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0xb1000000u;
    r3 = (r3 & ~0x30u) | 0x10u;
    *(uint32_t *)(uintptr_t)0xb1000000u = r3;
    return ext_08301dc8(0x15a, 3, 0, 0xf);
}
