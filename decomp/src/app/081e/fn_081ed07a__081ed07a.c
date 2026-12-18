/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081ed07a — S605 CM4 image, flash 0x081ED07A, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ed07a__081ed07a.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082269dc
 *   adds r3, r0, #1
 *   beq .L81ed08c_081ed07a
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   .L81ed08a_081ed07a:
 *   pop {r3, pc}
 *   .L81ed08c_081ed07a:
 *   movs r0, #0xff
 *   b .L81ed08a_081ed07a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082269dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed07a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082269dc(a0, a1, a2, a3);
    uint32_t r3 = r0 + 1;

    if (r3 == 0) {
        return 0xff;
    }
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}
