/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081e5868 — S705 CM4 image, flash 0x081E5868, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e5868__081e5868.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081d0eea
 *   sub.w r3, r0, #8
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0eea(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e5868(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081d0eea(a0, a1, a2, a3);
    uint32_t r3 = r0 - 8;
    uint32_t tmp = 0u - r3;
    uint32_t carry = (r3 == 0);
    return tmp + r3 + carry;
}
