/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0825a1ec — S605 CM4 image, flash 0x0825A1EC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825a1ec__0825a1ec.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0825d564
 *   subs r3, r0, #2
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825d564(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825a1ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0825d564(a0, a1, a2, a3);
    uint32_t r3 = r0 - 2u;
    uint32_t c = (r3 == 0u);
    r0 = 0u - r3;
    r0 = r0 + r3 + c;
    return r0;
}
