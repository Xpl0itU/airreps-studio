/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08278826 — S705 CM4 image, flash 0x08278826, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08278826__08278826.c.
 *
 * Original disassembly:
 *   adds r0, #4
 *   .L8278828_08278826:
 *   ldr r0, [r0]
 *   cbz r0, .L8278832_08278826
 *   ldrh r3, [r0, #0x16]
 *   cmp r3, r1
 *   bne .L8278828_08278826
 *   .L8278832_08278826:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08278826(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 + 4;
L8278828_08278826:
    r0 = *(uint32_t *)(uintptr_t)r0;
    if (r0 == 0) {
        return r0;
    }
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x16);
    if (r3 != a1) {
        goto L8278828_08278826;
    }
    return r0;
}
