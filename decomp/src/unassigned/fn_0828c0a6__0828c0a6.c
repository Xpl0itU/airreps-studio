/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0828c0a6 — S605 CM4 image, flash 0x0828C0A6, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828c0a6__0828c0a6.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #0x19
 *   bl ext_08278818
 *   cbz r0, .L828c0b4_0828c0a6
 *   ldrh.w r0, [r0, #0x76]
 *   .L828c0b4_0828c0a6:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08278818(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828c0a6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r1 = 0x19;
    r0 = ext_08278818(r0, r1, r2, r3);
    if (r0 != 0) {
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x76);
    }
    return r0;
}
