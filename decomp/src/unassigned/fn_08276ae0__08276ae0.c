/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08276ae0 — S705 CM4 image, flash 0x08276AE0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08276ae0__08276ae0.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #0xc]
 *   ldrh.w r3, [r3, #0x40]
 *   ands.w r0, r3, #0x4000
 *   itt ne
 *   mvnne r3, r3
 *   ubfxne.w r0, r3, #0xf, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08276ae0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x40);
    uint32_t r0 = r3 & 0x4000u;
    if (r0 != 0) {
        r3 = ~r3;
        r0 = (r3 >> 15) & 1u;
    }
    return r0;
}
