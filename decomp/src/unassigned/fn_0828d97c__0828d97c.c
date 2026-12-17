/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0828d97c — S605 CM4 image, flash 0x0828D97C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828d97c__0828d97c.c.
 *
 * Original disassembly:
 *   movs r2, #3
 *   strb.w r1, [r0, #0x2d]
 *   movs r1, #1
 *   strh r2, [r0, #0x2a]
 *   str r0, [r0, #0x24]
 *   strb.w r1, [r0, #0x29]
 *   movs r2, #0
 *   b.w ext_0828d7f8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828d7f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828d97c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x2d) = (uint8_t)a1;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x2a) = (uint16_t)3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x24) = a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x29) = 1;
    return ext_0828d7f8(a0, 1, 0, a3);
}
