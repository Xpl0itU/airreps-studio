/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08235c4c — S705 CM4 image, flash 0x08235C4C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08235c4c__08235c4c.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   bic.w r2, r2, #1
 *   strd.w r3, r3, [r0, #0xc]
 *   str r1, [r0, #4]
 *   str r2, [r0, #8]
 *   strh r3, [r0, #0x18]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235c4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = a2 & ~1u;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = a1;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = r2;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x18) = (uint16_t)r3;
    return a0;
}
