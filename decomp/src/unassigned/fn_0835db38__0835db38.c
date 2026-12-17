/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0835db38 — S605 CM4 image, flash 0x0835DB38, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835db38__0835db38.c.
 *
 * Original disassembly:
 *   ldrh r2, [r0]
 *   movs r1, #0x17
 *   strb r1, [r0, r2]
 *   movs r1, #7
 *   b.w ext_0835ac14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ac14(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835db38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint16_t *)((uint8_t *)(uintptr_t)a0);
    uint32_t r1 = 0x17;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2) = (uint8_t)r1;
    r1 = 7;
    return ext_0835ac14(a0, r1, r2, a3);
}
