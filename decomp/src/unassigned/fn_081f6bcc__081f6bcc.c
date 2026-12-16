/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081f6bcc — S705 CM4 image, flash 0x081F6BCC, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f6bcc__081f6bcc.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbnz r0, .L81f6bd4_081f6bcc
 *   .L81f6bd0_081f6bcc:
 *   movs r0, #0
 *   .L81f6bd2_081f6bcc:
 *   pop {r3, pc}
 *   .L81f6bd4_081f6bcc:
 *   bl ext_081f6d24
 *   cmp r0, #0
 *   beq .L81f6bd0_081f6bcc
 *   adds r0, #8
 *   b .L81f6bd2_081f6bcc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f6d24(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f6bcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0;
    }
    uint32_t r0 = ext_081f6d24(a0, a1, a2, a3);
    if (r0 == 0) {
        return 0;
    }
    return r0 + 8;
}
