/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081ccebc — S705 CM4 image, flash 0x081CCEBC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ccebc__081ccebc.c.
 *
 * Original disassembly:
 *   cmp r0, #8
 *   bhi .L81cceca_081ccebc
 *   cbz r0, .L81ccece_081ccebc
 *   subs r3, r0, #7
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L81cceca_081ccebc:
 *   movs r0, #0
 *   bx lr
 *   .L81ccece_081ccebc:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ccebc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    if (a0 > 8u) {
        return 0u;
    }
    if (a0 == 0u) {
        return 1u;
    }
    uint32_t r3 = a0 - 7u;
    uint32_t r0 = 0u - r3;
    uint32_t carry = (r3 == 0u) ? 1u : 0u;
    r0 = r0 + r3 + carry;
    return r0;
}
