/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08278c40 — S605 CM4 image, flash 0x08278C40, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08278c40__08278c40.c.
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

uint32_t fn_08278c40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x40);
    uint32_t r0 = r3 & 0x4000;
    if (r0 != 0) {
        r3 = ~r3;
        r0 = (r3 >> 0xf) & 1;
    }
    return r0;
}
