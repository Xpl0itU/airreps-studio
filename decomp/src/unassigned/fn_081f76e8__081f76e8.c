/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081f76e8 — S605 CM4 image, flash 0x081F76E8, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f76e8__081f76e8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbnz r0, .L81f76f0_081f76e8
 *   .L81f76ec_081f76e8:
 *   movs r0, #0
 *   .L81f76ee_081f76e8:
 *   pop {r3, pc}
 *   .L81f76f0_081f76e8:
 *   bl ext_081f7840
 *   cmp r0, #0
 *   beq .L81f76ec_081f76e8
 *   adds r0, #8
 *   b .L81f76ee_081f76e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f7840(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f76e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0;
    }
    uint32_t r0 = ext_081f7840(a0, a1, a2, a3);
    if (r0 == 0) {
        return 0;
    }
    r0 = r0 + 8;
    return r0;
}
