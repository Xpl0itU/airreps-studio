/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081ed03a — S705 CM4 image, flash 0x081ED03A, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ed03a__081ed03a.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08225eb0
 *   adds r3, r0, #1
 *   beq .L81ed04c_081ed03a
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   .L81ed04a_081ed03a:
 *   pop {r3, pc}
 *   .L81ed04c_081ed03a:
 *   movs r0, #0xff
 *   b .L81ed04a_081ed03a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08225eb0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed03a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08225eb0(a0, a1, a2, a3);
    if (r0 + 1 == 0) {
        goto L81ed04c_081ed03a;
    }
    if (r0 != 0) {
        r0 = 1;
    }
L81ed04a_081ed03a:
    return r0;
L81ed04c_081ed03a:
    r0 = 0xff;
    goto L81ed04a_081ed03a;
}
